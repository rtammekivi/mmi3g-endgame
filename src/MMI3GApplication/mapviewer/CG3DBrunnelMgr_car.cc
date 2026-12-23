/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCarPosition __asm__("d_09d88fbc");
extern const char textCarPosition[] __asm__("s_09a01950");

enum { FullCircle = 360 };

struct SGBrunnelPosition {
    SGBrunnelPosition(double x, double y) : m_x(x), m_y(y) {}

    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

struct SGBrunnelBounds {
    int contains(const SGBrunnelPosition &position) const __asm__("FUN_092a6510");

    float m_left;
    float m_top;
    float m_right;
    float m_bottom;
};

class CG3DBrunnel {
public:
    const SGBrunnelBounds &bounds() const { return m_bounds; }
    int isCarInside(float x, float y, float direction, int layer) __asm__("FUN_092dce4c");

private:
    SGBrunnelBounds m_bounds;
};

class CGBrunnelList {
public:
    int count() const { return m_count; }
    CG3DBrunnel *const &operator[](int index) const __asm__("FUN_0807193c");

private:
    int m_count;
    int m_capacity;
    CG3DBrunnel **m_data;
    CG3DBrunnel *m_default;
};

class CG3DBrunnelMgr {
public:
    virtual ~CG3DBrunnelMgr();
    int isCarInside(float x, float y, float direction, float scale, int layer) const __asm__("FUN_092a6cf4");

private:
    void *m_context;
    CGBrunnelList m_brunnels;
    int m_24[20];
    float m_maximumScale;
};

int CG3DBrunnelMgr::isCarInside(float x, float y, float direction, float scale, int layer) const
{
    CHBTrace trace(&traceCarPosition);
    int result = 0;
    if (!(scale > m_maximumScale)) {
        while (direction > FullCircle)
            direction -= FullCircle;
        trace.info(textCarPosition, x, y, direction);
        SGBrunnelPosition position(x, y);
        for (int i = 0; !result && i < m_brunnels.count(); i++) {
            if (m_brunnels[i]->bounds().contains(position)) {
                CG3DBrunnel *brunnel = m_brunnels[i];
                result = brunnel->isCarInside(x, y, direction, layer);
            }
        }
    }
    return result;
}
