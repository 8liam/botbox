#!/bin/bash
# Checks, lints and tests engine/ and app/ side by side. CI runs this on each pull request.
# `BLOOD` names another compiler. Lint warnings listed in .github/lint-known.txt pass; a new one fails.
set -euo pipefail
unset CDPATH

blood=$(command -v "${BLOOD:-blood}") || { echo "Blood is missing. README.md says how to get it." >&2; exit 1; }
case $blood in /*) ;; *) blood="$PWD/$blood" ;; esac
cd "$(dirname "$0")/.."
known="$PWD/.github/lint-known.txt"
logs=$(mktemp -d)
trap 'rm -rf "$logs"' EXIT

lint() {
  local program="$1" status=0 warnings unknown
  "$blood" lint >"$logs/$program.lint" 2>&1 || status=$?
  cat "$logs/$program.lint"
  # A warning is known by its file, rule and function, so that it survives a change of line.
  warnings=$(sed -nE "s/^([^:]+):[0-9]+:[0-9]+: warning (lint\[[a-z_]+\] \(.*\)): .*/$program\/\1 \2/p" "$logs/$program.lint" | sort -u)
  # A failure with no warning to show for it is something else, and fails.
  if [ -z "$warnings" ]; then return "$status"; fi
  unknown=$(printf '%s\n' "$warnings" | grep -vxF -f "$known" || true)
  if [ -n "$unknown" ]; then
    printf 'New lint warnings:\n%s\n' "$unknown"
    return 1
  fi
}

check_one() {
  cd "$1"
  echo "== $1: check" && "$blood" check --all-errors &&
    echo "== $1: lint" && lint "$1" &&
    echo "== $1: test" && "$blood" test
}

pids=()
programs=(engine app)
for program in "${programs[@]}"; do
  (check_one "$program") >"$logs/$program.log" 2>&1 &
  pids+=($!)
done

failed=()
for i in "${!programs[@]}"; do
  wait "${pids[$i]}" || failed+=("${programs[$i]}")
  cat "$logs/${programs[$i]}.log"
done
if [ "${#failed[@]}" -gt 0 ]; then
  echo "Failed: ${failed[*]}" >&2
  exit 1
fi
