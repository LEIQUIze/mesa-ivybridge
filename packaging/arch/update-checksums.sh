#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 LEIQUIze
# SPDX-License-Identifier: GPL-3.0-or-later
# update-checksums.sh: writes the checksums of the files in this folder, and the number of patches, into the PKGBUILD. The patches themselves are applied
# from ../../patches in the order of the file "series"; Git already guarantees their contents. The checksum of Mesa's archive is the one in the official
# announcement of the version: check it there when changing versions.
set -euo pipefail; cd "$(dirname "$0")"
mesa=a517285df253e605b5f5cb3ed600c2b2d44540e32ce46aa118d244bec89b103d
sums="  $mesa"; for f in $(sed -n '/^source=(/,/)$/p' PKGBUILD | tr -d '()"' | tr ' ' '\n' | grep -vE '^source=|^https|^$'); do sums+=$'\n'"  $(sha256sum "$f" | cut -d' ' -f1)"; done
awk -v s="$sums" -v n="$(grep -c . ../../patches/series)" '/^_series=/ {print "_series=" n; next} /^sha256sums=\(/ {print "sha256sums=(\n" s ")"; skip = !/\)/; next} skip {skip = !/\)/; next} {print}' PKGBUILD > PKGBUILD.new && mv PKGBUILD.new PKGBUILD
bash -n PKGBUILD && echo "checksums updated"
