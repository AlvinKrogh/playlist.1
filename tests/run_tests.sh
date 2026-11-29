#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
tmpdir=$(mktemp -d)
trap 'rm -rf "$tmpdir"' EXIT HUP INT TERM
cc=${CC:-clang}

"$cc" -std=gnu23 -Wall -Wextra -Wpedantic -I"$root/include" \
  "$root/tests/test_singly_linked_list.c" "$root/src/singly_linked_list.c" \
  -o "$tmpdir/test_singly_linked_list"
"$tmpdir/test_singly_linked_list"

"$cc" -std=gnu23 -Wall -Wextra -Wpedantic -I"$root/include" \
  "$root/src/main.c" "$root/src/singly_linked_list.c" \
  -o "$tmpdir/playlist"

check_playlist() {
  name=$1
  input=$2
  expected=$3
  shift 3
  printf '%s' "$input" > "$tmpdir/playlist.txt"
  printf '%s' "$expected" > "$tmpdir/expected.txt"
  (cd "$tmpdir" && ./playlist "$@" >/dev/null)
  cmp "$tmpdir/expected.txt" "$tmpdir/playlist-out.txt"
  printf 'PASS: %s playlist\n' "$name"
}

check_playlist empty '' 'Tarkan – Şımarık 💋
'
check_playlist one 'First
' 'First
Tarkan – Şımarık 💋
'
check_playlist three 'First
Second
Third
' 'First
Second
Third
Tarkan – Şımarık 💋
'
check_playlist five 'First
Second
Third
Fourth
Fifth
' 'First
Second
Third
Tarkan – Şımarık 💋
Fourth
'

check_playlist comma 'First,Second,Third,Fourth,Fifth' 'First,Second,Third,Tarkan – Şımarık 💋,Fourth
' -d ','
check_playlist mixed-separators 'First;Second
Third;Fourth;Fifth' 'First;Second;Third;Tarkan – Şımarık 💋;Fourth
' -d ';'

max_title=$(printf '%059d' 0 | tr '0' 'A')
check_playlist maximum-title "$max_title" "$max_title
Tarkan – Şımarık 💋
"

printf '%060d' 0 | tr '0' 'A' > "$tmpdir/playlist.txt"
if (cd "$tmpdir" && ./playlist >/dev/null 2>&1); then
  printf 'FAIL: overlong track title should be rejected\n' >&2
  exit 1
fi
printf 'PASS: overlong track title rejected\n'

if (cd "$tmpdir" && ./playlist -d '::' >/dev/null 2>&1); then
  printf 'FAIL: multi-character delimiter should be rejected\n' >&2
  exit 1
fi
printf 'PASS: invalid delimiter rejected\n'
