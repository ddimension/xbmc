#!/usr/bin/env python3
"""package.py <add-on sources> <Kodi's addons directory>

Copies the files of a statically linked add-on next to Kodi's own add-ons, writes its addon.xml
for the platform "wasm" and enables it in the add-on manifest (../system/addon-manifest.xml)."""

import pathlib
import re
import shutil
import sys

src, addons = map(pathlib.Path, sys.argv[1:3])
template = next(src.glob("*/addon.xml.in"))
addon_id = template.parent.name
dst = addons / addon_id
shutil.rmtree(dst, ignore_errors=True)
shutil.copytree(template.parent, dst, ignore=shutil.ignore_patterns("*.in"))

depends = ""
for path in sorted(addons.glob("kodi.binary.*")):
    if ".global." in path.name or path.name.rsplit(".", 1)[1] == addon_id.split(".")[0]:
        text = (path / "addon.xml").read_text()
        version = re.search(r'<addon[^>]*\sversion="([^"]+)"', text)[1]
        minimum = re.search(r'<backwards-compatibility abi="([^"]+)"', text)
        depends += f'\n    <import addon="{path.name}" minversion="{(minimum or [0, version])[1]}" version="{version}"/>'

xml = template.read_text(encoding="utf-8")
for key, value in {"ADDON_DEPENDS": depends, "PLATFORM": "wasm", "LIBRARY_FILENAME": addon_id + ".so"}.items():
    xml = xml.replace(f"@{key}@", value)
(dst / "addon.xml").write_text(xml, encoding="utf-8")
# Kodi only looks whether the library exists before it asks for the linked one
(dst / (addon_id + ".so")).write_text("linked into Kodi\n")

manifest = addons.parent / "system" / "addon-manifest.xml"
text = manifest.read_text()
if f">{addon_id}<" not in text:
    manifest.write_text(text.replace("</addons>", f'  <addon optional="true">{addon_id}</addon>\n</addons>'))
