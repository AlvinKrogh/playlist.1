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
  "$root/tests/test_word_sampling.c" "$root/src/word_sampling.c" \
  -o "$tmpdir/test_word_sampling"
"$tmpdir/test_word_sampling"

"$cc" -std=gnu23 -Wall -Wextra -Wpedantic -I"$root/include" \
  "$root/src/main.c" "$root/src/singly_linked_list.c" \
  -o "$tmpdir/playlist"

"$cc" -std=gnu23 -Wall -Wextra -Wpedantic -I"$root/include" \
  "$root/src/shuffling_words.c" "$root/src/word_sampling.c" \
  -o "$tmpdir/shuffling_words"
"$cc" -std=gnu23 -Wall -Wextra -Wpedantic \
  "$root/src/two_dice_statistics.c" -o "$tmpdir/two_dice_statistics"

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

"$tmpdir/shuffling_words" 3 > "$tmpdir/selected_words.txt"
awk '
  NR == 1 { if ($0 != "Selected words:") exit 1; next }
  {
    if ($0 !~ /^(cat|jumps|red|quickly|moon)$/ || seen[$0]++)
      exit 1
    count++
  }
  END { if (count != 3) exit 1 }
' "$tmpdir/selected_words.txt"
printf 'PASS: word sample contains requested distinct words\n'

if "$tmpdir/shuffling_words" 6 >/dev/null 2>&1; then
  printf 'FAIL: oversized word sample should be rejected\n' >&2
  exit 1
fi

"$tmpdir/two_dice_statistics" 36000 > "$tmpdir/dice_statistics.csv"
awk -F, '
  NR == 1 { if ($0 != "sum,count,percentage") exit 1; next }
  {
    rows++
    if (NF != 3 || $1 != rows + 1)
      exit 1
    total += $2
  }
  END { if (rows != 11 || total != 36000) exit 1 }
' "$tmpdir/dice_statistics.csv"
printf 'PASS: dice statistics cover all sums and rolls\n'

if "$tmpdir/two_dice_statistics" 0 >/dev/null 2>&1; then
  printf 'FAIL: zero dice rolls should be rejected\n' >&2
  exit 1
fi
