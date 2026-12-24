#!/bin/bash
# Usage: installer/mac.sh <folder with Pati.vst3 and PatiFX.vst3> <output.dmg>
set -euo pipefail
LOG=$(mktemp); exec > >(tee "$LOG") 2>&1
trap 'c=$?; set +x; sleep 1; [ $c -eq 0 ] || python3 -c "import sys;print(\"::error title=mac.sh exit::\"+\"%0A\".join(open(sys.argv[1]).read().replace(chr(37),\"%25\").splitlines()[-32:]))" "$LOG"' EXIT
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
pkgbuild --root "$T/root" --component-plist "$T/c.plist" --identifier com.w3rdd.pati --version 1.1.2 --install-location /Library/Audio/Plug-Ins/VST3 "$T/Pati.pkg"
A=$(cd "$(dirname "$0")/art" && pwd); cp "$A/mac_bg.png" "$T/res/"
page() { printf '<!DOCTYPE html><html><head><meta charset="utf-8"><style>:root{color-scheme:light dark}body{font:13px -apple-system,sans-serif;line-height:1.5}h1{font-size:20px;color:#ec542c}</style></head><body>%s</body></html>' "$2" > "$T/res/$1"; }
mkdir "$T/res/en.lproj" "$T/res/tr.lproj"
page en.lproj/welcome.html '<h1>Pati is asleep on your pad</h1><p>This installs <b>Pati</b> (riser instrument) and <b>Pati FX</b> (insert effect).</p><p>The plugins go to <code>/Library/Audio/Plug-Ins/VST3</code>, the folder every DAW scans. To choose another one, click the location next to Pati on the Installation Type page, then add that folder to the VST3 paths in your DAW.</p><p>Close your DAW first.</p><p>made by Doğucan Ali Aslantürk</p>'
page tr.lproj/welcome.html '<h1>Pati pad&#39;inin üstünde uyuyor</h1><p><b>Pati</b> (riser enstrümanı) ve <b>Pati FX</b> (insert efekt) kurulacak.</p><p>Plugin'"'"'ler tüm DAW'"'"'ların taradığı <code>/Library/Audio/Plug-Ins/VST3</code> klasörüne kurulur. Başka klasör için Kurulum Türü sayfasında Pati'"'"'nin yanındaki konuma tıkla, sonra o klasörü DAW'"'"'ının VST3 yollarına ekle.</p><p>Önce DAW'"'"'ını kapat.</p><p>made by Doğucan Ali Aslantürk</p>'
page en.lproj/conclusion.html '<h1>Pati is installed</h1><p>Restart your DAW or rescan plugins. Pati is an instrument, Pati FX is an insert effect.</p>'
page tr.lproj/conclusion.html '<h1>Pati kuruldu</h1><p>DAW'"'"'ını yeniden başlat veya plugin'"'"'leri yeniden tarat. Pati enstrüman, Pati FX insert efekttir.</p>'
cat > "$T/d.xml" <<X
<?xml version="1.0" encoding="utf-8"?>
<installer-gui-script minSpecVersion="2">
  <title>Pati 1.1.2</title>
  <background file="mac_bg.png" mime-type="image/png" alignment="bottomleft" scaling="none"/>
  <background-darkAqua file="mac_bg.png" mime-type="image/png" alignment="bottomleft" scaling="none"/>
  <welcome file="welcome.html" mime-type="text/html"/>
  <license file="LICENSE.txt"/>
  <conclusion file="conclusion.html" mime-type="text/html"/>
  <options customize="always" require-scripts="false" hostArchitectures="arm64,x86_64"/>
  <domains enable_localSystem="true" enable_currentUserHome="false" enable_anywhere="false"/>
  <volume-check><allowed-os-versions><os-version min="11.0"/></allowed-os-versions></volume-check>
  <choices-outline><line choice="p"/></choices-outline>
  <choice id="p" title="Pati, Pati FX" description="VST3" customLocation="/Library/Audio/Plug-Ins/VST3"><pkg-ref id="com.w3rdd.pati"/></choice>
  <pkg-ref id="com.w3rdd.pati" version="1.1.2">Pati.pkg</pkg-ref>
</installer-gui-script>
X
mkdir "$T/dmg"; P="$T/dmg/Pati Setup.pkg"
productbuild --distribution "$T/d.xml" --resources "$T/res" --package-path "$T" "$P"
# cat icon on the package and on the disk image; a disk image keeps it through a download
osascript -l JavaScript -e "ObjC.import('AppKit'); if(!\$.NSWorkspace.sharedWorkspace.setIconForFileOptions(\$.NSImage.alloc.initWithContentsOfFile('$A/pati.icns'), '$P', 0)) throw 'icon'"
cat > "$T/s.py" <<X
files=["$P"]; format="UDZO"; icon="$A/pati.icns"; background="$A/mac_dmg.png"
window_rect=((200,200),(560,432)); icon_size=112; text_size=13; default_view="icon-view"; show_toolbar=show_status_bar=show_sidebar=False
icon_locations={"Pati Setup.pkg":(280,258)}
X
dmgbuild -s "$T/s.py" "Pati 1.1.2" "$OUT"
