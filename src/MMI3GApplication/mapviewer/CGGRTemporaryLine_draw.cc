/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14SGGRLineBoundsC1Ev=0x08d0b728 _ZN9SGGRColorC1Ev=0x092cf2e8 _ZN8CGGRLineC1EPK13SGGRLinePointjP18CGGRPrimitiveOwnerRK9SGGRColorRK14SGGRLineBounds=0x092f3b70 _ZN8CGGRLineD1Ev=0x092f3bc8 */
#include "CGGRTemporaryLine.h"
#include "CGGRTile.h"

class CGGRLineRenderer {
public:
    void draw(const CGGRLine &line, SGGRDrawContext *context) __asm__("FUN_092ce280");
};

typedef void (*GLSetVolumeClipping)(float left, float right, float bottom, float top);

extern GLSetVolumeClipping glSetVolumeClippingQNX __asm__("d_09a5af60");

int CGGRTemporaryLine::draw(SGGRDrawContext *context) const
{
    const CGGRLine *line = m_line;
    if (!line)
        return 1;
    if (!m_tile)
        hbAssertFailed(58, fileCGGRTemporaryLineContainer);
    else
        m_tile->begin(context, 1);
    unsigned flags = context->m_flags;
    context->m_flags = 0;
    context->graphics()->setClipping(1);
    if (glSetVolumeClippingQNX) {
        context->m_device->m_mutex.lock();
        glSetVolumeClippingQNX(-10.0f, 10.0f, -10.0f, 10.0f);
        context->m_device->m_mutex.unlock();
    }
    if (m_passedStyle && m_position >= 0) {
        int part = m_passedStyle->lineOf(context->m_pass);
        if (part >= 0 && (context->m_capWidth = m_passedStyle->borderWidth(part)) > 0 && m_passedStyle->isEnabled(part)) {
            m_passedStyle->begin(context);
            int count = m_position + 2;
            if (count >= (int)line->count())
                count = line->count() - 1;
            context->updateCapScale();
            CGGRLine passed(&line->point(0), count, 0, SGGRColor(), SGGRLineBounds());
            context->m_device->m_mutex.lock();
            context->m_lineRenderer->draw(passed, context);
            context->m_device->m_mutex.unlock();
            m_passedStyle->finish(context);
        }
    }
    if (m_style) {
        int part = m_style->lineOf(context->m_pass);
        if (part >= 0 && (context->m_capWidth = m_style->borderWidth(part)) > 0 && m_style->isEnabled(part)) {
            int first = m_position;
            if (first < 0)
                first = 0;
            int count = line->count() - first - 1;
            if (count > 1) {
                m_style->begin(context);
                first++;
                context->updateCapScale();
                CGGRLine rest(&line->point(first), count, 0, SGGRColor(), SGGRLineBounds());
                context->m_device->m_mutex.lock();
                context->m_lineRenderer->draw(rest, context);
                context->m_device->m_mutex.unlock();
                m_style->finish(context);
            }
        }
    }
    if (!m_tile)
        hbAssertFailed(136, fileCGGRTemporaryLineContainer);
    else
        m_tile->end(context, 1);
    context->graphics()->setClipping(0);
    context->m_flags = flags;
    if (glSetVolumeClippingQNX) {
        context->m_device->m_mutex.lock();
        glSetVolumeClippingQNX(-10.0f, 10.0f, -10.0f, 10.0f);
        context->m_device->m_mutex.unlock();
    }
    return 1;
}
