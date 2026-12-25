// SPDX-FileCopyrightText: 2026 LEIQUIze
// SPDX-License-Identifier: GPL-3.0-or-later
// driver-check.c: quick proof (under 1 s) that the graphics driver draws right. ivb-driver runs it before the login screen.
// Creating a context is not enough: each path draws or copies and checks the result. Exits with 0 only if all pass.
#define EGL_EGLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <fcntl.h>
#include <gbm.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <vulkan/vulkan.h>
static int bad_count;
static void say(const char *n, int ok, const char *d) { printf("  %-10s %-6s %s\n", n, ok ? "ok" : "FAILED", d ? d : ""); fflush(stdout); bad_count += !ok; }
static GLuint sh(GLenum t, const char *s) { GLuint x = glCreateShader(t); glShaderSource(x, 1, &s, 0); glCompileShader(x); return x; }
static int draw_(int es) { // the left half gets the shader's colour; the right half keeps the clear colour
  const char *c = es ? "#version 300 es\nprecision highp float;\n" : "#version 330\n"; char v[400], f[200]; unsigned char p[2][4]; GLuint t, b, g = glCreateProgram(), a;
  snprintf(v, sizeof v, "%svoid main(){ gl_Position = vec4(gl_VertexID == 1 ? 0.0 : -1.0, gl_VertexID == 2 ? 3.0 : -1.0, 0, 1); if (gl_VertexID == 1) gl_Position = vec4(-1, -3, 0, 1); if (gl_VertexID == 0) gl_Position = vec4(-1, 3, 0, 1); if (gl_VertexID == 2) gl_Position = vec4(1, 0, 0, 1); }", c);
  snprintf(f, sizeof f, "%sout vec4 o; void main(){ o = vec4(0.2, 0.4, 0.6, 1); }", c);
  glAttachShader(g, sh(GL_VERTEX_SHADER, v)); glAttachShader(g, sh(GL_FRAGMENT_SHADER, f)); glLinkProgram(g); glGenVertexArrays(1, &a); glBindVertexArray(a); glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t); glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, 64, 64); glGenFramebuffers(1, &b); glBindFramebuffer(GL_FRAMEBUFFER, b); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t, 0);
  glViewport(0, 0, 64, 64); glClearColor(1, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); glUseProgram(g); glDrawArrays(GL_TRIANGLES, 0, 3); glReadPixels(4, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p[0]); glReadPixels(62, 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p[1]);
  return glGetError() == 0 && p[0][0] == 51 && p[0][1] == 102 && p[0][2] == 153 && p[1][0] == 255 && p[1][1] == 0;
}
static void gl(EGLDisplay d, int es) {
  static const int V[2][6] = {{46, 45, 43, 42, 33, 0}, {32, 31, 30, 0}}; EGLContext x = 0; const char *n = es ? "OpenGL ES" : "OpenGL"; eglBindAPI(es ? EGL_OPENGL_ES_API : EGL_OPENGL_API);
  for (const int *v = V[es]; *v && !x; v++) x = eglCreateContext(d, EGL_NO_CONFIG_KHR, 0, (EGLint[]){EGL_CONTEXT_MAJOR_VERSION, *v / 10, EGL_CONTEXT_MINOR_VERSION, *v % 10, EGL_NONE});
  if (!x || !eglMakeCurrent(d, 0, 0, x)) { say(n, 0, "no context"); return; }
  char s[200]; snprintf(s, sizeof s, "%s", (const char *)glGetString(GL_VERSION)); int soft = !!strstr((const char *)glGetString(GL_RENDERER), "softpipe") || !!strstr((const char *)glGetString(GL_RENDERER), "llvmpipe");
  int ok = draw_(es); say(n, ok && !soft, soft ? "software rendering: the chip did not answer" : s); eglMakeCurrent(d, 0, 0, 0); eglDestroyContext(d, x);
}
static void gbm(void) { // the path of the desktop: a buffer on the chip, exported and brought back as an image
  int fd = open("/dev/dri/renderD128", O_RDWR | O_CLOEXEC); struct gbm_device *g = fd < 0 ? 0 : gbm_create_device(fd); struct gbm_bo *b = g ? gbm_bo_create(g, 64, 64, GBM_FORMAT_XRGB8888, GBM_BO_USE_RENDERING) : 0; int f = b ? gbm_bo_get_fd(b) : -1, ok = 0;
  EGLDisplay d = f < 0 ? 0 : eglGetPlatformDisplay(EGL_PLATFORM_GBM_KHR, g, 0); if (d && eglInitialize(d, 0, 0)) { PFNEGLCREATEIMAGEKHRPROC ci = (void *)eglGetProcAddress("eglCreateImageKHR"); eglBindAPI(EGL_OPENGL_ES_API);
    EGLImageKHR i = ci ? ci(d, EGL_NO_CONTEXT, EGL_LINUX_DMA_BUF_EXT, 0, (EGLint[]){EGL_WIDTH, 64, EGL_HEIGHT, 64, EGL_LINUX_DRM_FOURCC_EXT, GBM_FORMAT_XRGB8888, EGL_DMA_BUF_PLANE0_FD_EXT, f, EGL_DMA_BUF_PLANE0_OFFSET_EXT, 0, EGL_DMA_BUF_PLANE0_PITCH_EXT, gbm_bo_get_stride(b), EGL_NONE}) : 0; ok = !!i; }
  say("GBM", ok, ok ? gbm_device_get_backend_name(g) : "the desktop would not start"); }
