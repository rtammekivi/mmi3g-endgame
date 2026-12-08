#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include "hg.h"
#include "hgl.h"

int hglHasExtension(const char *name)
{
    const char *s, *p;
    const unsigned char *e;

    if (strchr(name, ' ') != 0 || *name == 0)
        return 0;
    s = (const char *)glGetString(GL_EXTENSIONS);
    for (;;) {
        p = strstr(s, name);
        if (p == 0)
            return 0;
        e = (const unsigned char *)p + strlen(name);
        if ((p == s || p[-1] == ' ') && (*e == ' ' || *e == 0))
            return 1;
        s = (const char *)e;
    }
}

int hglBufferCreate(HGLRenderer *r, HGLBuffer *b, const void *data, int count, int size, int type)
{
    b->count = count;
    b->type = type;
    b->data = hgAlloc(r->ctx, count * size, 0, 0, 0);
    if (b->data == 0) {
        hgFree(r->ctx, b);
        return 0;
    }
    if (data != 0)
        memcpy(b->data, data, count * size);
    return 1;
}

void hglBufferDestroy(HGLRenderer *r, HGLBuffer *b)
{
    if (b->data != 0)
        hgFree(r->ctx, b->data);
}

void hglBufferBind(HGLRenderer *r, HGLBuffer *b)
{
    void *p = b->data;
    GLenum target = b->type == 2 ? GL_ELEMENT_ARRAY_BUFFER : GL_ARRAY_BUFFER;

    if (r->vbo)
        r->bindBuffer(target, 0);
    switch (b->type) {
    case 0:
        glVertexPointer(2, GL_FLOAT, 0, p);
        break;
    case 1:
        glTexCoordPointer(2, GL_FLOAT, 0, p);
        break;
    case 4:
        glColorPointer(4, GL_UNSIGNED_BYTE, 0, p);
        break;
    }
}

