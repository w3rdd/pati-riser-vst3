#!/bin/bash
# Usage: installer/mac.sh <folder with Pati.vst3 and PatiFX.vst3> <output.pkg>
set -euo pipefail
LOG=$(mktemp); exec > >(tee "$LOG") 2>&1
trap 'c=$?; sleep 1; [ $c -eq 0 ] || echo "::error title=mac.sh exit $c::$(tail -15 "$LOG" | awk "{printf \"%s%%0A\",\$0}")"' EXIT
SRC=$1; OUT=$2; T=$(mktemp -d); mkdir "$T/root" "$T/res"
cp -R "$SRC/Pati.vst3" "$SRC/PatiFX.vst3" "$T/root/"; cp "$(dirname "$0")/../LICENSE" "$T/res/LICENSE.txt"
pkgbuild --analyze --root "$T/root" "$T/c.plist"
# always install to the VST3 folder, even if another copy exists elsewhere
python3 - "$T/c.plist" <<'P'
import plistlib, sys
c = plistlib.load(open(sys.argv[1], "rb")); print(c)
for b in c: b["BundleIsRelocatable"] = False; b["BundleIsVersionChecked"] = False; b["BundleOverwriteAction"] = "upgrade"
plistlib.dump(c, open(sys.argv[1], "wb"))
P
pkgbuild --root "$T/root" --component-plist "$T/c.plist" --identifier com.w3rdd.pati --version 1.1.0 --install-location /Library/Audio/Plug-Ins/VST3 "$T/Pati.pkg"
cat > "$T/d.xml" <<X
<?xml version="1.0" encoding="utf-8"?>
<installer-gui-script minSpecVersion="1">
  <title>Pati 1.1</title><license file="LICENSE.txt"/>
  <options customize="never" require-scripts="false" hostArchitectures="arm64,x86_64"/>
  <os-version min="11.0"/>
  <choices-outline><line choice="p"/></choices-outline><choice id="p"><pkg-ref id="com.w3rdd.pati"/></choice>
  <pkg-ref id="com.w3rdd.pati" version="1.1.0">Pati.pkg</pkg-ref>
</installer-gui-script>
X
productbuild --distribution "$T/d.xml" --resources "$T/res" --package-path "$T" "$OUT"
