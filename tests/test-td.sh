#!/bin/sh
# Smoke test for td.  HOME is redirected to a temporary directory.

set -e
prog=${1:-./src/td}
tmp=${TMPDIR:-/tmp}/td-test-$$
mkdir -p "$tmp"
trap 'rm -rf "$tmp"' EXIT
HOME=$tmp
USERPROFILE=$tmp
export HOME USERPROFILE

"$prog" --version >/dev/null
"$prog" --help >/dev/null
"$prog" add buy milk
"$prog" add write report
out=$("$prog")
echo "$out" | grep -q "buy milk"
echo "$out" | grep -q "write report"
"$prog" done 1
"$prog" | grep -q "write report"
"$prog" ls | grep -q "\\[x\\]"
"$prog" rm 2
"$prog" clear
echo "check: ok"
