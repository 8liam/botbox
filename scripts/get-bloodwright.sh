#!/bin/bash
# Puts the program that steers Chrome, and its licences, in the folder that is named. It comes from a
# release of this repo that .github/workflows/bloodwright.yml made.
set -euo pipefail

RELEASE=bloodwright-0.1.3-3
SUM=5ca70b96071e7eab7b69f9d7b4bd3f345c599e2ed584e98206f706f29ebc938a

folder="${1:?name a folder}"
kept="$(cd "$(dirname "$0")/.." && pwd)/build/$RELEASE.tar.gz"
is_right() { echo "$SUM  $1" | shasum -a 256 --check --status 2>/dev/null; }

if ! is_right "$kept"; then
  mkdir -p "$(dirname "$kept")"
  new=$(mktemp "$kept.XXXXXX")
  curl --fail --silent --show-error --location --retry 3 --output "$new" \
    "https://github.com/8liam/botbox/releases/download/$RELEASE/bloodwright-linux-arm64.tar.gz"
  if ! is_right "$new"; then
    echo "The checksum of $RELEASE is wrong." >&2
    exit 1
  fi
  mv "$new" "$kept"
fi
tar -xzf "$kept" -C "$folder"
