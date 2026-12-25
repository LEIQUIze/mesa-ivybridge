#!/bin/sh
# SPDX-FileCopyrightText: 2026 LEIQUIze
# SPDX-License-Identifier: GPL-3.0-or-later
# collect-notices.sh < list of source files: writes the copyright and licence notice at the top of each one, once per different text, with the files it came
# from. The licences of Mesa's code ask for these notices to go with every copy, compiled ones included. Files without a notice are listed at the end.
export LC_ALL=C
xargs -d '\n' awk '
  function finish(   k) {
    if (name == "") return
    if (text ~ /[Cc]opyright|SPDX-License|[Pp]ermission|[Ll]icense/) { k = text; if (!(k in files)) order[++n] = k; files[k] = files[k] ((count[k]++ < 3) ? " " name : ""); }
    else none[++m] = name
  }
  FNR == 1 { finish(); name = FILENAME; sub(/^.*mesa-[0-9.]+\//, "", name); text = ""; block = 0; done = 0; }
  done || FNR > 120 { next }
  {
    line = $0; sub(/\r$/, "", line)
    if (block) { end = index(line, "*/"); if (end) line = substr(line, 1, end - 1); sub(/^[ \t]*\*+ ?/, "", line); text = text line "\n"; if (end) { block = 0; if (text ~ /[Cc]opyright|SPDX-License/) done = 1; else text = "" } next }
    if (match(line, /^[ \t]*\/\*/)) { line = substr(line, RLENGTH + 1); sub(/^\*+ ?/, "", line); end = index(line, "*/"); if (end) { text = text substr(line, 1, end - 1) "\n" } else { block = 1; text = text line "\n" } next }
    if (match(line, /^[ \t]*(\/\/|#+)( |$)/)) { text = text substr(line, RLENGTH + 1) "\n"; next }
    if (line ~ /^[ \t]*$|^#!|^"""/) next
    if (text ~ /[Cc]opyright|SPDX-License/) done = 1
    else if (FNR > 40) done = 1
  }
  END {
    finish()
    for (k = 1; k <= n; k++) printf("----------------------------------------------------------------------\n%d file%s:%s%s\n\n%s\n", count[order[k]], count[order[k]] > 1 ? "s" : "", files[order[k]], count[order[k]] > 3 ? " ..." : "", order[k])
    if (m) { printf "----------------------------------------------------------------------\n%d files without a notice of their own; Mesa as a whole is under the MIT licence:\n", m; for (k = 1; k <= m; k++) print none[k] }
  }'
