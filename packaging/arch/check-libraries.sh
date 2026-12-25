#!/bin/sh
# SPDX-FileCopyrightText: 2026 LEIQUIze
# SPDX-License-Identifier: GPL-3.0-or-later
# check-libraries.sh folder...: what the finished driver demands from the system. Fails if there is a new dependency, a built-in path (only the library's
# own folder, $ORIGIN, is allowed, and whoever uses libgallium MUST have it: otherwise Flatpak programs lose graphics when its name changes), or a symbol
# from a glibc newer than 2.38. That keeps the package safe from updates of the distribution and useful inside Flatpak.
ok=' libEGL_mesa.so.0 libX11-xcb.so.1 libX11.so.6 libXext.so.6 libXxf86vm.so.1 libc.so.6 libdrm.so.2 libelf.so.1 libexpat.so.1 libgbm.so.1 libgcc_s.so.1 libm.so.6 libstdc++.so.6 libudev.so.1 libwayland-client.so.0 libxcb-dri3.so.0 libxcb-glx.so.0 libxcb-keysyms.so.1 libxcb-present.so.0 libxcb-randr.so.0 libxcb-shm.so.0 libxcb-sync.so.1 libxcb-xfixes.so.0 libxcb.so.1 libxshmfence.so.1 libz.so.1 libzstd.so.1 ld-linux-x86-64.so.2 ld-linux.so.2 '
r=0; for t in readelf objdump; do command -v $t > /dev/null || { echo "$t is missing: nothing can be checked"; exit 1; }; done
for d in "$@"; do
  for b in "$d"/*.so* "$d"/gbm/*.so; do
    [ -L "$b" ] && continue; [ -e "$b" ] || { echo "$d: no libraries"; r=1; break; }
    for n in $(readelf -d "$b" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p'); do
      case $n in libgallium-*) [ -e "$d/$n" ] || { echo "$b: $n is missing"; r=1; };; *) case "$ok" in *" $n "*) ;; *) echo "$b: unexpected dependency: $n"; r=1;; esac;; esac
    done
    c=$(readelf -d "$b" | sed -n 's/.*(R[UN]*PATH).*\[\(.*\)\]/\1/p')
    case $c in '$ORIGIN:$ORIGIN/..') ;; '') readelf -d "$b" | grep -q 'NEEDED.*libgallium-' && { echo "$b: uses libgallium and does not look in its own folder"; r=1; };; *) echo "$b: built-in path: $c"; r=1;; esac
    v=$(objdump -T "$b" | grep -oE 'GLIBC_2\.[0-9]+' | cut -d. -f2 | sort -n | tail -1); [ "${v:-0}" -le 38 ] || { echo "$b: needs glibc 2.$v:$(objdump -T "$b" | awk -v v="(GLIBC_2.$v)" '$(NF-1) == v {printf " %s", $NF}')"; r=1; }
  done
done
[ $r = 0 ] && echo "libraries checked: $*"; exit $r
