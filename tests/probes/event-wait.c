// SPDX-FileCopyrightText: 2026 LEIQUIze
// SPDX-License-Identifier: GPL-3.0-or-later
// event-wait.c: vkCmdWaitEvents with the event signalled by the program AFTER submission (allowed since Vulkan 1.0; the conformance tests do not cover it).
// The chip has to wait: only after submission does the program change the data and signal. If it does not wait, it copies the old data.
// gcc -O2 -o event-wait event-wait.c -l:libvulkan.so.1
#include <vulkan/vulkan.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#define T(x) do { VkResult r_ = (x); if (r_) { printf("%s = %d\n", #x, r_); exit(1); } } while (0)
static VkDevice d; static VkPhysicalDevice pd;
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6; }
static VkBuffer buf(unsigned n, unsigned **p) {
  VkBuffer b; T(vkCreateBuffer(d, &(VkBufferCreateInfo){.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = n, .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT}, 0, &b));
  VkMemoryRequirements r; vkGetBufferMemoryRequirements(d, b, &r); VkPhysicalDeviceMemoryProperties mp; vkGetPhysicalDeviceMemoryProperties(pd, &mp);
  unsigned k = 0, want = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT; while (k + 1 < mp.memoryTypeCount && !(r.memoryTypeBits >> k & 1 && (mp.memoryTypes[k].propertyFlags & want) == want)) k++;
  VkDeviceMemory m; T(vkAllocateMemory(d, &(VkMemoryAllocateInfo){.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = r.size, .memoryTypeIndex = k}, 0, &m));
  T(vkBindBufferMemory(d, b, m, 0)); T(vkMapMemory(d, m, 0, VK_WHOLE_SIZE, 0, (void **)p)); return b;
}
int main(void) {
  VkInstance in; T(vkCreateInstance(&(VkInstanceCreateInfo){.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO}, 0, &in)); uint32_t one = 1; vkEnumeratePhysicalDevices(in, &one, &pd);
  T(vkCreateDevice(pd, &(VkDeviceCreateInfo){.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, .queueCreateInfoCount = 1, .pQueueCreateInfos = &(VkDeviceQueueCreateInfo){.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, .queueCount = 1, .pQueuePriorities = (float[]){1}}}, 0, &d));
  VkQueue q; vkGetDeviceQueue(d, 0, 0, &q); enum { N = 16384 }; unsigned *a, *b; VkBuffer from = buf(N * 4, &a), to = buf(N * 4, &b); int bad = 0;
  VkCommandPool cp; T(vkCreateCommandPool(d, &(VkCommandPoolCreateInfo){.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO}, 0, &cp));
  for (int before = 1; before >= 0; before--) {
    VkEvent e; T(vkCreateEvent(d, &(VkEventCreateInfo){.sType = VK_STRUCTURE_TYPE_EVENT_CREATE_INFO}, 0, &e)); VkFence f; T(vkCreateFence(d, &(VkFenceCreateInfo){.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO}, 0, &f));
    VkCommandBuffer cb; T(vkAllocateCommandBuffers(d, &(VkCommandBufferAllocateInfo){.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = cp, .commandBufferCount = 1}, &cb));
    T(vkBeginCommandBuffer(cb, &(VkCommandBufferBeginInfo){.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO}));
    vkCmdWaitEvents(cb, 1, &e, VK_PIPELINE_STAGE_HOST_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, 1, &(VkMemoryBarrier){.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER, .srcAccessMask = VK_ACCESS_HOST_WRITE_BIT, .dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT}, 0, 0, 0, 0);
    vkCmdCopyBuffer(cb, from, to, 1, &(VkBufferCopy){0, 0, N * 4}); T(vkEndCommandBuffer(cb));
    unsigned want = 0x11111111; for (int i = 0; i < N; i++) a[i] = want, b[i] = 0;
    if (before) T(vkSetEvent(d, e));
    double t = now(); T(vkQueueSubmit(q, 1, &(VkSubmitInfo){.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .commandBufferCount = 1, .pCommandBuffers = &cb}, f));
    if (!before) {
      usleep(60000); printf("  60 ms after submission the chip %s\n", vkGetFenceStatus(d, f) == VK_NOT_READY ? "is still waiting" : "HAS FINISHED, without waiting");
      want = 0x22222222; for (int i = 0; i < N; i++) a[i] = want;
      T(vkSetEvent(d, e));
    }
    T(vkWaitForFences(d, 1, &f, 1, 5000000000ull)); t = now() - t; int wrong = 0; for (int i = 0; i < N; i++) wrong += b[i] != want;
    printf("event signalled %-19s %s (%.1f ms)\n", before ? "before submission:" : "after submission:", wrong ? "OLD DATA" : "ok", t); bad += wrong != 0;
  }
  printf("RESULT: %s\n", bad ? "ERROR" : "ALL RIGHT"); return bad;
}
