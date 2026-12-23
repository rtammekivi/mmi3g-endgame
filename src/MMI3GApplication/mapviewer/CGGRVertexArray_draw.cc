/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGGRDrawContext.h"
#include "CGGRVertexArray.h"

enum {
    GL_LINES = 1,
    GL_TRIANGLES = 4,
    GL_LINE_SMOOTH = 0xb20,
    GL_LINE_STIPPLE = 0xb24,
    GL_BLEND = 0xbe2
};

extern const int vertexType __asm__("d_09a0a360");

void CGGRVertexArray::setPointers(int stride, const float *vertices, const SGGRDrawContext *context) const
{
    context->graphics()->setVertexPointer(2, vertexType, stride, vertices);
    if (vertices) {
        int components = context->m_isPatterned || !context->graphics()->hasShortVertices() ? 2 : context->m_textureKind;
        if (components)
            context->graphics()->setTexturePointer(components, vertexType, stride, vertices + 2);
    }
}

void CGGRVertexArray::draw(const SGGRDrawContext *const context, int mode) const
{
    if (!m_count)
        return;
    int components = context->m_textureKind + 2;
    if (!context->graphics()->hasShortVertices())
        components = 4;
    int stride = components * sizeof(float);
    switch (mode) {
    case GL_LINES:
        setPointers(stride, m_begin, context);
        if (context->isAntialiased() && context->graphics()->hasShortVertices())
            context->graphics()->enable(GL_LINE_SMOOTH);
        if (context->isAntialiased() && !context->m_isBlended && context->graphics()->hasShortVertices())
            context->graphics()->enable(GL_BLEND);
        if (context->m_width && context->graphics()->hasStipples() && context->graphics()->hasShortVertices()) {
            context->graphics()->setBlendColors(context->m_width, context->m_color, context->m_borderColor);
            context->graphics()->enable(GL_LINE_STIPPLE);
        }
        context->graphics()->draw(GL_LINES, 0, m_count);
        if (context->m_width && context->graphics()->hasStipples() && context->graphics()->hasShortVertices())
            context->graphics()->disable(GL_LINE_STIPPLE);
        if (context->isAntialiased() && !context->m_isBlended && context->graphics()->hasShortVertices())
            context->graphics()->disable(GL_BLEND);
        if (context->isAntialiased() && context->graphics()->hasShortVertices())
            context->graphics()->disable(GL_LINE_SMOOTH);
        break;
    case GL_TRIANGLES:
        setPointers(stride, m_begin, context);
        context->graphics()->draw(GL_TRIANGLES, 0, m_count);
        break;
    }
}
