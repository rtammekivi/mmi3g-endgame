#include <string.h>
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
    r->unk44 = 0;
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
    glTexImage2D(r->texTarget, 0, fmt, t->width, t->height, GL_NONE, fmt, GL_UNSIGNED_BYTE, 0);
    size = t->width * t->height;
    if (t->format != 3)
        size <<= 2;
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
