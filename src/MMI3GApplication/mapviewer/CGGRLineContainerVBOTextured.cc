/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGRLineContainer.h"

enum { ClientArray_TextureCoordinates = 0x8078, Matrix_Texture = 0x1702, Matrix_ModelView = 0x1700, Target_Texture2D = 0xde1 };

extern const char texturedContainerSource[] __asm__("s_09a0e078");
extern const int textureExtent __asm__("d_09a0690c");

extern "C" {
void glMatrixMode(int mode) __asm__("FUN_0804a0d4");
void glLoadIdentity() __asm__("FUN_0804b3f8");
void glTranslatef(float x, float y, float z) __asm__("FUN_0804cd58");
void glEnable(int capability) __asm__("FUN_0804c1f8");
void glDisable(int capability) __asm__("FUN_08049ff4");
}

class CGGRTexture *lineTexture(void *renderer) __asm__("FUN_092b2174");
void bindTexture(class CGGRTexture *texture) __asm__("FUN_092cf10c");

void CGGRLineContainerVBOTextured::toTexture(const CGGRTexturePoint &point, CGCoordinate &x, CGCoordinate &y) const
{
    x = CGCoordinate(point.m_x.value() / (textureExtent / 2));
    y = CGCoordinate(point.m_y.value() / (textureExtent * textureExtent));
}

void CGGRLineContainerVBOTextured::setTextureCorners(CGGRLineContext *context, int width) const
{
    if (width > 31)
        width = 31;
    CGGRTexturePoint corner;
    int top = (textureExtent - width) / 2 - 1;
    float center = textureExtent / 2 - 1;
    int bottom = top + width + 2;
    corner.set(center, top);
    toTexture(corner, context->m_textureCorners[0].m_x, context->m_textureCorners[0].m_y);
    corner.set(center, bottom);
    toTexture(corner, context->m_textureCorners[1].m_x, context->m_textureCorners[1].m_y);
    center -= width / 2 + 1.0f;
    corner.m_y.setValue(top);
    corner.m_x.setValue(center);
    toTexture(corner, context->m_textureCorners[2].m_x, context->m_textureCorners[2].m_y);
    corner.set(center, bottom);
    toTexture(corner, context->m_textureCorners[3].m_x, context->m_textureCorners[3].m_y);
}

void CGGRLineContainerVBOTextured::buildLines(CGGRLineContext *context)
{
    int buffer = context->setBuffer(0);
    int flags = context->m_flags;
    context->m_flags = 0;
    int isTextured = context->m_isTextured;
    context->m_isTextured = 1;
    setTextureCorners(context, context->m_width);
    CGGRLineIterator lines(m_lines);
    while (lines.line()) {
        float length = lines.line()->m_length;
        if (length == 0 || length >= context->m_minimumLength)
            context->m_renderer->addVertices(lines.line(), context);
        lines.advance();
    }
    context->setBuffer(buffer);
    context->m_flags = flags;
    context->m_isTextured = isTextured;
    int lineCount = 0;
    int firstLine = 0;
    context->m_state->takeVertices(&m_first, &m_count, &firstLine, &lineCount, 16);
    if (lineCount)
        hbAssertFailed(87, texturedContainerSource);
    m_width = context->m_width;
}

void CGGRLineContainerVBOTextured::build(CGGRLineContext *context)
{
    if (!m_style->hasLines(0) && !m_style->hasLines(1) && !m_style->hasLines(2))
        return;
    context->m_width = m_style->maximumWidth();
    if (!context->m_width)
        hbAssertFailed(98, texturedContainerSource);
    if (context->m_width > 31)
        context->m_width = 31;
    context->m_lineIndex = m_style->m_range.m_first;
    if (context->m_lineIndex < 0)
        hbAssertFailed(104, texturedContainerSource);
    m_style->begin(context);
    context->m_state->setRecording(1);
    CGCoordinate width(context->m_width + 2);
    context->m_scaledX = context->m_scaleX * width;
    context->m_scaledY = context->m_scaleY * width;
    context->m_pixelSize *= CGCoordinate(context->m_width) / width;
    CGCoordinate radius(context->m_width / 2 + 1.5f);
    context->m_radiusX = context->m_scaleX * radius;
    context->m_radiusY = context->m_scaleY * radius;
    buildLines(context);
    context->m_state->setRecording(0);
    m_style->end(context);
}

void CGGRLineContainerVBOTextured::drawLines(int index, CGGRLineContext *context)
{
    if (!m_style->hasLines(index))
        hbAssertFailed(163, texturedContainerSource);
    m_transform->push(context);
    context->m_width = m_style->width(index);
    if (context->m_width <= 0)
        hbAssertFailed(170, texturedContainerSource);
    if (context->m_width > 31)
        context->m_width = 31;
    m_style->apply(context);
    context->m_surface->m_lock.lock();
    context->m_state->enableClientState(ClientArray_TextureCoordinates);
    if (hasTriangles()) {
        glMatrixMode(Matrix_Texture);
        glLoadIdentity();
        glTranslatef(0, (context->m_width - 1) / (float)textureExtent, 0);
        glMatrixMode(Matrix_ModelView);
        if (context->m_texture)
            bindTexture(lineTexture(context->m_texture));
        glEnable(Target_Texture2D);
        context->m_state->enable(Capability_Blend);
        glDrawArrays(Primitive_TriangleStrip, m_first, m_count);
        context->m_state->disable(Capability_Blend);
        glDisable(Target_Texture2D);
    }
    context->m_state->disableClientState(ClientArray_TextureCoordinates);
    m_style->release(context);
    context->m_surface->m_lock.unlock();
    m_transform->pop(context);
}
