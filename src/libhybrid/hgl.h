#ifndef HGL_H
#define HGL_H

typedef unsigned int GLenum;
typedef unsigned char GLboolean;
typedef unsigned int GLbitfield;
typedef int GLint;
typedef int GLsizei;
typedef unsigned int GLuint;
typedef float GLfloat;
typedef float GLclampf;
typedef int GLfixed;
typedef int GLintptr;
typedef int GLsizeiptr;
typedef unsigned char GLubyte;
typedef void GLvoid;

#define GL_EXTENSIONS 0x1f03
#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_UNSIGNED_BYTE 0x1401
#define GL_FLOAT 0x1406
#define GL_TEXTURE_2D 0x0de1
#define GL_TEXTURE_RECTANGLE_NV 0x84f5
#define GL_ALPHA 0x1906
#define GL_RGB 0x1907
#define GL_NONE 0
#define GL_ALWAYS 0x0207
#define GL_GREATER 0x0204
#define GL_REPLACE 0x1e01
#define GL_STENCIL_BUFFER_BIT 0x0400
#define GL_SMOOTH 0x1d01
#define GL_COLOR_ARRAY 0x8076
#define GL_LINEAR 0x2601
#define GL_TEXTURE_WRAP_S 0x2802
#define GL_TEXTURE_WRAP_T 0x2803
#define GL_CLAMP_TO_EDGE 0x812f
#define GL_TRIANGLES 4
#define GL_UNSIGNED_SHORT 0x1403
#define GL_SRC_ALPHA 0x0302
#define GL_EQUAL 0x0202
#define GL_KEEP 0x1e00
#define GL_COLOR_BUFFER_BIT 0x4000
#define GL_BGRA 0x80e1
#define GL_NEAREST 0x2600
#define GL_TEXTURE_MAG_FILTER 0x2800
#define GL_TEXTURE_MIN_FILTER 0x2801
#define GL_MAX_TEXTURE_SIZE 0x0d33
#define GL_MODELVIEW 0x1700
#define GL_PROJECTION 0x1701
#define GL_ZERO 0
#define GL_ONE 1
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GL_DITHER 0x0bd0
#define GL_ALPHA_TEST 0x0bc0
#define GL_LIGHTING 0x0b50
#define GL_FOG 0x0b60
#define GL_DEPTH_TEST 0x0b71
#define GL_STENCIL_TEST 0x0b90
#define GL_SCISSOR_TEST 0x0c11
#define GL_CULL_FACE 0x0b44
#define GL_BLEND 0x0be2
#define GL_FLAT 0x1d00
#define GL_PERSPECTIVE_CORRECTION_HINT 0x0c50
#define GL_FASTEST 0x1101
#define GL_TEXTURE_ENV 0x2300
#define GL_TEXTURE_ENV_MODE 0x2200
#define GL_MODULATE 0x2100
#define GL_UNPACK_ALIGNMENT 0x0cf5
#define GL_VERTEX_ARRAY 0x8074
#define GL_TEXTURE_COORD_ARRAY 0x8078
#define GL_TEXTURE0 0x84c0
#define GL_REGISTER_COMBINERS_NV 0x8522
#define GL_VARIABLE_A_NV 0x8523
#define GL_VARIABLE_B_NV 0x8524
#define GL_VARIABLE_C_NV 0x8525
#define GL_VARIABLE_D_NV 0x8526
#define GL_VARIABLE_E_NV 0x8527
#define GL_VARIABLE_F_NV 0x8528
#define GL_VARIABLE_G_NV 0x8529
#define GL_CONSTANT_COLOR0_NV 0x852a
#define GL_PRIMARY_COLOR_NV 0x852c
#define GL_SPARE0_NV 0x852e
#define GL_SPARE1_NV 0x852f
#define GL_DISCARD_NV 0x8530
#define GL_E_TIMES_F_NV 0x8531
#define GL_UNSIGNED_IDENTITY_NV 0x8536
#define GL_NUM_GENERAL_COMBINERS_NV 0x854e
#define GL_COMBINER0_NV 0x8550

