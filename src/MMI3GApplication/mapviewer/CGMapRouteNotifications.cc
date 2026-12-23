/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 printf=0x08048fc4 */
#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

extern "C" int printf(const char *format, ...);

extern const CHBTraceInfo traceNotifyRoutes __asm__("d_09d0ed34");
extern const CHBTraceInfo traceNotifyColors __asm__("d_09d0ed28");
extern const char s_availableRoutes[] __asm__("s_09835300");
extern const char s_route[] __asm__("s_09835328");
extern const char s_color[] __asm__("s_09835358");
extern const char s_notifyListeners[] __asm__("s_09835368");
extern const char s_routeColor[] __asm__("s_0983537c");

enum { TRACE_INFO = 8, COLOR_MASK = 0xffffff };

class CGMapRouteId {
public:
    CHBString &toString(CHBString &text) const __asm__("FUN_081b060c");
    const char *format(char *text) const __asm__("FUN_08ca8c50");

private:
    int m_0[5];
};

struct CGMapAvailableRoute {
    int m_id;
    unsigned char m_type;
    CGMapRouteId m_segment;
    int m_updates;
    int m_state;
    int m_24;
};

struct CGMapRouteColor {
    unsigned alpha() const { return m_color >> 24; }
    unsigned rgb() const { return m_color & COLOR_MASK; }

    CGMapRouteId m_segment;
    unsigned m_color;
};

class CGMapAvailableRoutes {
public:
    int count() const { return m_count; }
    const CGMapAvailableRoute &operator[](int index) const __asm__("FUN_0855e87c");

private:
    int m_count;
};

class CGMapRouteColors {
public:
    int count() const { return m_count; }
    const CGMapRouteColor &operator[](int index) const __asm__("FUN_08d455e4");

private:
    int m_count;
};

class CGMapRouteNotifier {
public:
    void notifyRoutes(const CGMapAvailableRoutes &routes) __asm__("FUN_08d45504");
    void notifyColors(const CGMapRouteColors &colors) __asm__("FUN_08d456a0");

private:
    void setRoutes(const CGMapAvailableRoutes &routes) __asm__("FUN_08d2a71c");
    void setColors(const CGMapRouteColors &colors) __asm__("FUN_08d2a4cc");
};

class CGMapRouteColorPrinter {
public:
    virtual ~CGMapRouteColorPrinter();
    void onColors(const CGMapRouteColors &colors) __asm__("FUN_08d4561c");
};

void CGMapRouteNotifier::notifyRoutes(const CGMapAvailableRoutes &routes)
{
    CHBTrace trace(&traceNotifyRoutes);
    trace.info(s_availableRoutes, routes.count());
    if (trace.isEnabled(TRACE_INFO)) {
        CHBString text;
        for (int i = 0; i < routes.count(); i++) {
            const CGMapAvailableRoute &route = routes[i];
            trace.info(s_route, i, route.m_id, route.m_type, route.m_segment.toString(text).c_str(), route.m_updates,
                       route.m_state);
        }
    }
    setRoutes(routes);
}

void CGMapRouteColorPrinter::onColors(const CGMapRouteColors &colors)
{
    printf(s_color, colors[0].rgb(), colors[0].alpha());
    printf(s_color, colors[1].rgb(), colors[1].alpha());
    delete this;
}

void CGMapRouteNotifier::notifyColors(const CGMapRouteColors &colors)
{
    CHBTrace trace(&traceNotifyColors);
    if (trace.isEnabled(TRACE_INFO)) {
        trace.info(s_notifyListeners);
        for (int i = 0; i < colors.count(); i++) {
            const CGMapRouteColor &color = colors[i];
            char text[36];
            trace.info(s_routeColor, i, color.m_segment.format(text), color.rgb());
        }
    }
    setColors(colors);
}
