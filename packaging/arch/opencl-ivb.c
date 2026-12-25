// SPDX-FileCopyrightText: 2026 LEIQUIze
// SPDX-License-Identifier: GPL-3.0-or-later
// opencl-ivb.c: turns on OpenCL for this chip without an environment variable. Mesa's OpenCL (Rusticl, package opencl-mesa in Arch) does not know the chip
// directly, but works on top of Vulkan (zink) when RUSTICL_ENABLE=zink. The OpenCL loader reads /etc/OpenCL/vendors in order and opens
// this library first; all it does is make that choice, if nobody has, and say that it has no platform of its own. Rusticl does the rest.
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// only while the patched driver is in use (ivb-driver creates this file): on top of the official Vulkan driver Rusticl crashes the program
__attribute__((constructor)) static void choose(void) { if (!access("/etc/ld.so.conf.d/00-mesa-ivybridge.conf", F_OK)) setenv("RUSTICL_ENABLE", "zink", 0); }
int clIcdGetPlatformIDsKHR(unsigned n, void **p, unsigned *q) { (void)n; (void)p; if (q) *q = 0; return -1001; }  // CL_PLATFORM_NOT_FOUND_KHR
void *clGetExtensionFunctionAddress(const char *f) { return strcmp(f, "clIcdGetPlatformIDsKHR") ? 0 : (void *)clIcdGetPlatformIDsKHR; }
int clGetPlatformInfo(void *p, unsigned n, size_t t, void *v, size_t *r) { (void)p; (void)n; (void)t; (void)v; (void)r; return -32; }  // CL_INVALID_PLATFORM
