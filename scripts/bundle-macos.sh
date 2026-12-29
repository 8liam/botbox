#!/bin/bash
# Builds release programs and puts them in build/Botbox.app. Prints the path of the bundle.
# `BLOOD` names another compiler to build with.
set -euo pipefail
unset CDPATH

NAME=Botbox
IDENTIFIER=io.github.8liam.botbox-app
VERSION=0.1.0
# The window, and the engine with its helper. The app looks for them beside itself.
BINARIES=(botbox-app botbox botbox-claude)
LOGO=app/assets/logo.svg
OLDEST_MACOS=15.0

stop() {
  echo "$1" >&2
  exit 1
}
# All that is needed, before anything is built.
[ "$(uname)" = Darwin ] && [ "$(uname -m)" = arm64 ] || stop "This needs a Mac with Apple silicon."
xcode-select --print-path >/dev/null 2>&1 && xcrun --find clang >/dev/null 2>&1 ||
  stop "Apple's command line tools are missing. Run: xcode-select --install"
blood=$(command -v "${BLOOD:-blood}") || stop "Blood is missing. README.md says how to get it."
case $blood in /*) ;; *) blood="$PWD/$blood" ;; esac
cd "$(dirname "$0")/.."
logo=$(sed -n 's/.*\(<path.*\/>\).*/\1/p' "$LOGO")
[ -n "$logo" ] || stop "$LOGO has no path to draw."

target=build
mkdir -p "$target"
work=$(mktemp -d "$target/.bundle.XXXXXXXX")
trap 'rm -rf "$work"' EXIT
app="$work/$NAME.app"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
programs="$PWD/$app/Contents/MacOS"
# First, as it is quick and fails without a network.
bash scripts/get-bloodwright.sh "$app/Contents/Resources"
(
  cd app
  "$blood" build botbox.main --release -o "$programs/${BINARIES[0]}" >&2
)
(
  cd engine
  "$blood" build botbox.main --release -o "$programs/${BINARIES[1]}" >&2
  "$blood" build botbox.claude.main --release -o "$programs/${BINARIES[2]}" >&2
)

# The logo in white on a dark tile, with the margin macOS icons have.
cat >"$work/icon.svg" <<SVG
<svg xmlns="http://www.w3.org/2000/svg" width="1024" height="1024" viewBox="0 0 1024 1024">
<rect x="100" y="100" width="824" height="824" rx="185" fill="#17181c"/>
<g transform="translate(212 212) scale(25)" fill="white" stroke="white" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round">$logo</g>
</svg>
SVG
icons="$work/icon.iconset"
mkdir "$icons"
for size in 16 32 128 256 512; do
  for scale in 1 2; do
    suffix=$([ "$scale" = 2 ] && echo @2x || true)
    pixels=$((size * scale))
    sips -s format png -z "$pixels" "$pixels" "$work/icon.svg" \
      --out "$icons/icon_${size}x${size}$suffix.png" >/dev/null
  done
done
iconutil -c icns "$icons" -o "$app/Contents/Resources/$NAME.icns"

cat >"$app/Contents/Info.plist" <<PLIST
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>CFBundleDevelopmentRegion</key><string>en</string>
  <key>CFBundleExecutable</key><string>${BINARIES[0]}</string>
  <key>CFBundleIconFile</key><string>$NAME</string>
  <key>CFBundleIdentifier</key><string>$IDENTIFIER</string>
  <key>CFBundleInfoDictionaryVersion</key><string>6.0</string>
  <key>CFBundleName</key><string>$NAME</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>$VERSION</string>
  <key>CFBundleVersion</key><string>$VERSION</string>
  <key>LSMinimumSystemVersion</key><string>$OLDEST_MACOS</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>NSRemovableVolumesUsageDescription</key><string>Your bots and their computers are kept on this drive.</string>
</dict>
</plist>
PLIST
plutil -lint -s "$app/Contents/Info.plist"

# Ad hoc signatures. On another Mac, macOS blocks the app if it was downloaded. The engine goes first, as the bundle seals it.
for program in "${BINARIES[@]:1}"; do codesign --force --sign - "$app/Contents/MacOS/$program"; done
# macOS keeps the permissions of the app by this requirement. Without it they would end with each build.
codesign --force --sign - --requirements "=designated => identifier \"$IDENTIFIER\"" "$app"
codesign --verify --strict --deep "$app"

bundle="$PWD/$target/$NAME.app"
rm -rf "$bundle"
mv "$app" "$bundle"
echo "$bundle"
