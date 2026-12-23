/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CGMapNameC2Ev=0x0929fafc _ZTV9CGMapName=0x09a00e84 _ZN13CGMapNameRectC1Ev=0x080bbd60 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a00dc4"
#include "CGMapName.h"
#include "CHBTrace.h"

double atan(double value) __asm__("FUN_0804bee8");

extern const CHBTraceInfo traceRemoveOthers __asm__("d_09d88e6c");
extern const CHBTraceInfo traceProjectScale __asm__("d_09d88e78");
extern const char textOtherType[] __asm__("s_09a00ee4");
extern const char textBoundary[] __asm__("s_09a00ef4");
extern const char textDisplayPosition[] __asm__("s_09a00f10");
extern const char textDisplayDifference[] __asm__("s_09a00f24");
extern const char textFaceScale[] __asm__("s_09a00f58");

class CGMapNameFilter {
public:
    virtual int accepts(const CGMapName *name);
};

struct SGMapNameCandidate {
    CGMapName *m_name;
    int m_4;
};

void removeOtherNames(CGMapNameContext *view, CGMapNameDrawContext *context, CGMapNameFilter *filter, SGMapNameCandidate *candidates, int count) __asm__("FUN_0929fdd4");

CGMapName::CGMapName() : m_next(0), m_type(TypeUnknown), m_isRemoved(0), m_flag1(0), m_flag2(0), m_flag3(0), m_flag4(0)
{
}

double CGMapName::angle(const SGMapNamePoint &point)
{
    const SGMapNamePoint &own = position();
    int x = own.m_x - point.m_x;
    int y = point.m_y - own.m_y;
    if (x == 0)
        return y > 0 ? 0.0 : 3.14159265358979323846;
    double slope = atan(static_cast<double>(y) / x);
    if (x > 0)
        return 3.14159265358979323846 / 2 - slope;
    return 3 * 3.14159265358979323846 / 2 - slope;
}

void removeOtherNames(CGMapNameContext *view, CGMapNameDrawContext *context, CGMapNameFilter *filter, SGMapNameCandidate *candidates, int count)
{
    CHBTrace trace(&traceRemoveOthers);
    if (candidates) {
        while (--count >= 0) {
            if (candidates[count].m_name && candidates[count].m_name->name17() && candidates[count].m_name->m_type != 9
                && filter->accepts(candidates[count].m_name)) {
                CGMapName *name = candidates[count].m_name;
                trace.info(textOtherType, name->m_type);
                view->m_collision->remove(name);
                name->release(context);
                name->m_flag1 = 0;
                for (int j = count; --j >= 0;)
                    if (candidates[j].m_name == name)
                        candidates[j].m_name = 0;
            }
        }
    }
}

void CGMapName::projectScale(CGMapNameContext *view, float *scale, float *anchorX, float *anchorY, SGMapNamePoint *position)
{
    CHBTrace trace(&traceProjectScale);
    CGMapNameRect rect;
    boundingRect(rect, 0);
    trace.info(textBoundary, rect.x(), rect.y(), rect.x() + rect.width(), rect.y() + rect.height());
    trace.info(textDisplayPosition, position->m_x, position->m_y);
    int x = rect.x() - position->m_x;
    int y = rect.y() + rect.height() - position->m_y;
    trace.info(textDisplayDifference, position->m_x, position->m_y, x, y);
    *scale = view->m_scale;
    *anchorX = x;
    *anchorY = -y;
    trace.info(textFaceScale, *scale, *anchorX, *anchorY);
}
