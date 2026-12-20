#!/bin/sh
# Smoke tests for td.  HOME is redirected to a temporary directory.

set -eu

prog=${1:-./src/td}
tmp=${TMPDIR:-/tmp}/td-test-$$
mkdir -p "$tmp"
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
HOME=$tmp
USERPROFILE=$tmp
export HOME USERPROFILE

"$prog" --version | grep -Fq 'td 1.0'
"$prog" --help >/dev/null
"$prog" add buy milk
"$prog" add write report
"$prog" | grep -Fq 'buy milk'
"$prog" | grep -Fq 'write report'
"$prog" done 1
"$prog" | grep -Fq 'write report'
"$prog" ls | grep -Fq '[x]'
"$prog" undo 1
"$prog" ls | grep -Fq '[ ]'
"$prog" rm 2
"$prog" ls | grep -Fq 'buy milk'
"$prog" done 1
"$prog" clear
"$prog" ls | grep -Fq '(empty)'

if "$prog" done 0 >/dev/null 2>&1; then
  echo "test: invalid item number was accepted" >&2
  exit 1
fi
if "$prog" done 1extra >/dev/null 2>&1; then
  echo "test: malformed item number was accepted" >&2
  exit 1
fi

echo "check: ok"
