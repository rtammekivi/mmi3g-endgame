/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CGSelectedRouteSegmentC1Eiiiiii=0x0934121c memcpy=0x08049910 */
#include "CGRouteSetting.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGRouteSetting_cpp[] __asm__("s_09a1179c");
extern const char s_invalidSegment[] __asm__("s_09a117b0");
extern const CHBTraceInfo traceSetSegment __asm__("d_09d8aa54");
extern const CGRouteSettingHolder invalidRouteSetting __asm__("d_09d8aa30");

static inline int either(int a, int b)
{
    return a | b;
}

inline int CGRouteSettingHolder::isDummy() const
{
    return m_setting == invalidRouteSetting.m_setting;
}

void CGRouteSettingHolder::setSegment(unsigned first, unsigned last, int visible, int color, int style, int enabled)
{
    CHBTrace trace(&traceSetSegment);
    if (either(isDummy(), first == (unsigned)-1) || either(last == (unsigned)-1, first >= last) || either(color < -2, style < -2)) {
        do {
            trace.error(s_invalidSegment, isDummy(), first, last, style, color);
        } while (0);
        return;
    }
    if (!m_setting)
        hbAssertFailed(234, s_CGRouteSetting_cpp);
    CGRouteSettingLock lock;
    CGRouteSetting *setting = m_setting;
    CGRouteSegmentList &segments = setting->m_segments;
    CGSelectedRouteSegment segment(first, last, setting->m_attributes.m_visible, setting->m_attributes.m_color,
                                   setting->m_attributes.m_style, setting->m_attributes.m_enabled);
    apply(&segment.m_attributes, visible, color, style, enabled);
    int splitsFirst = 0;
    int begin = 0;
    for (; begin < segments.count(); begin++) {
        CGSelectedRouteSegment &other = segments.at(begin);
        if (first > other.m_last)
            continue;
        if (first > other.m_first) {
            if (segment.m_attributes == other.m_attributes) {
                segment.m_first = other.m_first;
            } else {
                begin++;
                splitsFirst = 1;
            }
        }
        break;
    }
    int splitsLast = 0;
    int end;
    for (end = segments.count() - 1; end != -1; end--) {
        CGSelectedRouteSegment &other = segments.at(end);
        if (last >= other.m_first) {
            if (last < other.m_last) {
                if (segment.m_attributes == other.m_attributes) {
                    segment.m_last = other.m_last;
                } else {
                    end--;
                    splitsLast = 1;
                }
            }
            break;
        }
    }
    int isDefault;
    if (segment.m_attributes == m_setting->m_attributes)
        isDefault = 1;
    else
        isDefault = 0;
    int missing = begin - end - isDefault;
    if (missing > 0) {
        segments.insert(begin, missing, segment);
        int copies = missing == 2;
        copies |= isDefault;
        if (copies)
            segments.at(begin - isDefault + 1) = segments.at(begin - 1);
    } else {
        if (missing < 0)
            segments.remove(begin, begin - missing - 1);
        if (!isDefault)
            segments.at(begin) = segment;
    }
    if (splitsFirst)
        segments.at(begin - 1).m_last = segment.m_first;
    if (splitsLast)
        segments.at(begin - isDefault + 1).m_first = segment.m_last;
    m_setting->m_changed = 1;
    m_setting->m_pending = 1;
}
