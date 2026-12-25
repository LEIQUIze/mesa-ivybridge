#!/bin/sh
# SPDX-FileCopyrightText: 2026 LEIQUIze
# SPDX-License-Identifier: GPL-3.0-or-later
# collect-notices.sh NOTICES < list of source files: writes to NOTICES every comment of those files that speaks of copyright or of a licence, once per
# different text, with the files it came from. The licences of Mesa's code ask for these notices to go with every copy, compiled ones included. A file can have
# several: code that came from somewhere else keeps its own, often in the middle.
# At the end it checks the result in another way: every line of those files with "copyright" and a year has to be there. If one is missing, it fails.
set -u; export LC_ALL=C; out=${1:?file to write}; list=$(mktemp) || exit 1; trap 'rm -f "$list" "$list".*' EXIT; cat > "$list"
[ -s "$list" ] || { echo "collect-notices.sh: no files in the list" >&2; exit 1; }
while IFS= read -r f; do [ -r "$f" ] || { echo "collect-notices.sh: cannot read $f" >&2; exit 1; }; done < "$list"
awk '
  function keep(   t) {  # a comment has ended
    if (tolower(text) ~ /copyright|\(c\) *(19|20)[0-9][0-9]|spdx-license-identifier|permission is hereby|redistribution and use|public domain|general public license|licen[cs]ed under/) {
      t = text; sub(/^[ \t\n]+/, "", t); sub(/[ \t\n]+$/, "", t)
      if (!(t in count)) { order[++n] = t; count[t] = 0 }
      if (last[t] != name) { last[t] = name; if (count[t]++ < 3) files[t] = files[t] " " short }
      found = 1
    }
    text = ""
  }
  {
    name = short = $0; sub(/^.*mesa-[0-9.]+\//, "", short); found = 0; text = ""; ends = ""; string = 0; body = ""; size = 0; inside = 0; python = name ~ /\.py$/
    while ((getline line < name) > 0) {
      sub(/\r$/, "", line)
      # a text between three quotes, in Python: a licence there may have no comment marks. Longer ones are templates, whose comments are found like any other
      quotes = python ? gsub(/"""|\047\047\047/, "&", line) : 0
      if (string) { body = body line "\n"; size++ }
      if (quotes % 2) { if (string && size <= 60 && !inside) { keep(); text = body; keep(); ends = "" } string = !string; body = ""; size = 0; inside = found; if (string) { body = line "\n"; inside = 0 } }
      if (ends != "") {
        e = index(line, ends); piece = e ? substr(line, 1, e - 1) : line; sub(/^[ \t]*\*+ ?/, "", piece); text = text piece "\n"; if (e) ends = ""
      } else if ((index(line, "/*") || index(line, "<")) && match(line, /\/\*|<!--|<copyright>/)) {
        ends = substr(line, RSTART, 2) == "/*" ? "*/" : substr(line, RSTART, 4) == "<!--" ? "-->" : "</copyright>"
        piece = substr(line, RSTART + RLENGTH); sub(/^\*+ ?/, "", piece); e = index(piece, ends); if (e) { piece = substr(piece, 1, e - 1); ends = "" } text = text piece "\n"
      } else if (match(line, /^[ \t]*(\/\/+|#+)( |$)/)) text = text substr(line, RLENGTH + 1) "\n"
      else if (text != "") keep()
    }
    close(name); keep(); if (!found) none[++m] = short
  }
  END {
    bar = "----------------------------------------------------------------------"
    for (k = 1; k <= n; k++) { t = order[k]; printf("%s\n%d file%s:%s%s\n\n%s\n\n", bar, count[t], count[t] > 1 ? "s" : "", files[t], count[t] > 3 ? " ..." : "", t) }
    if (m) { printf("%s\n%d files without a notice of their own. license.rst has what Mesa says of its code as a whole: most of it is under the MIT licence. src/util/blake3 comes from\nhttps://github.com/BLAKE3-team/BLAKE3, which its authors released into the public domain with CC0 1.0 or, alternatively, under the Apache License 2.0.\n\n", bar, m); for (k = 1; k <= m; k++) print none[k] }
  }' "$list" > "$out" || exit 1
# the other way: no idea of what a comment is, only lines, from the word to the end of the line, or of the quoted text in which a program
# writes it. Only letters and digits are compared, because the marks around them differ
plain() { tr -cs 'A-Za-z0-9\n' ' ' | sed 's/^ *//; s/ *$//'; }
tr '\n' '\0' < "$list" | xargs -0 cat | grep -oiE '(copyright|\(c\) *(19|20)[0-9][0-9])[^"\\'"'"']*' | grep -E '(19|20)[0-9][0-9]' | plain | sort -u > "$list.want"
plain < "$out" | tr '\n' ' ' | tr -s ' ' > "$list.have"
awk 'NR == FNR { have = have $0; next } !index(have, $0)' "$list.have" "$list.want" > "$list.missing"
[ -s "$list.want" ] || { echo "collect-notices.sh: these files have no notices at all, which cannot be right" >&2; exit 1; }
if [ -s "$list.missing" ]; then echo "collect-notices.sh: these lines are in the source and not in $out:" >&2; cat "$list.missing" >&2; exit 1; fi
echo "collect-notices.sh: $(wc -l < "$list") files, $(wc -l < "$list.want") different lines of copyright, all of them in $out"
