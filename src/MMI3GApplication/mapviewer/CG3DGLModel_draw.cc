/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c glShadeModel=0x0804c930 glEnableClientState=0x080499d4 glDisableClientState=0x0804c658 glEnable=0x0804c1f8 glDisable=0x08049ff4 glVertexPointer=0x0804b5b8 glColorPointer=0x0804c8c0 glDrawArrays=0x08049e50 memset=0x0804b7cc glClear=0x0804c47c glColor4f=0x0804cf18 glDepthMask=0x0804a064 glHint=0x08048e90 glLineWidth=0x0804a56c glMaterialfv=0x0804c86c glNormalPointer=0x0804c9a0 glPolygonOffset=0x0804a710 */
#include "CHBTrace.h"
#include "CG3DGLModel.h"

extern "C" {
void glShadeModel(unsigned mode);
void glEnableClientState(unsigned array);
void glDisableClientState(unsigned array);
void glEnable(unsigned capability);
void glDisable(unsigned capability);
void glClear(unsigned mask);
void glPolygonOffset(float factor, float units);
void glVertexPointer(int size, unsigned type, int stride, const void *pointer);
void glColorPointer(int size, unsigned type, int stride, const void *pointer);
void glNormalPointer(unsigned type, int stride, const void *pointer);
void glMaterialfv(unsigned face, unsigned name, const float *values);
void glDrawArrays(unsigned mode, int first, int count);
void glHint(unsigned target, unsigned mode);
void glLineWidth(float width);
void glDepthMask(unsigned char isEnabled);
void glColor4f(float red, float green, float blue, float alpha);
void *memset(void *to, int value, unsigned size);
}

enum {
    GL_LINES = 1,
    GL_TRIANGLES = 4,
    GL_DEPTH_BUFFER_BIT = 0x100,
    GL_FRONT_AND_BACK = 0x408,
    GL_LINE_SMOOTH = 0x0b20,
    GL_CULL_FACE = 0x0b44,
    GL_LIGHTING = 0x0b50,
    GL_COLOR_MATERIAL = 0x0b57,
    GL_BLEND = 0x0be2,
    GL_LINE_SMOOTH_HINT = 0x0c52,
    GL_NICEST = 0x1102,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_FLOAT = 0x1406,
    GL_AMBIENT_AND_DIFFUSE = 0x1602,
    GL_SMOOTH = 0x1d01,
    GL_POLYGON_OFFSET_FILL = 0x8037,
    GL_NORMAL_ARRAY = 0x8075,
    GL_COLOR_ARRAY = 0x8076
};

struct SGMaterialColor {
    SGMaterialColor() { memset(this, 0, sizeof *this); }

