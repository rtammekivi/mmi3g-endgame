/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties4flagERK14CGMapStylePathPi=0x08d1db64 _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZNK7CHBListIP8CGPRFontEixEi=0x08d045fc _ZN13CGNameOutlineC1Ev=0x08cfc1a0 _ZNK20CGHighwaySignStyleDB11fittingSignERK9CHBStringPK13CGHighwaySignj=0x08d04630 _ZN20CGHighwaySignStyleDB9smallSignEiRK9CHBStringS2_PPK7CGImagePvPj=0x08d04740 _ZNK20CGHighwaySignStyleDB9isIgnoredEi=0x08d0450c */
#include "CGHighwaySignStyleDB.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern "C" void *memset(void *data, int value, unsigned size);
extern const char s_0982e624[] __asm__("s_0982e624");
extern const char s_0982e640[] __asm__("s_0982e640");
extern const char s_0982e680[] __asm__("s_0982e680");
extern const char s_0982e6c0[] __asm__("s_0982e6c0");
extern const char s_0982e6d0[] __asm__("s_0982e6d0");
extern const char s_0982e6dc[] __asm__("s_0982e6dc");
extern const char s_0982e70c[] __asm__("s_0982e70c");
extern const char emptyName[] __asm__("d_0982e698");
extern const CHBTraceInfo traceSmallSign __asm__("d_09d0c864");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <> CGPRFont *const &CHBList<CGPRFont *>::operator[](int i) const;

class CGNameOutline {
public:
    CGNameOutline();
    void setFont(CGPRFont *font) __asm__("FUN_08cfb654");
    void measure(const CHBString &text, CScreenRect *area, int flags) __asm__("FUN_08cfc1ec");

private:
    int m_0[10];
};

int CGHighwaySignStyleDB::fittingSign(const CHBString &text, const CGHighwaySign *signs, unsigned count) const
{
    int fitting = -1;
    if (signs && text.length()) {
        unsigned fontIndex = -1;
        unsigned i = 0;
        CScreenRect area(CScreenPoint(0, 0), CScreenSize(0, 0));
        CGNameOutline outline;
        CGPRFont *font = 0;
        for (; i < count && signs[i].m_imageName; i++) {
            if (signs[i].m_font != fontIndex) {
                fontIndex = signs[i].m_font;
                if (fontIndex >= (unsigned)m_fonts.count())
                    hbAssertFailed(394, s_0982e624);
                int index = (unsigned char)fontIndex;
                if (index >= m_fonts.count())
                    index = 0;
                font = m_fonts[index];
                if (!font)
                    continue;
                outline.setFont(font);
                outline.measure(text, &area, 0);
            }
            if (font && area.size().width() <= signs[i].m_textWidth) {
                fitting = i;
                break;
            }
        }
    }
    return fitting;
}

const CGHighwaySign *CGHighwaySignStyleDB::smallSign(int type, const CHBString &text, const CHBString &shortText,
                                                     const CGImage **const image, void *context,
                                                     unsigned *const options)
{
    CHBTrace trace(&traceSmallSign);
    trace.info(s_0982e640, type, text.c_str());
    const CGHighwaySign *sign = 0;
    *image = 0;
    *options = 0;
    if (isIgnored(type))
        return sign;
    int hasOptions = 0;
    unsigned count = 0;
    m_path.set(s_0982e680, 4);
    m_properties.flag(m_path, &hasOptions);
    char name[40];
    name[0] = emptyName[0];
    memset(name + 1, 0, sizeof(name) - 1);
    sprintf(name, s_0982e6c0, type);
    m_path.set(name, 4);
    if (hasOptions) {
        const unsigned *data = 0;
        unsigned size = 0;
        if (m_properties.data(m_path, &data, &size) && data && size) {
            count = (size * 4 - 4) / sizeof(CGHighwaySign);
            sign = (const CGHighwaySign *)(data + 1);
            *options = data[0];
        } else {
            sprintf(name, s_0982e6d0);
            m_path.set(name, 4);
            if (m_properties.data(m_path, &data, &size) && data && size) {
                count = (size * 4 - 4) / sizeof(CGHighwaySign);
                sign = (const CGHighwaySign *)(data + 1);
                *options = data[0];
            }
        }
    } else {
        count = m_properties.signVariants(m_path, &sign);
        if (!count) {
            sprintf(name, s_0982e6d0);
            m_path.set(name, 4);
            count = m_properties.signVariants(m_path, &sign);
            trace.info(s_0982e6dc);
        }
    }
    if (count > 1 && sign) {
        int fitting = fittingSign(*options & 1 ? shortText : text, sign, count);
        if (fitting >= 0)
            sign += fitting;
        else
            sign += count - 1;
    }
    if (!count && m_streetSigns) {
        for (unsigned i = 0; i < m_streetSignCount; i++) {
            if (!sign && !m_streetSigns[i].m_lastType)
                sign = &m_streetSigns[i].m_sign;
            if (type >= m_streetSigns[i].m_firstType && type <= m_streetSigns[i].m_lastType) {
                sign = &m_streetSigns[i].m_sign;
                break;
            }
        }
    }
    if (sign)
        *image = loadStyleImage(&m_archive->m_path, sign->m_imageName, context, &m_archive->m_properties);
    trace.info(s_0982e70c, sign);
    return sign;
}
