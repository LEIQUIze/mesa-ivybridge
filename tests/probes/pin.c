// SPDX-FileCopyrightText: 2026 LEIQUIze
// SPDX-License-Identifier: GPL-3.0-or-later
// pin.c: does i915 accept EXEC_OBJECT_PINNED on a gen7 chip with "aliasing" PPGTT? And if another process uses the same address?
// gcc -O2 $(pkg-config --cflags libdrm) -o pin pin.c ; ./pin [address] [rounds]   (run two at once for the second question)
#include <errno.h>
#include <fcntl.h>
#include <libdrm/drm.h>
#include <libdrm/i915_drm.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
static int fd;
static uint32_t create_(uint64_t n) { struct drm_i915_gem_create c = {.size = n}; if (ioctl(fd, DRM_IOCTL_I915_GEM_CREATE, &c)) { perror("create"); exit(1); } return c.handle; }
static void write_(uint32_t h, uint64_t off, const void *p, uint64_t n) { struct drm_i915_gem_pwrite w = {.handle = h, .offset = off, .size = n, .data_ptr = (uintptr_t)p}; ioctl(fd, DRM_IOCTL_I915_GEM_PWRITE, &w); }
static void read_(uint32_t h, uint64_t off, void *p, uint64_t n) { struct drm_i915_gem_pread w = {.handle = h, .offset = off, .size = n, .data_ptr = (uintptr_t)p}; if (ioctl(fd, DRM_IOCTL_I915_GEM_PREAD, &w)) perror("pread"); }
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e6 + t.tv_nsec / 1e3; }
int main(int c, char **v) {
  uint64_t address = c > 1 ? strtoull(v[1], 0, 0) : 0x40000000; int rounds = c > 2 ? atoi(v[2]) : 1, failures = 0;
  if ((fd = open("/dev/dri/renderD128", O_RDWR)) < 0) { perror("renderD128"); return 1; }
  struct drm_i915_gem_context_create cc = {0}; ioctl(fd, DRM_IOCTL_I915_GEM_CONTEXT_CREATE, &cc);
  uint32_t batch = create_(4096), data = create_(1 << 20); double t0 = now();
  for (int k = 0; k < rounds; k++) {
    uint32_t val = 0xcafe0000 + k, cmd[8] = {(0x20 << 23) | (4 - 2) | 0, 0, (uint32_t)address + 64, val, 0x0a << 23, 0};  // MI_STORE_DATA_IMM (gen7), MI_BATCH_BUFFER_END
    write_(batch, 0, cmd, sizeof cmd);
    struct drm_i915_gem_exec_object2 o[2] = {{.handle = data, .offset = address, .flags = EXEC_OBJECT_PINNED | EXEC_OBJECT_WRITE}, {.handle = batch}};
    struct drm_i915_gem_execbuffer2 e = {.buffers_ptr = (uintptr_t)o, .buffer_count = 2, .batch_len = 32, .flags = I915_EXEC_RENDER, .rsvd1 = cc.ctx_id};
    if (ioctl(fd, DRM_IOCTL_I915_GEM_EXECBUFFER2, &e)) { if (++failures < 3) printf("exec failed: %s\n", strerror(errno)); continue; }
    if (k == 0 || k == rounds - 1) {
      uint32_t l = 0; read_(data, 64, &l, 4); failures += l != val;
      printf("address requested %llx, given %llx, the chip wrote %x (expected %x) %s\n", (unsigned long long)address, (unsigned long long)o[0].offset, l, val, l == val ? "ok" : "WRONG");
    }
  }
  printf("%d rounds, %d failures, %.1f us per execbuf\n", rounds, failures, (now() - t0) / rounds); return failures != 0;
}
