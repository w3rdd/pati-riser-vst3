#!/bin/bash
# Usage: installer/mac.sh <folder with Pati.vst3 and PatiFX.vst3> <output.pkg>
set -euo pipefail
SRC=$1; OUT=$2; T=$(mktemp -d); mkdir "$T/root" "$T/res"
cp -R "$SRC/Pati.vst3" "$SRC/PatiFX.vst3" "$T/root/"; cp "$(dirname "$0")/../LICENSE" "$T/res/LICENSE.txt"
pkgbuild --analyze --root "$T/root" "$T/c.plist"
# always install to the VST3 folder, even if another copy exists elsewhere
for i in 0 1; do /usr/libexec/PlistBuddy -c "Set :$i:BundleIsRelocatable false" -c "Set :$i:BundleIsVersionChecked false" "$T/c.plist"; done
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
