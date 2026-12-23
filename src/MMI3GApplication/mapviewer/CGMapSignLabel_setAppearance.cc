/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSignPostParser.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceSetAppearance __asm__("d_09d0f2f0");
extern const char s_signPost[] __asm__("s_09839150");
extern const char s_signPostPair[] __asm__("s_0983915c");

enum { TRACE_INFO = 8 };

void readSignTexts(const CGSignPostParser &parser, int *amount, CHBString *signs, CHBString *exits, int *exitAmount,
                   unsigned short *kinds, CHBString *exitTexts, CHBString *signTexts, CHBString *texts, CHBString *details,
                   CHBString *name, short *exitKind, int hasIcon, int hasIconText) __asm__("FUN_08d4ffc0");

class CGMapSignLabel {
public:
    void setAppearance(const CGSignPostPairList &pairs, int hasIcon, int hasIconText) __asm__("FUN_08d50800");

private:
    enum { LINES = 3 };

    void *m_vtable;
    CHBString m_streetName;
    CHBString m_exitName;
    CHBString m_signs[LINES];
    int m_signAmount;
    CHBString m_1c;
    CHBString m_20;
    CHBString m_24[LINES];
    CHBString m_30[LINES];
    CHBString m_3c[LINES];
    CHBString m_48[LINES];
    unsigned short m_54[LINES];
    int m_exitAmount;
    short m_60;
    int m_64[9];
    int m_style;
    CGSignPostParser m_parser;
};

void CGMapSignLabel::setAppearance(const CGSignPostPairList &pairs, int hasIcon, int hasIconText)
{
    CHBTrace trace(&traceSetAppearance);
    m_parser.parse(pairs);
    if (trace.isEnabled(TRACE_INFO)) {
        trace.info(s_signPost, pairs.count());
        for (int i = 0; i < pairs.count(); i++)
            trace.info(s_signPostPair, i, pairs[i].m_type, pairs[i].m_text.c_str());
    }
    m_signAmount = LINES;
    m_exitAmount = LINES;
    readSignTexts(m_parser, &m_signAmount, m_signs, &m_20, &m_exitAmount, m_54, m_24, m_30, m_3c, m_48, &m_1c, &m_60, hasIcon,
                  hasIconText);
}
