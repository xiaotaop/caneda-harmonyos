#!/usr/bin/env python3
"""Check that saving a schematic keeps an unresolved component intact.

The B6 regression saves a schematic after editing an unrelated component.
The component whose library is missing must keep its symbol name, library,
position, transform, label and every property. This checker compares the
original file with the saved one without needing a Caneda build.
"""

import argparse
import sys
import xml.etree.ElementTree as ET

DEFAULT_KEPT = "Voltage Source Pulse"
DEFAULT_LIBRARY = "MissingLib"


def components(path):
    root = ET.parse(path).getroot()
    return list(root.iter("component"))


def find(component_list, name, library):
    for component in component_list:
        if component.get("name") == name and component.get("library") == library:
            return component
    return None


def properties(component):
    result = {}
    for group in component.findall("properties"):
        result["__pos__"] = group.get("pos")
        for prop in group.findall("property"):
            result[prop.get("name")] = (prop.get("value"), prop.get("visible"))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", help="original schematic")
    parser.add_argument("after", help="saved schematic")
    parser.add_argument("--kept", default=DEFAULT_KEPT,
                        help="component name that must survive saving")
    parser.add_argument("--library", default=DEFAULT_LIBRARY,
                        help="library of the component that must survive saving")
    parser.add_argument("--deleted", default="Resistor",
                        help="component name that must be absent after saving")
    parser.add_argument("--saved-as", action="store_true",
                        help="the output file was written by Save As")
    args = parser.parse_args()

    before = find(components(args.before), args.kept, args.library)
    after = find(components(args.after), args.kept, args.library)
    failures = []

    if before is None:
        failures.append("original has no %s from %s" % (args.kept, args.library))
    if after is None:
        failures.append("saved file dropped %s from %s" % (args.kept, args.library))
    if failures:
        print("FAIL: " + "; ".join(failures))
        return 1

    for attr in ("pos", "transform"):
        if before.get(attr) != after.get(attr):
            failures.append("%s changed: %r -> %r" %
                            (attr, before.get(attr), after.get(attr)))

    before_props = properties(before)
    after_props = properties(after)
    for key in sorted(set(before_props) | set(after_props)):
        if before_props.get(key) != after_props.get(key):
            failures.append("property %s changed: %r -> %r" %
                            (key, before_props.get(key), after_props.get(key)))

    deleted = args.deleted and find(components(args.after), args.deleted, "Passive")
    if args.deleted and deleted is not None:
        failures.append("%s is still present after saving" % args.deleted)

    label = after_props.get("label", (None, None))[0]
    expected_label = before_props.get("label", (None, None))[0]
    if label != expected_label:
        failures.append("label changed: %r -> %r" % (expected_label, label))

    labels = []
    for component in components(args.after):
        value = properties(component).get("label", (None, None))[0]
        if value:
            labels.append(value)
    duplicates = sorted({value for value in labels if labels.count(value) > 1})
    if duplicates:
        failures.append("duplicate designators: %s" % ", ".join(duplicates))

    print("labels in saved file: %s" % ", ".join(labels))
    print("kept component: %s / %s" % (args.kept, args.library))
    print("  pos=%s transform=%s label=%s" %
          (after.get("pos"), after.get("transform"), label))
    print("  properties=%d: %s" %
          (len([k for k in after_props if not k.startswith("__")]),
           ", ".join("%s=%s" % (key, value[0])
                     for key, value in after_props.items()
                     if not key.startswith("__"))))
    if args.saved_as:
        print("  saved via Save As")

    if failures:
        print("FAIL:")
        for failure in failures:
            print("  - " + failure)
        return 1

    print("PASS: unresolved component preserved across save")
    return 0


if __name__ == "__main__":
    sys.exit(main())
