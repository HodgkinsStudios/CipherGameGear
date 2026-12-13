#!/usr/bin/env bash
# Package only reviewed runtime/release files; never include ROMs, BIOS or user data.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
version=$(tr -d '\r\n' < VERSION)
[[ "$version" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]
[[ "$(uname -m)" == x86_64 ]] || { echo 'This package targets Linux x86-64.' >&2; exit 2; }
for f in build/CipherGameGear build/libCipherGameGearCore.so; do test -f "$f"; done
out=${1:-dist}; mkdir -p "$out"; out=$(realpath "$out")
stage=$(mktemp -d); trap 'rm -rf "$stage"' EXIT
name="CipherGameGear-v${version}-Linux-x86_64"
mkdir -p "$stage/$name/docs" "$stage/$name/third_party"
install -m755 build/CipherGameGear build/libCipherGameGearCore.so "$stage/$name/"
cp README.md VERSION "$stage/$name/"
cp -r third_party/ciphersms_ui "$stage/$name/third_party/"
# Preserve referenced documentation and image assets, so the README works offline.
cp -r assets "$stage/$name/"; cp -r docs/. "$stage/$name/docs/"; cp CONTRIBUTING.md "$stage/$name/"
if [[ -f LICENSE ]]; then cp LICENSE "$stage/$name/"; fi
cat > "$stage/$name/RUN.txt" <<'RUN'
CipherGameGear v0.3.1 — Linux x86-64 pre-release candidate

Extract the archive, open its directory in a terminal, and run:
  ./CipherGameGear
or:
  ./CipherGameGear /path/to/game.gg

On Ubuntu 24.04 install the runtime packages if missing:
  sudo apt install libsdl2-2.0-0 libgtk-3-0t64 libcairo2 zlib1g
Cairo is optional (bitmap fallback); GTK3 provides native file dialogs.
Keep libCipherGameGearCore.so beside CipherGameGear.
ROMs and BIOS are not included. Default user data is stored under
~/.local/share/HodgkinsStudios/CipherGG/ (or absolute XDG_DATA_HOME).
The local package is built on the available Linux container, not a
physical Ubuntu system. The pre-release workflow rebuilds on Ubuntu 24.04.
See docs/RELEASE_NOTES_v0.3.1.md, docs/VALIDATION_v0.3.1.md and docs/LICENSING.md.
RUN
(cd "$stage"; zip -qr "$stage/$name.zip" "$name")
mv -f "$stage/$name.zip" "$out/$name.zip"
(cd "$out"; sha256sum "$name.zip" > "$name.sha256"; unzip -tq "$name.zip")
printf 'Created %s\n' "$out/$name.zip"
