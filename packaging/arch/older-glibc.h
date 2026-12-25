/* SPDX-FileCopyrightText: 2026 LEIQUIze
   SPDX-License-Identifier: MIT */
/* The driver is also loaded inside Flatpak, whose glibc may be older than Arch's. Only these three functions would ask for glibc 2.43; bound to their
   base version, the same binary serves both (from glibc 2.38 on). */
#if defined(__linux__) && !defined(__ASSEMBLER__)
# if defined(__x86_64__)
#  define IVB_BASE "GLIBC_2.2.5"
# elif defined(__i386__)
#  define IVB_BASE "GLIBC_2.0"
# endif
# ifdef IVB_BASE
__asm__(".symver acosf, acosf@" IVB_BASE);
__asm__(".symver asinf, asinf@" IVB_BASE);
__asm__(".symver atan2f, atan2f@" IVB_BASE);
# endif
#endif