void hglCombinerSetup(HGLRenderer *r, int enable, int mode)
{
    if (!(r->flags & 1))
        return;
    if (!(r->flags & 2)) {
        GLfloat white[4];

        white[0] = 1.0f;
        white[1] = 1.0f;
        white[2] = 1.0f;
        white[3] = 1.0f;
        r->combinerParameteri(GL_NUM_GENERAL_COMBINERS_NV, 1);
        r->combinerParameterfv(GL_CONSTANT_COLOR0_NV, white);
        r->combinerInput(GL_COMBINER0_NV, GL_RGB, GL_VARIABLE_A_NV, GL_PRIMARY_COLOR_NV, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
        r->combinerInput(GL_COMBINER0_NV, GL_RGB, GL_VARIABLE_B_NV, GL_PRIMARY_COLOR_NV, GL_UNSIGNED_IDENTITY_NV, GL_ALPHA);
        r->combinerInput(GL_COMBINER0_NV, GL_RGB, GL_VARIABLE_D_NV, GL_TEXTURE0, GL_UNSIGNED_IDENTITY_NV, GL_ALPHA);
        r->combinerInput(GL_COMBINER0_NV, GL_ALPHA, GL_VARIABLE_A_NV, GL_PRIMARY_COLOR_NV, GL_UNSIGNED_IDENTITY_NV, GL_ALPHA);
        r->combinerInput(GL_COMBINER0_NV, GL_ALPHA, GL_VARIABLE_B_NV, GL_TEXTURE0, GL_UNSIGNED_IDENTITY_NV, GL_ALPHA);
        r->combinerOutput(GL_COMBINER0_NV, GL_RGB, GL_SPARE0_NV, GL_SPARE1_NV, GL_DISCARD_NV, GL_NONE, GL_NONE, 0, 0, 0);
        r->combinerOutput(GL_COMBINER0_NV, GL_ALPHA, GL_SPARE0_NV, GL_DISCARD_NV, GL_DISCARD_NV, GL_NONE, GL_NONE, 0, 0, 0);
        r->finalCombinerInput(GL_VARIABLE_A_NV, GL_ZERO, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
        r->finalCombinerInput(GL_VARIABLE_B_NV, GL_ZERO, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
        r->finalCombinerInput(GL_VARIABLE_C_NV, GL_ZERO, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
        r->finalCombinerInput(GL_VARIABLE_D_NV, GL_E_TIMES_F_NV, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
        r->finalCombinerInput(GL_VARIABLE_E_NV, GL_SPARE0_NV, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
        r->finalCombinerInput(GL_VARIABLE_F_NV, GL_SPARE1_NV, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
        r->finalCombinerInput(GL_VARIABLE_G_NV, GL_SPARE0_NV, GL_UNSIGNED_IDENTITY_NV, GL_ALPHA);
        r->combinerInput(GL_COMBINER0_NV, GL_RGB, GL_VARIABLE_C_NV, GL_TEXTURE0, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
        r->flags |= 2;
    }
    if (!enable) {
        if (r->flags & 4) {
            glDisable(GL_REGISTER_COMBINERS_NV);
            r->flags &= ~4;
            return;
        }
    }
    if (!enable)
        return;
    if (!(r->flags & 4)) {
        glEnable(GL_REGISTER_COMBINERS_NV);
        r->flags |= 4;
    }
    if (!(r->flags & 8)) {
        if (mode == 1)
            goto toggle;
        return;
    }
    if (mode != 0)
        return;
toggle:
    if (mode != 0)
        r->combinerInput(GL_COMBINER0_NV, GL_RGB, GL_VARIABLE_C_NV, GL_CONSTANT_COLOR0_NV, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
    else
        r->combinerInput(GL_COMBINER0_NV, GL_RGB, GL_VARIABLE_C_NV, GL_TEXTURE0, GL_UNSIGNED_IDENTITY_NV, GL_RGB);
    r->flags ^= 8;
}

void hglInitState(HGLRenderer *r)
{
    glDisable(GL_LIGHTING);
    glDisable(GL_DITHER);
    glDisable(GL_FOG);
    glDisable(GL_ALPHA_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_SCISSOR_TEST);
    glDisable(GL_CULL_FACE);
    glShadeModel(GL_FLAT);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_FASTEST);
    glColorMask(1, 1, 1, 1);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(r->texTarget);
    glTexEnvx(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glClearStencil(0);
}

HGLRenderer *hglRendererCreate(void *ctx)
{
    HGLRenderer *r = hgAlloc(ctx, sizeof(HGLRenderer), 0, 0, 0);

    if (r == 0)
        return 0;
    r->texMemory = 0;
    r->flags = 0;
    r->vbo = 0;
    r->ctx = ctx;
    r->boundTexture = 0;
    r->width = -1;
    r->height = -1;
    r->nextTexture = 1;
    r->yUp = 0;
    r->stencil = 0;
    r->texTarget = GL_TEXTURE_2D;
    r->vbo = hglHasExtension("GL_OES_vertex_buffer_object");
    if (r->vbo) {
        r->genBuffers = (void (*)(GLsizei, GLuint *))eglGetProcAddress("glGenBuffersOES");
        r->bindBuffer = (void (*)(GLenum, GLuint))eglGetProcAddress("glBindBufferOES");
        r->bufferData = (void (*)(GLenum, GLsizeiptr, const GLvoid *, GLenum))eglGetProcAddress("glBufferDataOES");
        r->deleteBuffers = (void (*)(GLsizei, const GLuint *))eglGetProcAddress("glDeleteBuffersOES");
        if (r->genBuffers == 0 || r->bindBuffer == 0 || r->bufferData == 0 || r->deleteBuffers == 0) {
            hgLog(2, "Required GL_OES_vertex_buffer_object functions not found");
            r->vbo = 0;
        }
    }
    if (!hglHasExtension("GL_EXT_bgra"))
        return 0;
    if (hglHasExtension("GL_NV_register_combiners")) {
        r->combinerParameteri = (void (*)(GLenum, GLint))eglGetProcAddress("glCombinerParameteriNV");
        r->combinerParameterfv = (void (*)(GLenum, const GLfloat *))eglGetProcAddress("glCombinerParameterfvNV");
        r->combinerInput = (void (*)(GLenum, GLenum, GLenum, GLenum, GLenum, GLenum))eglGetProcAddress("glCombinerInputNV");
        r->combinerOutput = (void (*)(GLenum, GLenum, GLenum, GLenum, GLenum, GLenum, GLenum, GLboolean, GLboolean,
                                      GLboolean))eglGetProcAddress("glCombinerOutputNV");
        r->finalCombinerInput = (void (*)(GLenum, GLenum, GLenum, GLenum))eglGetProcAddress("glFinalCombinerInputNV");
        if (r->combinerParameteri != 0 && r->combinerParameterfv != 0 && r->combinerInput != 0 &&
            r->combinerOutput != 0 && r->finalCombinerInput != 0)
            r->flags |= 1;
    }
    if (hglHasExtension("GL_NV_texture_rectangle"))
        r->texTarget = GL_TEXTURE_RECTANGLE_NV;
    hglInitState(r);
    return r;
}

void hglRendererDestroy(HGLRenderer *r)
{
    hgFree(r->ctx, r);
}

void hglGetMaxTextureSize(HGLRenderer *r, GLint *w, GLint *h)
{
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, w);
    *h = *w;
}

void hglSetProjection(HGLRenderer *r)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glTranslatef(-1.0f, 1.0f, 0.0f);
    glScalef(2.0f / r->width, -2.0f / r->height, 1.0f);
    glMatrixMode(GL_MODELVIEW);
}

void hglSetViewport(HGLRenderer *r, int w, int h)
{
    r->height = h;
    r->width = w;
    glViewport(0, 0, w, h);
    glScissor(0, 0, w, h);
    hglSetProjection(r);
}

void hglSetScissor(HGLRenderer *r, int x, int y, int w, int h)
{
    glScissor(x, r->yUp == 0 ? r->height - h - y : y, w, h);
}

void hglSetColor(HGLRenderer *r, unsigned int argb)
{
    glColor4f(hgByteToFloat((argb >> 16) & 0xff), hgByteToFloat((argb >> 8) & 0xff), hgByteToFloat(argb & 0xff),
              hgByteToFloat(argb >> 24));
}

static __inline__ int hglPow2(int v)
{
    int p = 1;

    while (p < v)
        p += p;
    return p;
}

static __inline__ void hglTextureBind(HGLRenderer *r, HGLTexture *t)
{
    if (r->boundTexture != t->id) {
        glBindTexture(r->texTarget, t->name);
        r->boundTexture = t->id;
    }
    glTexParameterx(r->texTarget, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameterx(r->texTarget, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
}

HGLTexture *hglTextureCreate(HGLRenderer *r, int w, int h, int format)
{
    void *ctx = r->ctx;
    HGLTexture *t = hgAlloc(ctx, sizeof(HGLTexture), 0, 0, 0);
    GLenum fmt = format != 3 ? GL_BGRA : GL_ALPHA;
    const void *pixels = 0;
    int size;

    if (t == 0)
        return 0;
    if (r->texTarget == GL_TEXTURE_2D) {
        t->width = hglPow2(w);
        t->height = hglPow2(h);
    } else {
        t->width = w;
        t->height = h;
    }
    t->format = format;
    t->id = r->nextTexture++;
    glGenTextures(1, &t->name);
    hglTextureBind(r, t);
    glTexImage2D(r->texTarget, 0, fmt, t->width, t->height, GL_NONE, fmt, GL_UNSIGNED_BYTE, pixels);
    size = t->width * t->height * (t->format != 3 ? 4 : 1);
    r->texMemory += size;
    return t;
}

void hglTextureDestroy(HGLRenderer *r, HGLTexture *t)
{
    int size;

    if (r->boundTexture == t->id)
        r->boundTexture = 0;
    glDeleteTextures(1, &t->name);
    size = t->width * t->height;
    if (t->format != 3)
        size <<= 2;
    r->texMemory -= size;
    hgFree(r->ctx, t);
}

void hglTextureUpload(HGLRenderer *r, HGLTexture *t, int x, int y, int w, int h, const void *data)
{
    hglTextureBind(r, t);
    glTexSubImage2D(r->texTarget, 0, x, y, w, h, t->format != 3 ? GL_BGRA : GL_ALPHA, GL_UNSIGNED_BYTE, data);
}

void hglBeginCopy(HGLRenderer *r, HGLTexture *t, int x, int y, int w, int h, float scale)
{
    float s = scale * 2.0f;

    glScissor(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glTranslatef(-1.0f, -1.0f, 0.0f);
    glScalef(s / r->width, s / r->height, 1.0f);
    glMatrixMode(GL_MODELVIEW);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    r->yUp = 1;
    r->copyX = x;
    r->copyY = y;
    r->copyW = w;
    r->copyH = h;
}

void hglEndCopy(HGLRenderer *r, HGLTexture *t)
{
    hglTextureBind(r, t);
    glCopyTexSubImage2D(r->texTarget, 0, r->copyX, r->copyY, 0, 0, r->copyW, r->copyH);
    glScissor(0, 0, r->width, r->height);
    hglSetProjection(r);
    r->yUp = 0;
}

void hglSetTransform(HGLRenderer *r, float tx, float ty, float sx, float sy, float angle, float cx, float cy)
{
    int rotate;

    glLoadIdentity();
    glTranslatef(tx, ty, 0.0f);
    rotate = angle != 0.0f;
    if (rotate) {
        float dx = sx * cx;
        float dy = sy * cy;

        glTranslatef(dx, dy, 0.0f);
        glRotatef(angle, 0.0f, 0.0f, 1.0f);
        glTranslatef(-dx, -dy, 0.0f);
    }
    glScalef(sx, sy, 1.0f);
}

static __inline__ void hglTextureSetup(HGLRenderer *r, int smooth)
{
    if (smooth) {
        glTexParameterx(r->texTarget, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameterx(r->texTarget, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    }
    glTexParameterx(r->texTarget, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameterx(r->texTarget, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

void hglDrawMesh(HGLRenderer *r, HGLMesh *m, int colored, int smooth)
{
    register int i __asm__("r11");
    int k;

    if (m->nparts == 0)
        return;
    if (m->colors != 0) {
        glShadeModel(GL_SMOOTH);
        hglBufferBind(r, m->colors);
        glEnableClientState(GL_COLOR_ARRAY);
    } else {
        glShadeModel(GL_FLAT);
        glDisableClientState(GL_COLOR_ARRAY);
    }
    hglBufferBind(r, &m->vertices);
    hglBufferBind(r, &m->texcoords);
    for (i = 0; i < m->nparts; i++) {
        HGLMeshPart *p;

        hglTextureBind(r, m->parts[i].texture);
        hglTextureSetup(r, smooth);
        k = i * sizeof(HGLMeshPart);
        hglBufferBind(r, &((HGLMeshPart *)(k + (int)m->parts))->indices);
        hglCombinerSetup(r, colored == 0, ((HGLMeshPart *)(k + (int)m->parts))->texture->format == 3);
        p = &m->parts[i];
        glDrawElements(GL_TRIANGLES, p->indices.count, GL_UNSIGNED_SHORT, p->indices.data);
    }
}

void hglDrawMeshBlended(HGLRenderer *r, HGLMesh *m, int colored, int smooth)
{
    if (((r->flags & 1) | colored) || r->stencil) {
        hglDrawMesh(r, m, colored, smooth);
        return;
    }
    glColorMask(1, 1, 1, 0);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    hglDrawMesh(r, m, colored, smooth);
    glColorMask(0, 0, 0, 1);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    hglDrawMesh(r, m, colored, smooth);
    glColorMask(1, 1, 1, 1);
}

void hglSetStencilTest(HGLRenderer *r, int enable)
{
    if (enable)
        glEnable(GL_STENCIL_TEST);
    else
        glDisable(GL_STENCIL_TEST);
}

void hglResetStencil(HGLRenderer *r)
{
    r->stencil = 0;
    glColorMask(1, 1, 1, 1);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_ALPHA_TEST);
    glEnable(GL_BLEND);
    glStencilFunc(GL_EQUAL, 1, 1);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
}

void hglBeginStencil(HGLRenderer *r)
{
    r->stencil = 1;
    glEnable(GL_STENCIL_TEST);
    glEnable(GL_ALPHA_TEST);
    glDisable(GL_BLEND);
    glColorMask(0, 0, 0, 0);
    glStencilFunc(GL_ALWAYS, 1, 1);
    glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);
    glAlphaFunc(GL_GREATER, 0.0f);
}

void hglClear(HGLRenderer *r, unsigned int argb)
{
    if (r->stencil) {
        glClear(GL_STENCIL_BUFFER_BIT);
        return;
    }
    glClearColor(hgByteToFloat((argb >> 16) & 0xff), hgByteToFloat((argb >> 8) & 0xff), hgByteToFloat(argb & 0xff),
                 hgByteToFloat(argb >> 24));
    glClear(GL_COLOR_BUFFER_BIT);
}

HGLMesh *hglMeshCreate(HGLRenderer *r, HGLQuad *q, int n)
{
    void *ctx = r->ctx;
    HGLMeshPart *parts;
    char *buf;
    float *verts, *tcs;
    HGLTexture **textures;
    int *counts;
    HGLMesh *mesh = 0;
    int i, j;
    int k = 0;
    int nparts = 0;
    int ok = 1;
    HGLBuffer vb = {0, 0, 0}, tb = {0, 0, 0};

    buf = hgTempAlloc(ctx, n * 72);
    if (buf == 0)
        return 0;
    verts = (float *)buf;
    tcs = (float *)(buf + n * 32);
    textures = (HGLTexture **)(buf + n * 64);
    counts = (int *)(textures + n);
    for (i = 0; i < n; i++) {
        HGLQuad *p = &q[i];
        HGLTexture *t = p->texture;
        int isNew = 1;
        float *v = verts + k * 2;
        int two = 2;

        v[0] = v[4] = p->x;
        v[1] = v[two + 1] = p->y;
        v[2] = v[6] = p->x + p->w;
        v[5] = v[7] = p->y + p->h;
        if (r->texTarget == GL_TEXTURE_2D) {
            float *c = (float *)(k * 8 + (int)tcs);

            c[0] = c[4] = (float)p->sx / t->width;
            c[1] = c[two + 1] = (float)p->sy / t->height;
            c[2] = c[6] = (float)(p->sx + p->sw) / t->width;
            c[5] = c[7] = (float)(p->sy + p->sh) / t->height;
        } else {
            float *c = (float *)(k * 8 + (int)tcs);
            int two = 2;

            c[0] = c[4] = p->sx;
            c[1] = c[two + 1] = p->sy;
            c[2] = c[6] = p->sx + p->sw;
            c[5] = c[7] = p->sy + p->sh;
        }
        k += 4;
        for (j = 0; j < nparts; j++) {
            if (textures[j] == t) {
                counts[j]++;
                isNew = 0;
                break;
            }
        }
        if (isNew) {
            textures[nparts] = t;
            counts[nparts] = 1;
            nparts++;
        }
    }
    parts = hgAlloc(ctx, nparts * 16, 0, 0, 0);
    if (parts == 0) {
        hgTempFree(ctx, buf);
        return 0;
    }
    memset(parts, 0, nparts * 16);
    for (i = 0; i < nparts; i++) {
        int m = 0;
        int count = counts[i] * 6;
        unsigned short *idx = hgTempAlloc(ctx, count * 2);

        if (idx == 0)
            return 0;
        for (j = 0; j < n; j++) {
            if (q[j].texture == textures[i]) {
                unsigned short b = j * 4;

                idx[m++] = b;
                idx[m++] = b + 1;
                idx[m++] = b + 2;
                idx[m++] = b + 1;
                idx[m++] = b + 2;
                idx[m++] = b + 3;
            }
        }
        parts[i].texture = textures[i];
        ok = hglBufferCreate(r, &parts[i].indices, idx, count, 2, 2);
        hgTempFree(ctx, idx);
        if (!ok)
            break;
    }
    if (ok) {
        ok = hglBufferCreate(r, &vb, verts, n * 8, 4, 0);
        if (ok)
            ok = hglBufferCreate(r, &tb, tcs, n * 8, 4, 1);
    }
    hgTempFree(ctx, buf);
    if (ok) {
        mesh = hgAlloc(ctx, sizeof(HGLMesh), 0, 0, 0);
        if (mesh == 0)
            ok = 0;
    }
    if (!ok) {
        for (i = 0; i < nparts; i++)
            hglBufferDestroy(r, &parts[i].indices);
        hglBufferDestroy(r, &vb);
        hglBufferDestroy(r, &tb);
        hgFree(ctx, parts);
        return 0;
    }
    mesh->nparts = nparts;
    mesh->parts = parts;
    mesh->colors = 0;
    mesh->vertices = vb;
    mesh->texcoords = tb;
    return mesh;
}

int hglMeshSetColors(HGLRenderer *r, HGLMesh *m, const void *colors)
{
    if (colors == 0) {
        if (m->colors != 0) {
            hglBufferDestroy(r, m->colors);
            m->colors = (HGLBuffer *)colors;
        }
    } else if (m->colors == 0) {
        HGLBuffer *b = hgAlloc(r->ctx, sizeof(HGLBuffer), 0, 0, 0);
        int n = m->vertices.count >> 1;

        if (b != 0 && hglBufferCreate(r, b, colors, n, 4, 4))
            m->colors = b;
        if (m->colors == 0) {
            if (b != 0)
                hgFree(r->ctx, b);
            return 0;
        }
    } else
        memcpy(m->colors->data, colors, m->colors->count * 4);
    return 1;
}

void hglMeshDestroy(HGLRenderer *r, HGLMesh *m)
{
    int i;

    for (i = 0; i < m->nparts; i++)
        hglBufferDestroy(r, &m->parts[i].indices);
    if (m->colors != 0) {
        hglBufferDestroy(r, m->colors);
        hgFree(r->ctx, m->colors);
    }
    hglBufferDestroy(r, &m->vertices);
    hglBufferDestroy(r, &m->texcoords);
    hgFree(r->ctx, m->parts);
    hgFree(r->ctx, m);
}

void hglReadPixels(HGLRenderer *r, unsigned int *buf, int w, int h)
{
    int y;

    glFinish();
    for (y = 0; y < h; y++)
        glReadPixels(0, h - y - 1, w, 1, GL_BGRA, GL_UNSIGNED_BYTE, buf + y * w);
}

int hglGetTextureMemory(HGLRenderer *r)
{
    return r->texMemory;
}

int hglHasError(HGLRenderer *r)
{
    return glGetError() != 0;
}

static void *hglFunctions[] = {
    hglRendererCreate,
    hglRendererDestroy,
    hglSetViewport,
    hglSetScissor,
    hglSetColor,
    hglSetTransform,
    hglClear,
    hglReadPixels,
    hglSetStencilTest,
    hglTextureCreate,
    hglTextureDestroy,
    hglTextureUpload,
    hglMeshCreate,
    hglMeshSetColors,
    hglMeshDestroy,
    hglDrawMeshBlended,
    hglGetMaxTextureSize,
    hglBeginCopy,
    hglEndCopy,
    hglBeginStencil,
    hglResetStencil,
    hglGetTextureMemory,
    hglHasError,
};

void *hglGetFunctions(void)
{
    return hglFunctions;
}

typedef int img_lib_t;
extern char IO_FD[], IO_MEM[];
extern void *io_open(void *handler, int mode, ...);
extern int img_lib_attach(img_lib_t *ilib);
extern void img_lib_detach(img_lib_t ilib);

typedef struct HGIImageLib {
    img_lib_t lib;
    void *ctx;
    pthread_mutex_t mutex;
} HGIImageLib;

extern int hgMutexCreate(pthread_mutex_t *m);
extern void hgMutexDestroy(pthread_mutex_t *m);
extern int hgMutexLock(pthread_mutex_t *m);
extern int hgMutexUnlock(pthread_mutex_t *m);
extern void *hgSysMalloc(int size);
extern void hgSysFree(void *p);

HGIImageLib *hgiCreate(void *ctx);
void hgiDestroy(HGIImageLib *l);
typedef struct HGImage HGImage;

typedef struct HGIStream {
    HGImage *owner;
    int state;
    char *buf;
    int len;
    int cap;
    HGIImageLib *lib;
} HGIStream;

void hgiLoadFile(HGIImageLib *l, HGError *err, HGImage *out, const char *path);
HGIStream *hgiStreamCreate(HGIImageLib *l, HGImage *owner);
void hgiStreamDestroy(HGIStream *s);
int hgiStreamWrite(HGIStream *s, const void *data, int n);

static void *hgiFunctions[] = {
    hgiCreate,
    hgiDestroy,
    hgiLoadFile,
    hgiStreamCreate,
    hgiStreamDestroy,
    hgiStreamWrite,
};

void *hgiGetFunctions(void)
{
    return hgiFunctions;
}

void *hglGetNull(void)
{
    return 0;
}

HGIImageLib *hgiCreate(void *ctx)
{
    HGIImageLib *l = hgAlloc(ctx, sizeof(HGIImageLib), 0, 0, 0);

    if (l == 0) {
        hgOutOfMemory(ctx);
        return 0;
    }
    l->ctx = ctx;
    l->lib = 0;
    if (img_lib_attach(&l->lib) != 0) {
        hgError(ctx, 6, "Couldn't open image lib.");
        hgFree(ctx, l);
        return 0;
    }
    if (hgMutexCreate(&l->mutex))
        return l;
    hgError(ctx, 6, "Could't create mutex.");
    img_lib_detach(l->lib);
    hgFree(ctx, l);
    return 0;
}

void hgiDestroy(HGIImageLib *l)
{
    hgMutexDestroy(&l->mutex);
    img_lib_detach(l->lib);
    hgFree(l->ctx, l);
}

struct HGImage {
    int unk00[6];
    int width;
    int height;
    int unk20[21];
    void *pixels;
    void *data;
    int format;
};

typedef struct img_t {
    unsigned char *data;
    unsigned stride;
    unsigned w;
    unsigned h;
    unsigned format;
    unsigned npalette;
    void *palette;
    unsigned flags;
    unsigned transparency;
} img_t;

extern int img_load(img_lib_t ilib, void *io, void *decoder, img_t *img);
extern void io_close(void *io);

int hgiLoad(HGIImageLib *l, HGError *err, HGImage *out, void *io);

void hgiLoadFile(HGIImageLib *l, HGError *err, HGImage *out, const char *path)
{
    int fd;
    void *io;

    hgErrorInit(err);
    fd = open(path, O_RDONLY);
    if (fd == -1) {
        hgErrorSet(err, 0x100, "Could not open file.");
        return;
    }
    io = io_open(IO_FD, 1, fd);
    if (io == 0) {
        hgErrorSet(err, 0x100, "Could not create memory stream.");
        close(fd);
        return;
    }
    hgiLoad(l, err, out, io);
    close(fd);
}

HGIStream *hgiStreamCreate(HGIImageLib *l, HGImage *owner)
{
    void *ctx = l->ctx;
    HGIStream *s = hgAllocChecked(ctx, sizeof(HGIStream), 0, 0, 0);

    if (s == 0)
        return 0;
    s->buf = hgAllocChecked(ctx, 0x20000, 0, 0, 0);
    if (s->buf == 0) {
        hgFree(ctx, s);
        return 0;
    }
    s->owner = owner;
    s->len = 0;
    s->cap = 0x20000;
    s->state = 2;
    s->lib = l;
    return s;
}

void hgiStreamDestroy(HGIStream *s)
{
    if (s == 0)
        return;
    if (s->buf != 0)
        hgFree(s->lib->ctx, s->buf);
    hgFree(s->lib->ctx, s);
}

static void hgiStreamAppend(HGIStream *s, const void *data, int n);

int hgiStreamWrite(HGIStream *s, const void *data, int n)
{
    void *ctx = *(void **)s->owner;
    HGError err;
    void *io;
    int r;

    if (n == 0)
        return 2;
    if (n > 0) {
        hgiStreamAppend(s, data, n);
        return s->state;
    }
    io = io_open(IO_MEM, 1, s->cap, s->buf);
    if (io == 0) {
        hgError(ctx, 0x100, "Could not open memory stream.");
        return 1;
    }
    hgErrorInit(&err);
    r = hgiLoad(s->lib, &err, s->owner, io);
    hgErrorReport(&err, ctx);
    return r ? 3 : 1;
}

static void hgiStreamAppend(HGIStream *s, const void *data, int n)
{
    void *ctx = s->lib->ctx;
    int room = s->cap - s->len;

    if (n <= 0) {
        s->state = 2;
        return;
    }
    if (n > room) {
        char *p = hgRealloc(ctx, s->buf, s->cap + 0x8000);

        if (p == 0) {
            s->state = 0;
            hgOutOfMemory(ctx);
            return;
        }
        s->buf = p;
        s->cap += 0x8000;
    }
    s->state = 2;
    memcpy(s->buf + s->len, data, n);
    s->len += n;
}

static int hgiSetFormat(img_t *img, int format);

static __inline__ int hgiBytesPerPixel(unsigned format)
{
    switch (format) {
    case 1:
    case 2:
        return 4;
    case 3:
        return 1;
    }
    return 0;
}

int hgiLoad(HGIImageLib *l, HGError *err, HGImage *out, void *io)
{
    img_t img = {0};
    unsigned char *data, *dst;
    unsigned stride, row, y;
    int rc;

    if (!hgiSetFormat(&img, out->format)) {
        io_close(io);
        hgErrorSet(err, 6, "Unknown bitmap format.");
        return 0;
    }
    hgMutexLock(&l->mutex);
    rc = img_load(l->lib, io, 0, &img);
    hgMutexUnlock(&l->mutex);
    io_close(io);
    if (rc != 0) {
        hgErrorSet(err, 6, "Could not decode image.");
        return 0;
    }
    if (out->format == 3) {
        if (!(img.flags & 2)) {
            if (img.flags & 16)
                hgSysFree(img.data);
            hgErrorSet(err, 6, "Image lib did not set format.");
            return 0;
        }
        if (img.format != 8) {
            if (img.flags & 16)
                hgSysFree(img.data);
            hgErrorSet(err, 6, "Unsupported file format for alpha Bitmap.");
            return 0;
        }
    }
    data = img.data;
    stride = img.stride;
    row = img.w * hgiBytesPerPixel(out->format);
    if (!(img.flags & 16)) {
        hgErrorSet(err, 6, "Could not access decoded image.");
        return 0;
    }
    if (stride != row) {
        out->pixels = hgSysMalloc(img.h * row);
        if (out->pixels == 0) {
            hgErrorSet(err, 3, "");
            return 0;
        }
        dst = out->pixels;
        for (y = 0; y < img.h; y++)
            memcpy(dst + y * row, data + y * stride, row);
        hgSysFree(img.data);
    } else
        out->pixels = img.data;
    out->data = out->pixels;
    out->width = img.w;
    out->height = img.h;
    return 1;
}

static const int hgiEndian = 0x12345678;

static int hgiSetFormat(img_t *img, int format)
{
    switch (format) {
    case 1:
        img->flags |= 2;
        img->format = *(const char *)&hgiEndian != 0x12 ? 0x1520 : 0x1620;
        return 1;
    case 2:
        img->flags |= 2;
        img->format = *(const char *)&hgiEndian != 0x12 ? 0x1120 : 0x1220;
        return 1;
    case 3:
        return 1;
    }
    return 0;
}
