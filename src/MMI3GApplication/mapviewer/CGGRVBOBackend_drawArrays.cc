/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 glDrawArrays=0x08049e50 */
#include "CGGRVBOBackend.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct FILE;
extern FILE _Stderr __asm__("d_09a61720");
int hbFprintf(FILE *file, const char *format, ...) __asm__("FUN_0804a7f0");

extern const char fileCGGRVBOBackend[] __asm__("s_09a0a094");
extern const char unsupportedArrayMode[] __asm__("s_09a0a0e0");

extern "C" {
void *memcpy(void *to, const void *from, unsigned size);
void glDrawArrays(int mode, int first, int count);
}

enum { GL_LINES = 1, GL_LINE_STRIP = 3, GL_TRIANGLES = 4, GL_TRIANGLE_STRIP = 5, GL_TRIANGLE_FAN = 6 };

void CGGRVBOBackend::drawArrays(int mode, int first, int count)
{
    if (m_isImmediate) {
        glDrawArrays(mode, first, count);
        return;
    }
    int i;
    const char *vertex;
    const char *texture;
    switch (mode) {
    case GL_LINES: {
        int components = m_isTextured ? (char)m_textureComponents : 0;
        int size = m_textureSize + count * (m_vertexTypeSize * 2 + components * m_textureTypeSize);
        reserve(m_textures, m_textureSize, size);
        char *out = m_textures.data() + m_textureSize;
        m_textureSize = size;
        if (!m_vertexData) {
            hbAssertFailed(382, fileCGGRVBOBackend);
            return;
        }
        for (i = 0; i < count; i++) {
            vertex = (const char *)m_vertexData + i * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(395, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(398, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + i * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + i * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
        }
        break;
    }
    case GL_LINE_STRIP: {
        int components = m_isTextured ? (char)m_textureComponents : 0;
        int size = m_textureSize + (count * 2 - 2) * (m_vertexTypeSize * 2 + components * m_textureTypeSize);
        reserve(m_textures, m_textureSize, size);
        char *out = m_textures.data() + m_textureSize;
        m_textureSize = size;
        if (!m_vertexData) {
            hbAssertFailed(430, fileCGGRVBOBackend);
            return;
        }
        for (i = 1; i < count; i++) {
            vertex = (const char *)m_vertexData + (i - 1) * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(443, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(446, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + (i - 1) * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + (i - 1) * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
            vertex = (const char *)m_vertexData + i * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(467, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(470, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + i * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + i * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
        }
        break;
    }
    case GL_TRIANGLES: {
        int components = m_isTextured ? (char)m_textureComponents : 0;
        int triangles = count / 3;
        int size = m_vertexSize + triangles * (m_vertexTypeSize * 2 + components * m_textureTypeSize) * 5;
        reserve(m_vertices, m_vertexSize, size);
        char *out = m_vertices.data() + m_vertexSize;
        m_vertexSize = size;
        if (!m_vertexData) {
            hbAssertFailed(503, fileCGGRVBOBackend);
            return;
        }
        for (i = 0; i < triangles; i++) {
            vertex = (const char *)m_vertexData + i * m_vertexStride * 3;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(517, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(520, fileCGGRVBOBackend);
                texture = (const char *)m_textureData + i * m_textureStride * 3;
                memcpy(out, texture, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + m_textureTypeSize + i * m_textureStride * 3, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
            vertex = (const char *)m_vertexData + i * m_vertexStride * 3;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(542, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(545, fileCGGRVBOBackend);
                texture = (const char *)m_textureData + i * m_textureStride * 3;
                memcpy(out, texture, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + m_textureTypeSize + i * m_textureStride * 3, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
            vertex = (const char *)m_vertexData + (i * 3 + 1) * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(567, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(570, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + (i * 3 + 1) * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + m_textureTypeSize + (i * 3 + 1) * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
            vertex = (const char *)m_vertexData + (i * 3 + 2) * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(592, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(595, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + (i * 3 + 2) * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + m_textureTypeSize + (i * 3 + 2) * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
            vertex = (const char *)m_vertexData + (i * 3 + 2) * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(617, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(620, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + (i * 3 + 2) * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + m_textureTypeSize + (i * 3 + 2) * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
        }
        break;
    }
    case GL_TRIANGLE_STRIP: {
        int components = m_isTextured ? (char)m_textureComponents : 0;
        int size = m_vertexSize + (count + 2) * (m_vertexTypeSize * 2 + components * m_textureTypeSize);
        reserve(m_vertices, m_vertexSize, size);
        char *out = m_vertices.data() + m_vertexSize;
        m_vertexSize = size;
        if (!m_vertexData) {
            hbAssertFailed(653, fileCGGRVBOBackend);
            return;
        }
        memcpy(out, m_vertexData, m_vertexTypeSize * 2);
        out += m_vertexTypeSize * 2;
        if (m_isTextured) {
            if (!m_textureData) {
                hbAssertFailed(664, fileCGGRVBOBackend);
                return;
            }
            if (!m_textureComponents)
                hbAssertFailed(667, fileCGGRVBOBackend);
            memcpy(out, m_textureData, m_textureTypeSize);
            out += m_textureTypeSize;
            if (m_textureComponents == 2) {
                memcpy(out, (const char *)m_textureData + m_textureTypeSize, m_textureTypeSize);
                out += m_textureTypeSize;
            }
        }
        for (i = 0; i < count; i++) {
            vertex = (const char *)m_vertexData + i * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(692, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(695, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + i * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + m_textureTypeSize + i * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
        }
        vertex = (const char *)m_vertexData + (count - 1) * m_vertexStride;
        memcpy(out, vertex, m_vertexTypeSize * 2);
        out += m_vertexTypeSize * 2;
        if (m_isTextured) {
            if (!m_textureData) {
                hbAssertFailed(719, fileCGGRVBOBackend);
                return;
            }
            if (!m_textureComponents)
                hbAssertFailed(722, fileCGGRVBOBackend);
            memcpy(out, (const char *)m_vertexData + (count - 1) * m_textureStride, m_textureTypeSize);
            out += m_textureTypeSize;
            if (m_textureComponents == 2) {
                memcpy(out, (const char *)m_vertexData + m_textureTypeSize + (count - 1) * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
            }
        }
        break;
    }
    case GL_TRIANGLE_FAN: {
        int components = m_isTextured ? (char)m_textureComponents : 0;
        int size = m_vertexSize + (count * 2 - 1) * (m_vertexTypeSize * 2 + components * m_textureTypeSize);
        reserve(m_vertices, m_vertexSize, size);
        char *out = m_vertices.data() + m_vertexSize;
        m_vertexSize = size;
        if (!m_vertexData) {
            hbAssertFailed(757, fileCGGRVBOBackend);
            return;
        }
        vertex = (const char *)m_vertexData + m_vertexStride;
        memcpy(out, vertex, m_vertexTypeSize * 2);
        out += m_vertexTypeSize * 2;
        if (m_isTextured) {
            if (!m_textureData) {
                hbAssertFailed(770, fileCGGRVBOBackend);
                return;
            }
            if (!m_textureComponents)
                hbAssertFailed(773, fileCGGRVBOBackend);
            memcpy(out, (const char *)m_textureData + m_textureStride, m_textureTypeSize);
            out += m_textureTypeSize;
            if (m_textureComponents == 2) {
                memcpy(out, (const char *)m_textureData + m_textureTypeSize + m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
            }
        }
        vertex = (const char *)m_vertexData + m_vertexStride;
        memcpy(out, vertex, m_vertexTypeSize * 2);
        out += m_vertexTypeSize * 2;
        if (m_isTextured) {
            if (!m_textureData) {
                hbAssertFailed(795, fileCGGRVBOBackend);
                return;
            }
            if (!m_textureComponents)
                hbAssertFailed(798, fileCGGRVBOBackend);
            memcpy(out, (const char *)m_textureData + m_textureStride, m_textureTypeSize);
            out += m_textureTypeSize;
            if (m_textureComponents == 2) {
                memcpy(out, (const char *)m_textureData + m_textureTypeSize + m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
            }
        }
        for (i = 2; i < count; i++) {
            memcpy(out, m_vertexData, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(823, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(826, fileCGGRVBOBackend);
                memcpy(out, m_textureData, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + m_textureTypeSize, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
            vertex = (const char *)m_vertexData + i * m_vertexStride;
            memcpy(out, vertex, m_vertexTypeSize * 2);
            out += m_vertexTypeSize * 2;
            if (m_isTextured) {
                if (!m_textureData) {
                    hbAssertFailed(847, fileCGGRVBOBackend);
                    return;
                }
                if (!m_textureComponents)
                    hbAssertFailed(850, fileCGGRVBOBackend);
                memcpy(out, (const char *)m_textureData + i * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
                if (m_textureComponents == 2) {
                    memcpy(out, (const char *)m_textureData + m_textureTypeSize + i * m_textureStride, m_textureTypeSize);
                    out += m_textureTypeSize;
                }
            }
        }
        vertex = (const char *)m_vertexData + (count - 1) * m_vertexStride;
        memcpy(out, vertex, m_vertexTypeSize * 2);
        out += m_vertexTypeSize * 2;
        if (m_isTextured) {
            if (!m_textureData) {
                hbAssertFailed(874, fileCGGRVBOBackend);
                return;
            }
            if (!m_textureComponents)
                hbAssertFailed(877, fileCGGRVBOBackend);
            memcpy(out, (const char *)m_vertexData + (count - 1) * m_textureStride, m_textureTypeSize);
            out += m_textureTypeSize;
            if (m_textureComponents == 2) {
                memcpy(out, (const char *)m_vertexData + m_textureTypeSize + (count - 1) * m_textureStride, m_textureTypeSize);
                out += m_textureTypeSize;
            }
        }
        break;
    }
    default:
        hbFprintf(&_Stderr, unsupportedArrayMode, mode);
        break;
    }
}
