// SPDX-FileCopyrightText: 2026 LEIQUIze
// SPDX-License-Identifier: GPL-3.0-or-later
// versions.c: tells which versions of OpenGL, OpenGL ES and Vulkan the driver in use gives, by creating real contexts.
#define VK_NO_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GL/gl.h>
#include <vulkan/vulkan.h>
#include <stdio.h>
VkResult vkCreateInstance(const VkInstanceCreateInfo *, const VkAllocationCallbacks *, VkInstance *); VkResult vkEnumeratePhysicalDevices(VkInstance, uint32_t *, VkPhysicalDevice *); void vkGetPhysicalDeviceProperties(VkPhysicalDevice, VkPhysicalDeviceProperties *);
int main(void) {
    int good_count = 0; EGLDisplay d = eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, 0); if (!d || !eglInitialize(d, 0, 0)) { printf("no EGL\n"); return 1; }
    for (int es = 0; es < 2; es++) { eglBindAPI(es ? EGL_OPENGL_ES_API : EGL_OPENGL_API); EGLConfig c; EGLint n, at[] = {EGL_RENDERABLE_TYPE, es ? EGL_OPENGL_ES3_BIT : EGL_OPENGL_BIT, EGL_SURFACE_TYPE, 0, EGL_NONE}; eglChooseConfig(d, at, &c, 1, &n);
        for (int v = es ? 32 : 46; v >= 30; v = v == 40 ? 33 : v - 1) { EGLint a[] = {EGL_CONTEXT_MAJOR_VERSION, v / 10, EGL_CONTEXT_MINOR_VERSION, v % 10, EGL_NONE}; EGLContext x = eglCreateContext(d, n ? c : EGL_NO_CONFIG_KHR, 0, a); if (x) { eglMakeCurrent(d, 0, 0, x); printf("%-9s %d.%d   %s\n", es ? "OpenGL ES" : "OpenGL", v / 10, v % 10, glGetString(GL_RENDERER)); eglMakeCurrent(d, 0, 0, 0); eglDestroyContext(d, x); good_count++; break; } } }
    VkInstance in; uint32_t n = 1; VkPhysicalDevice p; VkPhysicalDeviceProperties pr; if (vkCreateInstance(&(VkInstanceCreateInfo){.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO}, 0, &in) == VK_SUCCESS && vkEnumeratePhysicalDevices(in, &n, &p) >= 0 && n) { vkGetPhysicalDeviceProperties(p, &pr); printf("Vulkan    %d.%d   %s\n", VK_API_VERSION_MAJOR(pr.apiVersion), VK_API_VERSION_MINOR(pr.apiVersion), pr.deviceName); good_count++; }
    return good_count != 3;
}
