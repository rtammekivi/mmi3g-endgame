/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc */
#include "CGGRLineStyle.h"

extern "C" void *memset(void *data, int value, unsigned size);

enum { GL_TEXTURE_2D = 0xde1, GL_BLEND = 0xbe2, GL_MODELVIEW = 0x1700, GL_TEXTURE = 0x1702, GL_TEXTURE_COORD_ARRAY = 0x8078 };

double squareRoot(double value) __asm__("FUN_08048dcc");
void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
void glLoadIdentity() __asm__("FUN_0804b3f8");
void glScalef(float x, float y, float z) __asm__("FUN_0804c968");

class CGGRTextureTransform {
public:
    CGGRTextureTransform(const CGGRTransform &transform)
    {
        memset(m_values, 0, sizeof(m_values));
        *this = transform;
    }
    CGGRTextureTransform &operator=(const CGGRTransform &transform)
    {
        m_values[0][0] = transform.m_values[0][0];
        m_values[0][1] = transform.m_values[0][1];
        m_values[0][2] = transform.m_values[0][2];
        m_values[1][0] = transform.m_values[1][0];
        m_values[1][1] = transform.m_values[1][1];
        m_values[1][2] = transform.m_values[1][2];
        return *this;
    }
    void scale(const double &x, const double &y) __asm__("FUN_08d597b4");

    double m_values[2][3];
};

void loadMatrix(const CGGRTextureTransform &transform) __asm__("FUN_09259a34");

static inline int isSet(int id)
{
    return id != -1;
}

void CGGRLineStyle::beginEnd(const SGMapLineEnd *end, const SGMapLineStyle &style, SGGRDrawContext *context) const
{
    if (end) {
        CGGRTextureImage *image = (CGGRTextureImage *)end;
        image->bind();
        glEnable(GL_TEXTURE_2D);
        context->graphics()->enableClient(GL_TEXTURE_COORD_ARRAY);
        context->m_isBlended = image->hasAlpha();
        int height = image->height();
        int width = image->width();
        if (height == 1) {
            const CGGRTransform &view = context->m_transform;
            double scale = squareRoot(view.m_values[0][0] * view.m_values[0][0] + view.m_values[1][0] * view.m_values[1][0]);
            glMatrixMode(GL_TEXTURE);
            glLoadIdentity();
            glScalef(scale / width, 0, 1);
            glMatrixMode(GL_MODELVIEW);
        } else {
            CGGRTextureTransform transform(context->m_transform);
            transform.m_values[0][2] -= (int)(transform.m_values[0][2] / width) * width;
            transform.m_values[1][2] -= (int)(transform.m_values[1][2] / height) * height;
            transform.scale(1.0 / width, 1.0 / height);
            glMatrixMode(GL_TEXTURE);
            loadMatrix(transform);
            glMatrixMode(GL_MODELVIEW);
        }
    } else {
        context->graphics()->setColor((const CGColor &)style.m_borderColor);
        context->m_isBlended = isSet(((const signed char *)&style.m_borderColor)[3]);
    }
    if (isBlended(context))
        context->graphics()->setAlpha(context->m_capWidth);
    if (context->m_isBlended)
        context->graphics()->enable(GL_BLEND);
}
