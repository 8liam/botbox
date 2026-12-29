#!/bin/bash
# Builds the program that steers Chrome in the machine: Bloodwright at one commit, with the change
# beside this file. It needs ARM64 Linux with clang, lld, git and curl. The same clang gives the same
# bytes. Prints the path of the archive.
set -euo pipefail

SOURCE=https://github.com/Thimorrow/bloodwright.git
# Version 0.1.3.
COMMIT=14cff1a88edbf5b2d76d2ef019953d51f87f8a0f
BLOOD=0.0.26
BLOOD_SUM=5dfb7513c951b806aa32caf6c2bfedefd07e509571634624f5f27062ad219870

here=$(cd "$(dirname "$0")" && pwd)
out="${1:-$PWD}/bloodwright-linux-arm64.tar.gz"
work=$(mktemp -d)

curl --fail --silent --show-error --location --output "$work/blood.tar.gz" \
  "https://github.com/anomalyco/blood/releases/download/v$BLOOD/blood-$BLOOD-linux-arm64.tar.gz"
echo "$BLOOD_SUM  $work/blood.tar.gz" | sha256sum --check --quiet
mkdir "$work/blood" "$work/source" "$work/pack"
tar -xzf "$work/blood.tar.gz" -C "$work/blood"

cd "$work/source"
git init --quiet
git fetch --quiet --depth 1 "$SOURCE" "$COMMIT"
git checkout --quiet FETCH_HEAD
git apply "$here/botbox.patch"
export BLOOD_HOME="$work/blood" BLOOD_TOOLCHAIN=local BLOOD_CACHE_DIR="$work/cache"
"$work/blood/blood" build --release -o "$work/pack/bloodwright" >&2

# Whoever passes the program on passes these on too.
notices="$work/pack/bloodwright-notices"
mkdir "$notices"
cp LICENSE NOTICE THIRD_PARTY.md tools/PLAYWRIGHT-NOTICE "$here/botbox.patch" "$notices"
for file in LICENSE THIRD-PARTY-NOTICES.md UNICODE-LICENSE.txt; do cp "$work/blood/$file" "$notices/BLOOD-$file"; done
tar -C "$work/pack" --sort=name --mtime=@0 --owner=0 --group=0 --numeric-owner --mode=u=rwX,go=rX -cf - bloodwright bloodwright-notices | gzip -n9 >"$out"
sha256sum "$work/pack/bloodwright" "$out" >&2
echo "$out"
