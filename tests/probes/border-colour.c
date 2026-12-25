// SPDX-FileCopyrightText: 2026 LEIQUIze
// SPDX-License-Identifier: GPL-3.0-or-later
// border-colour.c: reads integer textures outside their border, format by format, and compares with the border colour that was set. On Ivy Bridge most
// formats give another colour: a limit of the chip, listed as a known failure. gcc -O2 -o border-colour border-colour.c -lEGL -lOpenGL
#include "egl.h"
int main(void) {
  open_context(3, 3); GLuint vao; glGenVertexArrays(1, &vao); glBindVertexArray(vao);
  GLuint pu = prog(SCREEN, "#version 330\nuniform usampler2D t;out uvec4 c;void main(){c=texture(t,vec2(5.0));}"), pi = prog(SCREEN, "#version 330\nuniform isampler2D t;out uvec4 c;void main(){c=uvec4(texture(t,vec2(5.0)));}");
  GLuint fb, rt; glGenFramebuffers(1, &fb); glBindFramebuffer(GL_FRAMEBUFFER, fb); glGenTextures(1, &rt); glBindTexture(GL_TEXTURE_2D, rt); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32UI, 1, 1, 0, GL_RGBA_INTEGER, GL_UNSIGNED_INT, 0);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, rt, 0); glViewport(0, 0, 1, 1);
  static const struct { const char *n; GLenum f, e, t; int s; } F[] = {
    {"R32UI", GL_R32UI, GL_RED_INTEGER, GL_UNSIGNED_INT, 0}, {"R32I", GL_R32I, GL_RED_INTEGER, GL_INT, 1}, {"RG32UI", GL_RG32UI, GL_RG_INTEGER, GL_UNSIGNED_INT, 0}, {"RGBA32UI", GL_RGBA32UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT, 0},
    {"R16UI", GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_INT, 0}, {"RG16UI", GL_RG16UI, GL_RG_INTEGER, GL_UNSIGNED_INT, 0}, {"RGBA16UI", GL_RGBA16UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT, 0}, {"R8UI", GL_R8UI, GL_RED_INTEGER, GL_UNSIGNED_INT, 0},
    {"RG8UI", GL_RG8UI, GL_RG_INTEGER, GL_UNSIGNED_INT, 0}, {"RGBA8UI", GL_RGBA8UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT, 0}, {"RGBA8I", GL_RGBA8I, GL_RGBA_INTEGER, GL_INT, 1}, {"RGB10A2UI", GL_RGB10_A2UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT_2_10_10_10_REV, 0}};
  for (unsigned i = 0; i < sizeof F / sizeof *F; i++) {
    GLuint t; glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t); GLuint z[64] = {0}; glTexImage2D(GL_TEXTURE_2D, 0, F[i].f, 4, 4, 0, F[i].e, F[i].t, z);
    GLuint b[4] = {11, 22, 33, i == 11 ? 1 : 44};
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    if (F[i].s) glTexParameterIiv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, (GLint *)b); else glTexParameterIuiv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, b);
    glUseProgram(F[i].s ? pi : pu); glDrawArrays(GL_TRIANGLES, 0, 3); GLuint r[4] = {9, 9, 9, 9}; glReadPixels(0, 0, 1, 1, GL_RGBA_INTEGER, GL_UNSIGNED_INT, r);
    int nc = strstr(F[i].n, "RGB") ? 4 : strstr(F[i].n, "RG") ? 2 : 1; GLuint e[4] = {b[0], nc > 1 ? b[1] : 0, nc > 2 ? b[2] : 0, nc > 3 ? b[3] : 1};
    printf("%-10s border read %u %u %u %u  expected %u %u %u %u  %s\n", F[i].n, r[0], r[1], r[2], r[3], e[0], e[1], e[2], e[3], memcmp(r, e, 16) ? "WRONG" : "ok");
  }
}