extern const GLubyte *glGetString(GLenum name);
extern void glEnable(GLenum cap);
extern void glDisable(GLenum cap);
extern void glShadeModel(GLenum mode);
extern void glHint(GLenum target, GLenum mode);
extern void glColorMask(GLboolean r, GLboolean g, GLboolean b, GLboolean a);
extern void glBlendFunc(GLenum s, GLenum d);
extern void glTexEnvx(GLenum target, GLenum pname, GLfixed param);
extern void glPixelStorei(GLenum pname, GLint param);
extern void glEnableClientState(GLenum array);
extern void glDisableClientState(GLenum array);
extern void glGetIntegerv(GLenum pname, GLint *params);
extern void glMatrixMode(GLenum mode);
extern void glLoadIdentity(void);
extern void glTranslatef(GLfloat x, GLfloat y, GLfloat z);
extern void glScalef(GLfloat x, GLfloat y, GLfloat z);
extern void glViewport(GLint x, GLint y, GLsizei w, GLsizei h);
extern void glScissor(GLint x, GLint y, GLsizei w, GLsizei h);
extern void glColor4f(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
extern void glClearStencil(GLint s);
extern void glFinish(void);
extern GLenum glGetError(void);
extern void glReadPixels(GLint x, GLint y, GLsizei w, GLsizei h, GLenum format, GLenum type, GLvoid *pixels);
extern void glAlphaFunc(GLenum func, GLclampf ref);
extern void glStencilFunc(GLenum func, GLint ref, GLuint mask);
extern void glStencilOp(GLenum fail, GLenum zfail, GLenum zpass);
extern void glDrawElements(GLenum mode, GLsizei count, GLenum type, const GLvoid *indices);
extern void glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
extern void glClear(GLbitfield mask);
extern void glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z);
extern void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei w,
                                GLsizei h);
extern void glGenTextures(GLsizei n, GLuint *textures);
extern void glDeleteTextures(GLsizei n, const GLuint *textures);
extern void glBindTexture(GLenum target, GLuint texture);
extern void glTexParameterx(GLenum target, GLenum pname, GLfixed param);
extern void glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei w, GLsizei h, GLint border,
                         GLenum format, GLenum type, const GLvoid *pixels);
extern void glTexSubImage2D(GLenum target, GLint level, GLint x, GLint y, GLsizei w, GLsizei h, GLenum format,
                            GLenum type, const GLvoid *pixels);
extern void glVertexPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *p);
extern void glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *p);
extern void glColorPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *p);

extern void (*eglGetProcAddress(const char *name))(void);

typedef struct HGLRenderer {
    void *ctx;
    int texMemory;
    int boundTexture;
    int width;
    int height;
    int vbo;
    void (*genBuffers)(GLsizei n, GLuint *buffers);
    void (*bindBuffer)(GLenum target, GLuint buffer);
    void (*bufferData)(GLenum target, GLsizeiptr size, const GLvoid *data, GLenum usage);
    void (*deleteBuffers)(GLsizei n, const GLuint *buffers);
    void (*combinerParameteri)(GLenum pname, GLint param);
    void (*combinerParameterfv)(GLenum pname, const GLfloat *params);
    void (*combinerInput)(GLenum stage, GLenum portion, GLenum variable, GLenum input, GLenum mapping,
                          GLenum usage);
    void (*combinerOutput)(GLenum stage, GLenum portion, GLenum ab, GLenum cd, GLenum sum, GLenum scale,
                           GLenum bias, GLboolean abDot, GLboolean cdDot, GLboolean muxSum);
    void (*finalCombinerInput)(GLenum variable, GLenum input, GLenum mapping, GLenum usage);
    int nextTexture;
    int yUp;
    int stencil;
    int copyX;
    int copyY;
    int copyW;
    int copyH;
    unsigned int flags;
    GLenum texTarget;
} HGLRenderer;

typedef struct HGLBuffer {
    void *data;
    int count;
    unsigned int type;
} HGLBuffer;

typedef struct HGLTexture {
    int id;
    GLuint name;
    int format;
    int width;
    int height;
} HGLTexture;

typedef struct HGLMeshPart {
    HGLBuffer indices;
    HGLTexture *texture;
} HGLMeshPart;

typedef struct HGLMesh {
    HGLBuffer vertices;
    HGLBuffer texcoords;
    HGLMeshPart *parts;
    HGLBuffer *colors;
    int nparts;
} HGLMesh;

typedef struct HGLQuad {
    HGLTexture *texture;
    int sx;
    int sy;
    int sw;
    int sh;
    float x;
    float y;
    float w;
    float h;
} HGLQuad;

#endif
