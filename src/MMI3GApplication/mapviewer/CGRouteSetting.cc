/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CGRouteSegmentC2Eiiiiii=0x093411e4 _ZN22CGSelectedRouteSegmentC1Eiiiiii=0x0934121c _ZN20CGRouteSettingHolderD1Ev=0x09341474 _ZN18CGRouteSegmentListD1Ev=0x09341378 _ZdlPv=0x0807e414 memcpy=0x08049910 */
#include "CGRouteSetting.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGRouteSetting_cpp[] __asm__("s_09a1179c");

void CGRouteSettingHolder::apply(CGRouteSetting *setting, int visible, int color, int style, int enabled)
{
    if (visible == 1)
        setting->m_attributes.m_visible = 1;
    else if (visible == 0)
        setting->m_attributes.m_visible = 0;
    if (enabled == 1)
        setting->m_attributes.m_enabled = 1;
    else if (enabled == 0)
        setting->m_attributes.m_enabled = 0;
    if (color != -2)
        setting->m_attributes.m_color = color;
    if (style != -2)
        setting->m_attributes.m_style = style;
}

void CGRouteSettingHolder::setAttributes(int visible, int color, int style, int enabled)
{
    CGRouteSettingLock lock;
    if (!m_setting)
        hbAssertFailed(164, s_CGRouteSetting_cpp);
    apply(m_setting, visible, color, style, enabled);
    m_setting->m_changed = 1;
    m_setting->m_pending = 1;
}

void CGRouteSettingHolder::setPriority(int priority)
{
    CGRouteSettingLock lock;
    if (!m_setting)
        hbAssertFailed(183, s_CGRouteSetting_cpp);
    m_setting->m_priority = priority;
    m_setting->m_changed = 1;
    m_setting->m_pending = 1;
}

void CGRouteSettingHolder::setWidth(int width)
{
    CGRouteSettingLock lock;
    if (!m_setting)
        hbAssertFailed(194, s_CGRouteSetting_cpp);
    if (m_setting->m_width != width) {
        m_setting->m_width = width;
        m_setting->m_changed = 1;
    }
    m_setting->m_pending = 1;
}

CGSelectedRouteSegment::CGSelectedRouteSegment(int first, int last, int style, int color, int width, int outline)
    : CGRouteSegment(first, last, style, color, width, outline)
{
    select();
}

void CGRouteSettingHolder::release()
{
    if (!m_setting)
        hbAssertFailed(362, s_CGRouteSetting_cpp);
    CGRouteSetting *setting = m_setting;
    if (setting->m_references > 0)
        setting->m_references--;
    else
        delete setting;
}

CGRouteSettingHolder &CGRouteSettingHolder::operator=(const CGRouteSettingHolder &other)
{
    CGRouteSettingLock lock;
    if (m_setting != other.m_setting) {
        release();
        m_setting = other.m_setting;
        if (!m_setting)
            hbAssertFailed(108, s_CGRouteSetting_cpp);
        m_setting->m_references++;
    }
    return *this;
}

CGRouteSettingHolder::~CGRouteSettingHolder()
{
    CGRouteSettingLock lock;
    release();
}

void CGRouteSettingHolder::removeUnselected()
{
    for (int i = m_setting->m_segments.count() - 1; i != -1; i--) {
        if (!m_setting->m_segments.at(i).m_selected)
            m_setting->m_segments.remove(i, i);
    }
}

void CGRouteSettingHolder::clearSelection()
{
    CGRouteSettingLock lock;
    if (!m_setting)
        hbAssertFailed(131, s_CGRouteSetting_cpp);
    m_setting->m_pending = 0;
    for (int i = m_setting->m_segments.count() - 1; i != -1; i--)
        m_setting->m_segments.at(i).m_selected = 0;
}

void CGRouteSettingHolder::copySetting(const CGRouteSettingHolder &other)
{
    CGRouteSettingLock lock;
    if (m_setting != other.m_setting) {
        if (!m_setting)
            hbAssertFailed(146, s_CGRouteSetting_cpp);
        int references = m_setting->m_references;
        *m_setting = *other.m_setting;
        m_setting->m_references = references;
        m_setting->m_changed = 1;
        m_setting->m_pending = 1;
    }
}
