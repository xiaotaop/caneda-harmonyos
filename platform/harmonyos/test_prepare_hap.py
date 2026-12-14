import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


class PrepareHapTest(unittest.TestCase):
    def test_caneda_uses_prebuilt_library_and_registered_bundle(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            template = root / "template"
            entry = template / "entry"
            constants_path = "entry/src/main/ets/common/QtAppConstants.ets"
            constants = template / constants_path
            constants.parent.mkdir(parents=True)
            constants.write_text('export const APP_LIBRARY_NAME = "libtest.so";')
            (entry / "build-profile.json5").write_text(
                '{"buildOption": {"externalNativeOptions": {}, "other": true}}'
            )
            (template / "build-profile.json5").write_text('{"compatibleSdkVersion": 24}')
            (template / "AppScope").mkdir()
            (template / "AppScope/app.json5").write_text(
                '{"app": {"bundleName": "com.ohos.ohosqttemplate"}}'
            )
            app_strings = template / "AppScope/resources/base/element/string.json"
            app_strings.parent.mkdir(parents=True)
            app_strings.write_text('{"string": [{"name": "app_name", "value": "Caneda"}]}')
            entry_strings = entry / "src/main/resources/base/element/string.json"
            entry_strings.parent.mkdir(parents=True)
            entry_strings.write_text('{"string": [{"name": "QAbility_label", "value": "Caneda"}]}')
            localized = entry / "src/main/resources/en_US/element/string.json"
            localized.parent.mkdir(parents=True)
            localized.write_text(entry_strings.read_text())
            module = entry / "src/main/module.json5"
            module.write_text('{"icon": "$media:layered_image", "startWindowIcon": "$media:startIcon"}')
            output = root / "output"
            subprocess.run(
                [sys.executable, str(Path(__file__).with_name("prepare_hap.py")),
                 str(template), str(root / "qt"), str(output), "--caneda"],
                check=True,
            )
            self.assertIn("libcaneda.so", (output / constants_path).read_text())
            app = json.loads((output / "AppScope/app.json5").read_text())
            self.assertEqual(app["app"]["bundleName"], "com.caneda.desktop")
            for strings in (app_strings, entry_strings, localized):
                branded = output / strings.relative_to(template)
                data = json.loads(branded.read_text(encoding="utf-8"))
                self.assertEqual(data["string"][0]["value"], "绘波电路")
            module_data = json.loads((output / module.relative_to(template)).read_text())
            self.assertEqual(module_data["icon"], "$media:caneda_app_icon")
            self.assertEqual(module_data["startWindowIcon"], "$media:startIcon")
            icon = Path(__file__).with_name("brand") / "app-icon.png"
            for relative in ("AppScope/resources/base/media/app_icon.png",
                             "entry/src/main/resources/base/media/caneda_app_icon.png",
                             "entry/src/main/resources/base/media/startIcon.png"):
                self.assertEqual((output / relative).read_bytes(), icon.read_bytes())
            module_profile = json.loads((output / "entry/build-profile.json5").read_text())
            self.assertEqual(module_profile["buildOption"], {"other": True})

    def test_updates_explicit_sdk_versions_to_api_26(self):
        cases = [
            {"compatibleSdkVersion": 20, "targetSdkVersion": 24, "compileSdkVersion": 24},
            {"compatibleSdkVersion": "6.0.0(20)", "targetSdkVersion": 24},
            {"compatibleSdkVersion": "6.0.0(20)"},
            {"compatibleSdkVersion": "6.0.0(20)", "targetSdkVersion": "6.1.1(24)"},
            {"compatibleSdkVersion": "6.0.0(20)", "targetSdkVersion": "26.0.0",
             "compileSdkVersion": "6.1.1(24)"},
        ]
        for versions in cases:
            with self.subTest(versions=versions), tempfile.TemporaryDirectory() as directory:
                root = Path(directory)
                template = root / "template"
                entry = template / "entry"
                constants = entry / "src/main/ets/common/QtAppConstants.ets"
                constants.parent.mkdir(parents=True)
                constants.write_text('export const APP_LIBRARY_NAME = "libtest.so";')
                (entry / "build-profile.json5").write_text(
                    '{"buildOption": {"externalNativeOptions": {}}}'
                )
                product = {"name": "default", "runtimeOS": "HarmonyOS", **versions}
                profile = {"app": {"products": [product]}}
                source_profile = template / "build-profile.json5"
                source_profile.write_text(json.dumps(profile))
                qt = root / "Qt prefix"
                config = qt / "lib/cmake/Qt5/Qt5Config.cmake"
                config.parent.mkdir(parents=True)
                config.touch()
                output = root / "output"
                subprocess.run(
                    [sys.executable, str(Path(__file__).with_name("prepare_hap.py")),
                     str(template), str(qt), str(output)],
                    check=True,
                )
                generated = json.loads((output / "build-profile.json5").read_text())
                expected = {**product, **dict.fromkeys(versions, "26.0.0")}
                self.assertEqual(generated["app"]["products"], [expected])
                self.assertEqual(json.loads(source_profile.read_text()), profile)


if __name__ == "__main__":
    unittest.main()
