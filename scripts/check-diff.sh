#!/bin/bash
# Refuses a change that adds what must not be in a public repo: a home path, an address of a
# private network, or a large binary file. `check-diff.sh BASE` looks at BASE...HEAD.
set -euo pipefail

# Made-up users of the tests, and the user of the bots' machine.
MADE_UP_USERS='me|me\.x|x|tester'
# The address of the Mac as the bots' machine sees it, the same on every Mac, and the example of a message.
MACHINE_ADDRESSES='192\.168\.5\.2|10\.0\.0\.2:80'
LARGEST_BINARY=204800
LARGEST_FILE=1048576

base="${1:?name the commit to compare with}"
cd "$(git rev-parse --show-toplevel)"
found=0

# The added lines of the given paths, as `file: line`.
added() {
  git -c core.quotePath=false diff --no-color --no-ext-diff --unified=0 --dst-prefix=b/ "$base...HEAD" -- "$@" |
    awk '/^diff --git/ { body = 0 } /^@@/ { body = 1 } !body && /^\+\+\+ / { file = substr($0, 7) }
         body && /^\+/ { print file ": " substr($0, 2) }'
}

report() {
  if [ -n "$2" ]; then
    printf '%s:\n%s\n' "$1" "$2"
    found=1
  fi
}

report "Home paths" "$(added . |
  sed -E "s#/(Users|home)/($MADE_UP_USERS)([^A-Za-z0-9._-]|\$)#\3#g" |
  grep -E '(/Users/|/home/|/Volumes/)[A-Za-z0-9]' || true)"

# Tests and docs need such addresses. A range such as 100.64.0.0/10 names no machine.
report "Private addresses" "$(added . ':(exclude)*_tests.blood' ':(exclude)docs' |
  sed -E "s#($MACHINE_ADDRESSES)##g; s#[0-9]+(\.[0-9]+){3}/[0-9]+##g" |
  grep -E '(^|[^0-9.])(10(\.[0-9]{1,3}){3}|192\.168(\.[0-9]{1,3}){2}|172\.(1[6-9]|2[0-9]|3[01])(\.[0-9]{1,3}){2}|100\.(6[4-9]|[7-9][0-9]|1[01][0-9]|12[0-7])(\.[0-9]{1,3}){2})([^0-9]|$)' || true)"

large=""
while IFS=$'\t' read -r plus _ file; do
  size=$(git cat-file -s "HEAD:$file")
  limit=$LARGEST_FILE
  if [ "$plus" = - ]; then limit=$LARGEST_BINARY; fi
  if [ "$size" -gt "$limit" ]; then large+="$file: $size bytes"$'\n'; fi
done < <(git -c core.quotePath=false diff --numstat --no-renames --diff-filter=AM "$base...HEAD")
report "Large files" "$large"

exit "$found"
