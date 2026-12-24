/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __udivsi3_i4=0x0804a33c _ZdlPv=0x0807e414 _ZTV14CGGRVBOBackend=0x09a09fac _ZN14CGGRVBOBackendD1Ev=0x092ee9b0 _ZN14CGGRVBOBackendD0Ev=0x092ee9f4 _ZN11CGGRBackendD2Ev=0x092efd28 _ZN9CGGRBlockC1Ej=0x093c2cf4 glEnableClientState=0x080499d4 glDisableClientState=0x0804c658 glVertexPointer=0x0804b5b8 glTexCoordPointer=0x08048c44 memcpy=0x08049910 glDrawElements=0x08048c0c */
#include "CGGRVBOBackend.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct FILE;
extern FILE _Stderr __asm__("d_09a61720");
int hbFprintf(FILE *file, const char *format, ...) __asm__("FUN_0804a7f0");

extern const char fileCGGRVBOBackend[] __asm__("s_09a0a094");
extern const char unsupportedMode[] __asm__("s_09a0a0a8");

enum { GL_LINE_STRIP = 3, GL_UNSIGNED_SHORT = 0x1403, GL_TEXTURE_COORD_ARRAY = 0x8078 };

extern "C" {
void *memcpy(void *to, const void *from, unsigned size);
void glEnableClientState(int array);
void glDisableClientState(int array);
void glVertexPointer(int components, int type, int stride, const void *data);
void glDrawElements(int mode, int count, int type, const void *indices);
void glTexCoordPointer(int components, int type, int stride, const void *data);
}

void CGGRVBOBackend::enableClientState(int array)
{
    glEnableClientState(array);
    if (array == GL_TEXTURE_COORD_ARRAY)
        m_isTextured = 1;
}

void CGGRVBOBackend::disableClientState(int array)
{
    glDisableClientState(array);
    if (array == GL_TEXTURE_COORD_ARRAY)
        m_isTextured = 0;
}

CGGRVBOBackend::~CGGRVBOBackend()
{
    m_vertexData = 0;
    m_textureData = 0;
}

void CGGRVBOBackend::nextRanges(int &firstVertex, int &vertexCount, int &firstIndex, int &indexCount, int size)
{
    firstVertex = (unsigned)m_vertexStart / size;
    firstIndex = (unsigned)m_textureStart / size;
    vertexCount = (unsigned)(m_vertexSize - m_vertexStart) / size;
    indexCount = (unsigned)(m_textureSize - m_textureStart) / size;
    m_vertexStart = m_vertexSize;
    m_textureStart = m_textureSize;
}

int CGGRVBOBackend::upload()
{
    int buffer = m_manager->allocate(m_vertexSize + m_textureSize);
    bind(buffer);
    if (m_vertexSize)
        m_manager->upload(0, m_vertexSize, m_vertices.data());
    if (m_textureSize)
        m_manager->upload(m_vertexSize, m_textureSize, m_textures.data());
    m_manager->unbind();
    m_vertexStart = 0;
    m_vertexSize = 0;
    m_textureStart = 0;
    m_textureSize = 0;
    return buffer;
}

void CGGRVBOBackend::setTexturePointer(int components, int type, int stride, const void *data)
{
    if (m_isImmediate) {
        glTexCoordPointer(components, type, stride, data);
        return;
    }
    if (components != 2)
        hbAssertFailed(174, fileCGGRVBOBackend);
    m_textureComponents = components;
    m_textureType = type;
    m_textureStride = stride;
    m_textureData = data;
    m_textureTypeSize = sizeOf(type);
}

void CGGRVBOBackend::setVertexPointer(int components, int type, int stride, const void *data)
{
    if (m_isImmediate) {
        glVertexPointer(components, type, stride, data);
        return;
    }
    if (components != 2)
        hbAssertFailed(218, fileCGGRVBOBackend);
    m_vertexType = type;
    m_vertexStride = stride;
    m_vertexData = data;
    m_vertexTypeSize = sizeOf(type);
}

void CGGRVBOBackend::reserve(CGGRBlock &block, unsigned used, unsigned size)
{
    if (block.capacity() < size) {
        CGGRBlock larger(size * 3 / 2);
        memcpy(larger.data(), block.data(), used);
        block.swap(larger);
    }
}

void CGGRVBOBackend::drawElements(int mode, int count, int type, const unsigned short *indices)
{
    if (!indices)
        return;
    if (m_isImmediate) {
        glDrawElements(mode, count, type, indices);
    } else if (mode == GL_LINE_STRIP) {
        if (type != GL_UNSIGNED_SHORT)
            hbAssertFailed(269, fileCGGRVBOBackend);
        int components = m_isTextured ? (char)m_textureComponents : 0;
        int size = m_textureSize + (count * 2 - 2) * (m_vertexTypeSize * 2 + components * m_textureTypeSize);
        reserve(m_textures, m_textureSize, size);
        char *out = m_textures.data() + m_textureSize;
        m_textureSize = size;
        if (!m_vertexData) {
            hbAssertFailed(286, fileCGGRVBOBackend);
            return;
        }
        for (int i = 1; i < count; i++) {
            const char *vertex = (const char *)m_vertexData + indices[i - 1] * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(299, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(302, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + indices[i - 1] * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + indices[i - 1] * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
            vertex = (const char *)m_vertexData + indices[i] * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(324, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(327, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + indices[i] * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + indices[i] * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
        }
    } else {
        hbFprintf(&_Stderr, unsupportedMode, mode);
    }
}
