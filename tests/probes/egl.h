// SPDX-FileCopyrightText: 2026 LEIQUIze
// SPDX-License-Identifier: GPL-3.0-or-later
// egl.h: an off-screen OpenGL context and shader helpers for the probes
#define GL_GLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GL/glcorearb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void open_context(int major, int minor) {
  EGLDisplay dpy = eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, 0); EGLint a, b; if (!eglInitialize(dpy, &a, &b)) { puts("no EGL"); exit(1); }
  eglBindAPI(EGL_OPENGL_API); EGLint at[] = {EGL_CONTEXT_MAJOR_VERSION, major, EGL_CONTEXT_MINOR_VERSION, minor, EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT, EGL_NONE};
  EGLContext c = eglCreateContext(dpy, EGL_NO_CONFIG_KHR, EGL_NO_CONTEXT, at); if (!c) { printf("no context %d.%d\n", major, minor); exit(2); } eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, c);
}
static GLuint sh(GLenum t, const char *s) { GLuint o = glCreateShader(t); glShaderSource(o, 1, &s, 0); glCompileShader(o); GLint k; glGetShaderiv(o, GL_COMPILE_STATUS, &k); if (!k) { char l[2000]; glGetShaderInfoLog(o, 2000, 0, l); puts(l); exit(3); } return o; }
static GLuint prog(const char *v, const char *f) { GLuint p = glCreateProgram(); glAttachShader(p, sh(GL_VERTEX_SHADER, v)); glAttachShader(p, sh(GL_FRAGMENT_SHADER, f)); glLinkProgram(p); GLint k; glGetProgramiv(p, GL_LINK_STATUS, &k); if (!k) { char l[2000]; glGetProgramInfoLog(p, 2000, 0, l); puts(l); exit(3); } return p; }
#define SCREEN "#version 330\nvoid main(){vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2);gl_Position=vec4(p*2.0-1.0,0,1);}"