static void vk(void) {
#define V(x) if ((x) != VK_SUCCESS) { say("Vulkan", 0, #x); return; }
  VkInstance in; uint32_t n = 1, *m; VkPhysicalDevice p; VkPhysicalDeviceProperties pr; VkDevice d; VkQueue q; VkBuffer b; VkMemoryRequirements r; VkPhysicalDeviceMemoryProperties mp; VkDeviceMemory me; VkCommandPool cp; VkCommandBuffer cb; char s[300];
  V(vkCreateInstance(&(VkInstanceCreateInfo){.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = &(VkApplicationInfo){.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO, .apiVersion = VK_API_VERSION_1_3}}, 0, &in)); if (vkEnumeratePhysicalDevices(in, &n, &p) < 0 || !n) { say("Vulkan", 0, "no device"); return; }
  VkPhysicalDeviceDriverProperties dp = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES}; VkPhysicalDeviceProperties2 p2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &dp}; vkGetPhysicalDeviceProperties(p, &pr); if (pr.apiVersion >= VK_API_VERSION_1_2) vkGetPhysicalDeviceProperties2(p, &p2);
  V(vkCreateDevice(p, &(VkDeviceCreateInfo){.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, .queueCreateInfoCount = 1, .pQueueCreateInfos = &(VkDeviceQueueCreateInfo){.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, .queueCount = 1, .pQueuePriorities = (float[]){1}}}, 0, &d)); vkGetDeviceQueue(d, 0, 0, &q);
  V(vkCreateBuffer(d, &(VkBufferCreateInfo){.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = 65536, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT}, 0, &b)); vkGetBufferMemoryRequirements(d, b, &r); vkGetPhysicalDeviceMemoryProperties(p, &mp); uint32_t k = 0; while (k < mp.memoryTypeCount && !(r.memoryTypeBits >> k & 1 && (mp.memoryTypes[k].propertyFlags & 6) == 6)) k++;
  V(vkAllocateMemory(d, &(VkMemoryAllocateInfo){.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = r.size, .memoryTypeIndex = k}, 0, &me)); V(vkBindBufferMemory(d, b, me, 0)); V(vkMapMemory(d, me, 0, VK_WHOLE_SIZE, 0, (void **)&m)); memset(m, 0, 65536);
  V(vkCreateCommandPool(d, &(VkCommandPoolCreateInfo){.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO}, 0, &cp)); V(vkAllocateCommandBuffers(d, &(VkCommandBufferAllocateInfo){.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = cp, .commandBufferCount = 1}, &cb)); V(vkBeginCommandBuffer(cb, &(VkCommandBufferBeginInfo){.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO})); vkCmdFillBuffer(cb, b, 0, VK_WHOLE_SIZE, 0x12345678); V(vkEndCommandBuffer(cb));
  V(vkQueueSubmit(q, 1, &(VkSubmitInfo){.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .commandBufferCount = 1, .pCommandBuffers = &cb}, 0)); V(vkQueueWaitIdle(q)); int ok = pr.vendorID == 0x8086 && pr.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU; for (int i = 0; i < 16384; i++) ok &= m[i] == 0x12345678;
  snprintf(s, sizeof s, "%u.%u %s", VK_API_VERSION_MAJOR(pr.apiVersion), VK_API_VERSION_MINOR(pr.apiVersion), dp.driverInfo); say("Vulkan", ok, s);
}
int main(void) {
  EGLDisplay d = eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, 0); if (!d || !eglInitialize(d, 0, 0)) say("EGL", 0, "does not start"); else { gl(d, 0); gl(d, 1); }
  gbm(); vk(); return bad_count != 0;
}
