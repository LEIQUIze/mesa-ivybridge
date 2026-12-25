#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 LEIQUIze
# SPDX-License-Identifier: GPL-3.0-or-later
# test-package.sh PACKAGE64 PACKAGE32: installs the packages next to the official Mesa, checks what changed, and removes them. RUN IT AS ROOT IN A THROWAWAY CONTAINER.
# It checks packaging, coexistence and recovery. It does not test the driver: containers have no Ivy Bridge. For that: ivb-driver test, and docs/TESTING.md.
set -u; export LC_ALL=C; r=0; [ "$(id -u)" = 0 ] || { echo "run as root, in a container"; exit 2; }
for t in strings readelf ldd ldconfig pacman find; do command -v $t > /dev/null || { echo "$t is missing: nothing can be checked"; exit 2; }; done
is() { if [ "$2" = "$3" ]; then echo "right  $1"; else echo "WRONG  $1 (expected '$3', got '$2')"; r=1; fi; }
D=/usr/lib/mesa-ivybridge; D32=/usr/lib32/mesa-ivybridge; here=$(dirname "$0")
who() { ldconfig -p | awk '$1 == "libEGL_mesa.so.0" && /x86-64/ {print $NF; exit}'; }
who32() { ldconfig -p | awk '$1 == "libEGL_mesa.so.0" && !/x86-64/ {print $NF; exit}'; }
official() { pacman -Qkk mesa lib32-mesa vulkan-intel lib32-vulkan-intel 2>&1; }
pacman -S --noconfirm --needed mesa lib32-mesa vulkan-intel lib32-vulkan-intel > /dev/null 2>&1; before=$(official); mine=$(who); mine32=$(who32)
is "the official Mesa was whole to begin with" "$(grep -c ' total files, 0 altered files$' <<< "$before") $(grep -v ' total files, 0 altered files$' <<< "$before")" "4 "

pacman -U --noconfirm "$@" > /tmp/install.log 2>&1; is "both packages install" $? 0; is "without errors" "$(grep -iE '^error|command not found|No such file' /tmp/install.log)" ""
for p in mesa-ivybridge lib32-mesa-ivybridge; do is "$p carries the licences and the notices" "$(cd /usr/share/licenses/$p && grep -l 'Permission is hereby granted' MIT > /dev/null && grep -q 'GNU GENERAL PUBLIC LICENSE' GPL-3.0-or-later.txt && grep -q 'Intel Corporation' NOTICES && echo yes)" yes; done
# a second notice in the middle of a file, and those of generated code (the Wayland protocols), were once left out
for w in 'Christian Rau' 'Thorsten.Ohl' 'Xaver Hugl' 'Chromium Authors' 'Bison'; do is "the notices name $w" "$(grep -lF "$w" /usr/share/licenses/{,lib32-}mesa-ivybridge/NOTICES | wc -l)" 2; done
is "both are there, unaltered" "$(pacman -Qkk mesa-ivybridge lib32-mesa-ivybridge 2>&1 | grep -v ' total files, 0 altered files$')" ""
is "no file of the official Mesa changed" "$(official)" "$before"
is "on a computer without Ivy Bridge the system keeps the official driver" "$(who) $(who32)" "$mine $mine32"
is "the switch refuses, and says why" "$(ivb-driver patched 2>&1 | grep -c 'no Ivy Bridge graphics here\|another graphics chip')" 1
is "dependencies, built-in paths and glibc symbols, 64-bit" "$(sh "$here/check-libraries.sh" $D | grep -v '^libraries checked')" ""
is "dependencies, built-in paths and glibc symbols, 32-bit" "$(sh "$here/check-libraries.sh" $D32 | grep -v '^libraries checked')" ""
for l in libEGL_mesa.so.0 libGLX_mesa.so.0 libgbm.so.1 libvulkan_intel_hasvk.so; do for d in $D $D32; do
  is "$d/$l exists and finds everything it needs" "$([ -s "$d/$l" ] && LD_LIBRARY_PATH=$d ldd "$d/$l" > /tmp/ldd 2>&1 && ! grep -q 'not found' /tmp/ldd && echo yes)" yes; done; done
is "the names are those of the official libraries" "$(for l in libEGL_mesa.so.0 libGLX_mesa.so.0 libgbm.so.1; do readelf -d $D/$l | grep SONAME; done | grep -oE 'lib[A-Za-z_]+\.so\.[0-9]' | tr '\n' ' ')" "libEGL_mesa.so.0 libGLX_mesa.so.0 libgbm.so.1 "
is "the Flatpak folder is complete" "$([ -e $D/flatpak/vulkan/icd.d/intel_hasvk_icd.x86_64.json ] && [ -e $D/flatpak/glvnd/egl_vendor.d/50_mesa.json ] && [ -e $D/flatpak/lib/libEGL_mesa.so.0 ] && [ -e $D/flatpak/lib/gbm/dri_gbm.so ] && echo yes)" yes

# with the check of the chip skipped and a test program that always passes, the switch itself: there and back
cp -a $D/bin /tmp/bin64; cp -a $D32/bin /tmp/bin32; for d in $D $D32; do printf '#!/bin/sh\nexit 0\n' > $d/bin/driver-check; done
IVB_FORCE=1 ivb-driver patched > /dev/null; is "switched on: 64-bit programs find the patched driver" "$(who)" "$D/libEGL_mesa.so.0"
is "switched on: 32-bit programs too" "$(who32)" "$D32/libEGL_mesa.so.0"
ivb-driver original > /dev/null; is "switched off: back to the official one" "$(who) $(who32)" "$mine $mine32"
IVB_FORCE=1 ivb-driver patched > /dev/null; is "switched on again, to remove it in use" "$(who) $(who32)" "$D/libEGL_mesa.so.0 $D32/libEGL_mesa.so.0"
cp /tmp/bin64/driver-check $D/bin/; cp /tmp/bin32/driver-check $D32/bin/

is "nothing of the computer that built it" "$(pacman -Qlq mesa-ivybridge lib32-mesa-ivybridge | while read -r f; do [ -f "$f" ] && [ ! -L "$f" ] && strings -a "$f" | grep -E '/home/|/root/|/Users/' | sed "s|^|$f: |"; done | head -5)" ""
pacman -R --noconfirm mesa-ivybridge lib32-mesa-ivybridge > /tmp/remove.log 2>&1; is "removed while switched on" $? 0
is "the system is back to the official driver" "$(who) $(who32)" "$mine $mine32"
# pacman itself keeps a configuration that was changed, as mesa-ivybridge.conf.pacsave
is "nothing is left" "$(find /usr /etc /var/lib -not -path '/usr/share/doc/*' -not -path /etc/mesa-ivybridge.conf.pacsave \( -name '*mesa-ivybridge*' -o -name '*ivb*' \) | head)" ""
is "the official Mesa is intact" "$(official)" "$before"
[ $r = 0 ] && echo "PACKAGES RIGHT" || echo "PACKAGES WRONG"; exit $r
