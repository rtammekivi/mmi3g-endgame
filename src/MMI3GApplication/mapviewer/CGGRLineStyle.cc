/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGGRLineStyleC1Ev=0x092d2478 _ZN13CGGRLineStyleD1Ev=0x092d23f4 __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN15SGMapLineStylesC2Ev=0x09336a00 _ZN14SGGRLevelRangeC1Ev=0x092b2040 _ZN16CGGRTextureImageC1Eiii=0x092cf0a0 _ZN16CGGRTextureImageD1Ev=0x092cf0cc _ZN14CGMapLineFlagsD1Ev=0x0926a286 _ZN14CGMapLineRangeD1Ev=0x0926a294 */
#include "CGGRLineStyle.h"

static inline int maximum(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

static inline int isUsed(int id)
{
    return id != 0;
}

static inline int isSet(int id)
{
    return id != -1;
}

static inline int hasFlag(int flags, int flag)
{
    return (flags & flag) != 0;
}

extern const char fileCGGRLineStyle[] __asm__("s_09a06f34");

int CGGRLineStyle::borderWidth(int line) const
{
    switch (line) {
    case 0:
        return m_bottomLine.m_borderWidth;
    case 1:
        return m_middleLine.m_borderWidth;
    case 2:
        return m_topLine.m_borderWidth;
    }
    return 1;
}

int CGGRLineStyle::textureKind(int line) const
{
    const SGMapLineEnd *lineEnd = end(line);
    int kind = 0;
    if (lineEnd)
        kind = lineEnd->m_range.m_count == 1 ? 1 : 2;
    return kind;
}

void CGGRLineStyle::apply(SGGRDrawContext *context) const
{
    int index = lineOf(context->m_pass);
    if (index <= 2) {
        const SGMapLineEnd *lineEnd = end(index);
        const SGMapLineStyle &style = line(index);
        context->m_isSmooth = !(style.m_isRounded & 1);
        (float &)context->m_direction = style.m_direction.value();
        context->m_isRounded = style.m_isRounded;
        if (hasFlag(context->graphics()->m_flags, 16)) {
            context->m_color = (const unsigned &)m_middleLine.m_colors[0];
            context->m_borderColor = (const unsigned &)m_middleLine.m_colors[1];
            if (isUsed(m_middleLine.m_width) & isSet(m_middleLine.m_width))
                context->m_width = m_middleLine.m_width;
            else
                context->m_width = 0;
        }
        context->m_textureKind = textureKind(index);
        applyEnd(lineEnd, style, context);
    }
}

void CGGRLineStyle::begin(SGGRDrawContext *context)
{
    unsigned index = lineOf(context->m_pass);
    if (index <= 2) {
        context->m_device->m_mutex.lock();
        prepareTexture(context, index);
        const SGMapLineEnd *lineEnd = end(index);
        const SGMapLineStyle &style = line(index);
        context->m_isSmooth = !(style.m_isRounded & 1);
        (float &)context->m_direction = style.m_direction.value();
        context->m_isRounded = style.m_isRounded;
        if (hasFlag(context->graphics()->m_flags, 16)) {
            context->m_color = (const unsigned &)m_middleLine.m_colors[0];
            context->m_borderColor = (const unsigned &)m_middleLine.m_colors[1];
            if (isUsed(m_middleLine.m_width) & isSet(m_middleLine.m_width))
                context->m_width = m_middleLine.m_width;
            else
                context->m_width = 0;
        }
        context->m_textureKind = textureKind(index);
        beginEnd(lineEnd, style, context);
        context->m_device->m_mutex.unlock();
    }
}

int CGGRLineStyle::isBlended(const SGGRDrawContext *context) const
{
    return ((context->m_flags >> 1) & 1 || context->m_features & 1) && context->m_isSmooth && CGGRDirection(0).value() == context->m_direction.value() && context->m_textureKind != 2;
}

int CGGRLineStyle::largestBorderWidth() const
{
    return maximum(maximum(m_bottomLine.m_borderWidth, m_middleLine.m_borderWidth), m_topLine.m_borderWidth);
}

int CGGRLineStyle::isEnabled(unsigned part) const
{
    switch (part) {
    case 0:
        return m_bottomLine.m_isEnabled;
    case 1:
        return m_middleLine.m_isEnabled;
    case 2:
        return m_topLine.m_isEnabled;
    case 3:
        return ((const CGGRLinePattern *)&m_ends[0])->isEnabled();
    case 4:
        return ((const CGGRLinePattern *)&m_ends[1])->isEnabled();
    }
    hbAssertFailed(507, fileCGGRLineStyle);
    return 0;
}

void CGGRLineStyle::prepareTexture(SGGRDrawContext *context, int index)
{
    if (!m_isLoaded[index]) {
        if (!isSet(line(index).m_width)) {
            if (m_textures[index]) {
                delete m_textures[index];
                m_textures[index] = 0;
            }
        } else {
            if (!m_textures[index])
                m_textures[index] = new CGGRTextureImage(1, 1, 0);
            loadTexture(context, index);
        }
        m_isLoaded[index] = 1;
    }
}

CGGRLineStyle::~CGGRLineStyle()
{
    for (int i = 0; i < LineCount; i++) {
        if (m_textures[i]) {
            delete m_textures[i];
            m_textures[i] = 0;
        }
    }
}

CGGRLineStyle::CGGRLineStyle()
{
    for (int i = 0; i < LineCount; i++) {
        m_textures[i] = 0;
        m_isLoaded[i] = 0;
    }
    for (int i = 0; i < 5; i++)
        m_ids[i] = -1;
}
