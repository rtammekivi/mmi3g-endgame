/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc */
#include "CGGRPolygonContainer.h"
#include "CGGRTextureImage.h"

enum {
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_MODELVIEW = 0x1700,
    GL_TEXTURE = 0x1702,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glBindTexture(int target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void *memset(void *target, int value, unsigned size);

class CGGRTextureMatrix {
public:
    CGGRTextureMatrix(const CGGRTransform &transform)
    {
        memset(m_values, 0, sizeof m_values);
        m_values[0][0] = transform.m_values[0][0];
        m_values[0][1] = transform.m_values[0][1];
        m_values[0][2] = transform.m_values[0][2];
        m_values[1][0] = transform.m_values[1][0];
        m_values[1][1] = transform.m_values[1][1];
        m_values[1][2] = transform.m_values[1][2];
    }
    void scale(const double &x, const double &y) __asm__("FUN_08d597b4");

    double m_values[2][3];
};

void loadTextureMatrix(const CGGRTextureMatrix &matrix) __asm__("FUN_09259a34");

void CGGRPolygonContainer::drawFill(SGGRDrawContext *context)
{
    int isBlended = 0;
    CGGRTextureImage *texture = m_style->fill().m_texture;
    if (texture) {
        CGGRTextureMatrix matrix(m_style->fill().m_isFixed ? context->m_screenTransform : context->m_transform);
        int width = texture->width();
        int height = texture->height();
        const CGGRTransform &view = context->m_modelView;
        double x = matrix.m_values[0][2] - view.m_values[0][2];
        double y = matrix.m_values[1][2] - view.m_values[1][2];
        x -= (int)(x / width) * width;
        y -= (int)(y / height) * height;
        matrix.m_values[0][2] = view.m_values[0][2] + x;
        matrix.m_values[1][2] = view.m_values[1][2] + y;
        matrix.scale(1.0 / width, 1.0 / height);
        context->m_device->m_mutex.lock();
        glEnable(GL_TEXTURE_2D);
        texture->bind();
        glMatrixMode(GL_TEXTURE);
        loadTextureMatrix(matrix);
        glMatrixMode(GL_MODELVIEW);
        context->m_graphics->enableClient(GL_TEXTURE_COORD_ARRAY);
        if (texture->hasAlpha())
            isBlended = 1;
    } else {
        CGColor color = m_style->fill().m_color;
        if (color.alpha() != 255)
            isBlended = 1;
        if (m_style->fill().m_isRaised)
            color.m_alpha = 0;
        context->m_device->m_mutex.lock();
        context->m_graphics->setColor(color);
    }
    if (isBlended)
        context->m_graphics->enable(GL_BLEND);
    context->m_device->m_mutex.unlock();
    fillItems(context, texture != 0);
    if (texture) {
        context->m_device->m_mutex.lock();
        glDisable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, 0);
        context->m_graphics->disableClient(GL_TEXTURE_COORD_ARRAY);
        context->m_device->m_mutex.unlock();
    }
    if (isBlended) {
        context->m_device->m_mutex.lock();
        context->m_graphics->disable(GL_BLEND);
        context->m_device->m_mutex.unlock();
    }
}
