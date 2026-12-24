#!/bin/bash
# CI: installs from the disk image to a picked folder and to the standard one, then validates.
LOG=$(mktemp); exec > >(tee "$LOG") 2>&1; set -xeuo pipefail
trap 'c=$?; set +x; sleep 1; [ $c -eq 0 ] || python3 -c "import sys;print(\"::error title=test_mac exit::\"+\"%0A\".join(open(sys.argv[1]).read().replace(chr(37),\"%25\").splitlines()[-32:]))" "$LOG"' EXIT
hdiutil attach -nobrowse Pati_Setup_Mac.dmg >/dev/null; V="/Volumes/Pati 1.1.1"; P="$V/Pati Setup.pkg"; ls -la "$V"
xattr "$P"
installer -pkg "$P" -target / -showChoiceChangesXML | grep -A1 -E 'choiceAttribute|Setting' || true
cat > pick.xml <<X
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><array><dict><key>attributeSetting</key><string>/Users/Shared/My VST</string><key>choiceAttribute</key><string>customLocation</string><key>choiceIdentifier</key><string>p</string></dict></array></plist>
X
D=/Library/Audio/Plug-Ins/VST3
plutil -lint pick.xml; mkdir -p "/Users/Shared/My VST"
sudo installer -pkg "$P" -target / -applyChoiceChangesXML "$PWD/pick.xml"
pkgutil --pkg-info com.w3rdd.pati; ls "/Users/Shared/My VST"
test -d "/Users/Shared/My VST/PatiFX.vst3"
sudo rm -rf "/Users/Shared/My VST"; sudo pkgutil --forget com.w3rdd.pati
sudo installer -pkg "$P" -target /; ls $D
codesign --verify --deep --strict $D/Pati.vst3; codesign --verify --deep --strict $D/PatiFX.vst3
installer/validate.sh pluginval.app/Contents/MacOS/pluginval 5 $D/Pati.vst3 $D/PatiFX.vst3