    float red() const { return m_red; }
    float green() const { return m_green; }
    float blue() const { return m_blue; }
    float alpha() const { return m_alpha; }

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

extern const CHBTraceInfo traceDraw __asm__("d_09d8901c");
extern const char textSubmodel[] __asm__("s_09a021e0");
extern const char textVertex[] __asm__("s_09a021ec");
extern const char textAllocated[] __asm__("s_09a0221c");
extern const char textDisable[] __asm__("s_09a02234");
extern const char textEnable[] __asm__("s_09a02284");

void CG3DGLModel::draw(CGVertexBufferManager *buffers, int isOutlined)
{
    CHBTrace trace(&traceDraw);
    if (buffers)
        m_buffers = buffers;
    int i;
    glShadeModel(GL_SMOOTH);
    glEnableClientState(GL_COLOR_ARRAY);
    glEnable(GL_CULL_FACE);
    glClear(GL_DEPTH_BUFFER_BIT);
    if (trace.isEnabled(8)) {
        for (i = 0; i < m_parts.m_count; i++) {
            trace.info(textSubmodel, i);
            for (int j = 0; j < m_parts[i].m_vertices.m_count; j++)
                trace.info(textVertex, m_parts[i].m_vertices[j].m_position.x(), m_parts[i].m_vertices[j].m_position.y(),
                           m_parts[i].m_vertices[j].m_position.z(), m_parts[i].m_vertices[j].m_color.red(),
                           m_parts[i].m_vertices[j].m_color.green(), m_parts[i].m_vertices[j].m_color.blue(),
                           m_parts[i].m_vertices[j].m_color.alpha());
        }
    }
    i = 0;
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1, 1);
    if (m_buffers && !m_partBuffers.count()) {
        for (; i < m_parts.m_count; i++) {
            int size = m_parts[i].m_vertices.m_count * sizeof(SGGLModelVertex);
            int buffer = m_buffers->allocate(size);
            trace.info(textAllocated, size);
            if (buffer) {
                const void *data = &m_parts[i].m_vertices[0];
                m_buffers->upload(0, size, data);
            }
            m_partBuffers.insert(m_partBuffers.count(), 1, &buffer);
        }
    }
    for (i = 0; i < m_parts.m_count; i++) {
        if (m_buffers) {
            int buffer = m_partBuffers[i];
            m_buffers->bind(buffer);
            glVertexPointer(3, GL_FLOAT, sizeof(SGGLModelVertex), m_buffers->data());
            glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(SGGLModelVertex), m_buffers->data() + 24);
        } else {
            glVertexPointer(3, GL_FLOAT, sizeof(SGGLModelVertex), &m_parts[i].m_vertices[0]);
            glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(SGGLModelVertex), &m_parts[i].m_vertices[0].m_color);
        }
        if (m_parts[i].m_isTransparent)
            glEnable(GL_BLEND);
        if (m_parts[i].m_hasNormals) {
            glEnableClientState(GL_NORMAL_ARRAY);
            if (m_buffers)
                glNormalPointer(GL_FLOAT, sizeof(SGGLModelVertex), m_buffers->data() + 12);
            else
                glNormalPointer(GL_FLOAT, sizeof(SGGLModelVertex), &m_parts[i].m_vertices[0].m_normal);
            glEnable(GL_LIGHTING);
        } else {
            glDisable(GL_LIGHTING);
        }
        if (m_parts[i].m_isUniform) {
            glDisable(GL_COLOR_MATERIAL);
            SGMaterialColor color;
            color.m_red = m_parts[i].m_vertices[0].m_color.m_blue / 255.0f;
            color.m_green = m_parts[i].m_vertices[0].m_color.m_green / 255.0f;
            color.m_blue = m_parts[i].m_vertices[0].m_color.m_red / 255.0f;
            color.m_alpha = m_parts[i].m_vertices[0].m_color.m_alpha / 255.0f;
            trace.info(textDisable, i, color.red(), color.green(), color.blue(), color.alpha());
            glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, &color.m_red);
        } else {
            glEnable(GL_COLOR_MATERIAL);
            trace.info(textEnable, i);
        }
        glDrawArrays(GL_TRIANGLES, 0, m_parts[i].m_vertices.m_count);
        glDisable(GL_BLEND);
        glDisableClientState(GL_NORMAL_ARRAY);
        if (m_buffers)
            m_buffers->unbind();
    }
    glDisable(GL_POLYGON_OFFSET_FILL);
    if (isOutlined) {
        glEnableClientState(GL_NORMAL_ARRAY);
        glEnable(GL_LINE_SMOOTH);
        glEnable(GL_BLEND);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
        glEnable(GL_LIGHTING);
        glLineWidth(2);
        glDepthMask(0);
        if (m_buffers && !m_outlineBuffers.count()) {
            for (i = 0; i < m_parts.m_count; i++) {
                int size = m_parts[i].m_outline.m_count * sizeof(SGGLModelVertex);
                int buffer = m_buffers->allocate(size);
                if (buffer) {
                    const void *data = &m_parts[i].m_outline[0];
                    m_buffers->upload(0, size, data);
                }
                m_outlineBuffers.insert(m_outlineBuffers.count(), 1, &buffer);
            }
        }
        for (i = 0; i < m_parts.m_count; i++) {
            if (m_parts[i].m_outline.m_count <= 0)
                continue;
            if (m_buffers) {
                int buffer = m_outlineBuffers[i];
            m_buffers->bind(buffer);
                glVertexPointer(3, GL_FLOAT, sizeof(SGGLModelVertex), m_buffers->data());
                glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(SGGLModelVertex), m_buffers->data() + 24);
                glNormalPointer(GL_FLOAT, sizeof(SGGLModelVertex), m_buffers->data() + 12);
            } else {
                glVertexPointer(3, GL_FLOAT, sizeof(SGGLModelVertex), &m_parts[i].m_outline[0]);
                glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(SGGLModelVertex), &m_parts[i].m_outline[0].m_color);
                glNormalPointer(GL_FLOAT, sizeof(SGGLModelVertex), &m_parts[i].m_outline[0].m_normal);
            }
            if (m_parts[i].m_isUniform) {
                glDisable(GL_COLOR_MATERIAL);
                SGMaterialColor color;
                color.m_red = m_parts[i].m_outline[0].m_color.m_blue / 255.0f;
                color.m_green = m_parts[i].m_outline[0].m_color.m_green / 255.0f;
                color.m_blue = m_parts[i].m_outline[0].m_color.m_red / 255.0f;
                color.m_alpha = m_parts[i].m_outline[0].m_color.m_alpha / 255.0f;
                trace.info(textDisable, i, color.red(), color.green(), color.blue(), color.alpha());
                glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, &color.m_red);
            } else {
                glEnable(GL_COLOR_MATERIAL);
                trace.info(textEnable, i);
            }
            glDrawArrays(GL_LINES, 0, m_parts[i].m_outline.m_count);
            if (m_buffers)
                m_buffers->unbind();
        }
        glDepthMask(1);
        glDisable(GL_LIGHTING);
        glLineWidth(1);
        glDisable(GL_BLEND);
        glDisable(GL_LINE_SMOOTH);
    }
    glDisable(GL_COLOR_MATERIAL);
    glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glColor4f(1, 1, 1, 1);
    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
}
