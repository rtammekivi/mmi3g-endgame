/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strcpy=0x08048cd0 sprintf=0x0804bf58 strlen=0x0804cc08 strncpy=0x0804b1ac */
#include "CGMapStyleHandler.h"
#include "CHBTrace.h"

extern "C" {
char *strcpy(char *target, const char *source);
char *strncpy(char *target, const char *source, unsigned size);
unsigned strlen(const char *text);
int sprintf(char *text, const char *format, ...);
}

extern const char s_099fb47c[] __asm__("s_099fb47c");
extern const char s_099fb488[] __asm__("s_099fb488");
extern const char s_099fb48c[] __asm__("s_099fb48c");
extern const char s_099fb494[] __asm__("s_099fb494");
extern const char s_099fb49c[] __asm__("s_099fb49c");
extern const char s_099fb4b4[] __asm__("s_099fb4b4");
extern const char s_099fb4d0[] __asm__("s_099fb4d0");
extern const char s_099fb4d4[] __asm__("s_099fb4d4");
extern const char s_099fb4f4[] __asm__("s_099fb4f4");
extern const char s_099fb50c[] __asm__("s_099fb50c");
extern const char s_099fb528[] __asm__("s_099fb528");
extern const char s_099fb540[] __asm__("s_099fb540");
extern const char s_099fb55c[] __asm__("s_099fb55c");
extern const char s_099fb57c[] __asm__("s_099fb57c");
extern const char s_099fb594[] __asm__("s_099fb594");
extern const char s_099fb5ac[] __asm__("s_099fb5ac");
extern const char s_099fb5c0[] __asm__("s_099fb5c0");
extern const char s_099fb5e0[] __asm__("s_099fb5e0");
extern const char s_099fb5f4[] __asm__("s_099fb5f4");
extern const char s_099fb618[] __asm__("s_099fb618");
extern const char s_099fb62c[] __asm__("s_099fb62c");
extern const char s_099fb64c[] __asm__("s_099fb64c");
extern const char s_099fb660[] __asm__("s_099fb660");
extern const char s_099fb680[] __asm__("s_099fb680");
extern const char s_099fb6a4[] __asm__("s_099fb6a4");
extern const char s_099fb6c8[] __asm__("s_099fb6c8");
extern const char s_099fb6fc[] __asm__("s_099fb6fc");
extern const char s_099fb724[] __asm__("s_099fb724");
extern const char s_099fb74c[] __asm__("s_099fb74c");
extern const char s_099fb778[] __asm__("s_099fb778");
extern const char s_099fb7b0[] __asm__("s_099fb7b0");
extern const char s_099fb7c4[] __asm__("s_099fb7c4");
extern const char s_099fb7e4[] __asm__("s_099fb7e4");
extern const char s_099fb7fc[] __asm__("s_099fb7fc");
extern const char s_099fb818[] __asm__("s_099fb818");
extern const char s_099fb83c[] __asm__("s_099fb83c");
extern const char s_099fb858[] __asm__("s_099fb858");
extern const char s_099fb870[] __asm__("s_099fb870");
extern const char s_099fb88c[] __asm__("s_099fb88c");
extern const char s_099fb8b0[] __asm__("s_099fb8b0");

extern const CHBTraceInfo traceDump __asm__("d_09d854a0");

void CGMapStyleHandler::dump()
{
    enum { ScalesSize = 1000 };

    CHBTrace trace(&traceDump);
    char scales[ScalesSize];
    char scale[32];
    int length = 8;
    strcpy(scales, s_099fb47c);
    unsigned i = 0;
    if (m_scales) {
        for (; i < m_scaleCount; i++) {
            sprintf(scale, s_099fb488, m_scales[i]);
            int added = strlen(scale);
            if (length + added < ScalesSize) {
                strncpy(scales + length, scale, added);
                length += added;
            }
        }
    }
    if (length < ScalesSize - 1)
        scales[length] = 0;
    trace.info(s_099fb49c, m_images->isLoaded() ? s_099fb48c : s_099fb494);
    trace.info(s_099fb4b4);
    trace.info(s_099fb4d0, scales);
    trace.info(s_099fb4d4);
    trace.info(s_099fb4f4, m_streets.styleCount());
    trace.info(s_099fb50c, m_streets.ruleStyleCount());
    trace.info(s_099fb528, m_routeTracesCount);
    trace.info(s_099fb540, m_ruleTracesCount);
    trace.info(s_099fb55c);
    trace.info(s_099fb57c, m_areas.areaCount());
    trace.info(s_099fb594, m_areas.heightCount());
    trace.info(s_099fb5ac, m_areas.textureCount());
    trace.info(s_099fb5c0);
    trace.info(s_099fb5e0, m_points.count());
    m_points.dumpTypes();
    trace.info(s_099fb5f4);
    trace.info(s_099fb618, m_carsorCount);
    trace.info(s_099fb62c);
    trace.info(s_099fb64c, m_eventPointCount);
    trace.info(s_099fb660, m_eventCount);
    trace.info(s_099fb680, m_routeEventCount);
    trace.info(s_099fb6a4, m_bothSidesEventCount);
    trace.info(s_099fb6c8, m_bothSidesRouteEventCount);
    trace.info(s_099fb6fc, m_eventLineCount);
    trace.info(s_099fb724, m_routeEventLineCount);
    trace.info(s_099fb74c, m_bothSidesEventLineCount);
    trace.info(s_099fb778, m_bothSidesRouteEventLineCount);
    trace.info(s_099fb7b0, m_eventStyleCount);
    trace.info(s_099fb7c4);
    trace.info(s_099fb7e4, m_cityCount);
    trace.info(s_099fb7fc);
    trace.info(s_099fb818, m_intermediateTargetCount);
    trace.info(s_099fb83c, m_topTargetCount);
    trace.info(s_099fb858, m_vcardTargetCount);
    trace.info(s_099fb870, m_alertPointCount);
    trace.info(s_099fb88c);
    trace.info(s_099fb8b0, m_eventLineCount);
}
