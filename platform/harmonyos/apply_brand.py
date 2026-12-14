"""Apply the HarmonyOS desktop name and icon to a Qt Stage project."""

import argparse
import json
from pathlib import Path
import re
import shutil


BRAND_DIR = Path(__file__).with_name("brand")


def update_names(resources: Path, key: str, name: str) -> None:
    base = resources / "base/element/string.json"
    if not base.is_file():
        raise ValueError(f"Missing base strings at {base}")

    for strings in sorted(resources.glob("*/element/string.json")):
        data = json.loads(strings.read_text(encoding="utf-8-sig"))
        matches = [item for item in data["string"] if item["name"] == key]
        if strings == base and len(matches) != 1:
            raise ValueError(f"Expected one {key} in {base}")
        if matches:
            for item in matches:
                item["value"] = name
            strings.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n",
                               encoding="utf-8")


def apply_brand(stage: Path) -> None:
    name = (BRAND_DIR / "name.txt").read_text(encoding="utf-8").strip()
    app_resources = stage / "AppScope/resources"
    entry = stage / "entry/src/main"
    entry_resources = entry / "resources"
    update_names(app_resources, "app_name", name)
    update_names(entry_resources, "QAbility_label", name)

    module = entry / "module.json5"
    contents = module.read_text(encoding="utf-8")
    contents, count = re.subn(
        r'("icon"\s*:\s*)"\$media:(?:layered_image|caneda_app_icon)"',
        r'\g<1>"$media:caneda_app_icon"', contents,
    )
    if not count:
        raise ValueError(f"Expected a Qt Stage icon in {module}")
    module.write_text(contents, encoding="utf-8")

    for target in (app_resources / "base/media/app_icon.png",
                   entry_resources / "base/media/caneda_app_icon.png",
                   entry_resources / "base/media/startIcon.png"):
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(BRAND_DIR / "app-icon.png", target)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("stage", type=Path)
    apply_brand(parser.parse_args().stage)
