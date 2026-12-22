/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGHighwaySignStyleDB8exitSignEjiPPK7CGImagePv=0x08d0441c _ZNK20CGHighwaySignStyleDB9isIgnoredEi=0x08d0450c _ZNK20CGHighwaySignStyleDB7bigSignEjPPK7CGImagePv=0x08d04544 _ZN7CHBListIP8CGPRFontE6insertEiiPKS1_=0x08d04a60 _ZNK20CGMapStyleProperties4fontERK14CGMapStylePathP14CGMapStyleFont=0x08d1d238 _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#include "CGHighwaySignStyleDB.h"
#include "CHBTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern const char s_0982e748[] __asm__("s_0982e748");
extern const char s_0982e750[] __asm__("s_0982e750");
extern const char s_0982e754[] __asm__("s_0982e754");
extern const char s_0982e758[] __asm__("s_0982e758");
extern const char s_0982e760[] __asm__("s_0982e760");
extern const char s_0982e76c[] __asm__("s_0982e76c");
extern const char s_0982e778[] __asm__("s_0982e778");
extern const char s_0982e784[] __asm__("s_0982e784");
extern const char s_0982e790[] __asm__("s_0982e790");
extern const char s_0982e7a0[] __asm__("s_0982e7a0");
extern const char s_0982e7bc[] __asm__("s_0982e7bc");
extern const char s_0982e7e4[] __asm__("s_0982e7e4");
extern const char s_0982e7fc[] __asm__("s_0982e7fc");
extern const char s_0982e810[] __asm__("s_0982e810");
extern const char s_0982e824[] __asm__("s_0982e824");
extern const char s_0982e838[] __asm__("s_0982e838");
extern const char s_0982e848[] __asm__("s_0982e848");
extern const char s_0982e854[] __asm__("s_0982e854");
extern const char s_0982e870[] __asm__("s_0982e870");
extern const char s_0982e5f4[] __asm__("s_0982e5f4");
extern const CHBTraceInfo traceBigSign __asm__("d_09d0c858");

template <> void CHBList<CGPRFont *>::insert(int index, int n, CGPRFont *const *values);

CGPRFont *createFont(const char *name, unsigned short size, int isBold, int isItalic) __asm__("FUN_08cfd888");

const CGHighwaySign *CGHighwaySignStyleDB::exitSign(unsigned type, int side, const CGImage **image,
                                                    void *context) const
{
    const CGHighwaySign *sign = 0;
    *image = 0;
    if (m_exitSigns) {
        for (unsigned i = 0; i < m_exitSignCount; i++) {
            if (!sign && !m_exitSigns[i].m_lastType)
                sign = side == RightSide ? &m_exitSigns[i].m_right : &m_exitSigns[i].m_left;
            if (type >= m_exitSigns[i].m_firstType && type <= m_exitSigns[i].m_lastType) {
                sign = side == RightSide ? &m_exitSigns[i].m_right : &m_exitSigns[i].m_left;
                break;
            }
        }
        if (sign)
            *image = loadStyleImage(&m_archive->m_path, sign->m_imageName, context, &m_archive->m_properties);
    }
    return sign;
}

int CGHighwaySignStyleDB::isIgnored(int type) const
{
    const int *types = m_ignoredTypes;
    if (types) {
        while (*types) {
            if (type == *types)
                return 1;
            types++;
        }
    }
    return 0;
}

const CGHighwayBigSign *CGHighwaySignStyleDB::bigSign(unsigned type, const CGImage **image, void *context) const
{
    CHBTrace trace(&traceBigSign);
    trace.info(s_0982e5f4, type);
    const CGHighwayBigSign *sign = 0;
    *image = 0;
    if (m_bigSigns) {
        for (unsigned i = 0; i < m_bigSignCount; i++) {
            if (!sign && !m_bigSigns[i].m_lastType)
                sign = &m_bigSigns[i];
            if (type >= m_bigSigns[i].m_firstType && type <= m_bigSigns[i].m_lastType) {
                sign = &m_bigSigns[i];
                break;
            }
        }
        if (sign)
            *image = loadStyleImage(&m_archive->m_path, sign->m_sign.m_imageName, context,
                                    &m_archive->m_properties);
    }
    return sign;
}

static inline void append(CHBList<CGPRFont *> &fonts, CGPRFont *const &font)
{
    fonts.insert(fonts.count(), 1, &font);
}

void CGHighwaySignStyleDB::load()
{
    for (int i = 0; i < 50; i++) {
        char name[12];
        sprintf(name, s_0982e748, i);
        m_path.set(name, 4);
        CGMapStyleFont style;
        if (!m_properties.font(m_path, &style))
            break;
        append(m_fonts, createFont(style.m_name, style.m_size, style.m_isBold, style.m_isItalic));
    }
    m_path.set(s_0982e750, 1);
    m_path.set(m_isDay ? s_0982e754 : s_0982e758, 2);
    m_path.set(s_0982e760, 4);
    m_bigSigns = 0;
    m_bigSignCount = m_properties.bigSigns(m_path, &m_bigSigns);
    m_path.set(s_0982e76c, 4);
    m_exitSigns = 0;
    m_exitSignCount = m_properties.exitSigns(m_path, &m_exitSigns);
    m_path.set(s_0982e778, 4);
    m_streetSigns = 0;
    m_streetSignCount = m_properties.streetSigns(m_path, &m_streetSigns);
    m_path.set(s_0982e784, 4);
    m_smallArrow = 0;
    unsigned size = 0;
    if (m_properties.data(m_path, &m_smallArrow, &size) && size != 3)
        m_smallArrow = 0;
    m_verticalLine = 0;
    m_path.set(s_0982e790, 4);
    m_properties.number(m_path, &m_verticalLine);
    m_lineSpace = 1;
    m_path.set(s_0982e7a0, 4);
    m_properties.number(m_path, &m_lineSpace);
    m_arrowSpace = m_lineSpace;
    m_path.set(s_0982e7bc, 4);
    m_properties.number(m_path, &m_arrowSpace);
    m_highArrow = 0;
    m_path.set(s_0982e7e4, 4);
    m_properties.number(m_path, &m_highArrow);
    m_arrowColumnSpace = 2;
    m_path.set(s_0982e7fc, 4);
    m_properties.number(m_path, &m_arrowColumnSpace);
    m_arrowSignSpace = 2;
    m_path.set(s_0982e810, 4);
    m_properties.number(m_path, &m_arrowSignSpace);
    m_signArea = CScreenRect(CScreenPoint(0, 0), CScreenSize(0xffff, 0xffff));
    const CScreenRect *area = 0;
    m_path.set(s_0982e824, 4);
    if (m_properties.screenArea(m_path, &area) && area)
        m_signArea = *area;
    m_path.set(s_0982e838, 4);
    m_properties.data(m_path, (const unsigned **)&m_ignoredTypes, &size);
    m_path.set(s_0982e848, 4);
    m_properties.number(m_path, &m_lineHeight);
    m_path.set(s_0982e854, 4);
    m_properties.number(m_path, &m_exitSignBottom);
    m_minimumWidth = 0;
    m_path.set(s_0982e870, 4);
    m_properties.width(m_path, &m_minimumWidth);
}

int CGHighwaySignStyleDB::setNight(int flags, int mask)
{
    int isChanged = 0;
    int isDay = m_isDay;
    if (mask & 1)
        isDay = flags & 1;
    if (isDay != m_isDay) {
        m_isDay = isDay;
        load();
        isChanged = 1;
    }
    return isChanged;
}
