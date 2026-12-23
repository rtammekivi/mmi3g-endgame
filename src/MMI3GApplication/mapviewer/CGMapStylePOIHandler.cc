/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c memset=0x0804b7cc sprintf=0x0804bf58 strlen=0x0804cc08 strncpy=0x0804b1ac fprintf=0x0804a7f0 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZN13CGMapStylePOIC1EP17CGMapPointContexttPPK16SGMapStyleShadowi=0x0927a370 _ZN13CGMapStylePOIC1EP17CGMapPointContextttPPK16SGMapStyleShadowi=0x0927a3e8 _ZN13CGMapStylePOID1Ev=0x0927a460 _ZTV20CGMapStylePOIHandler=0x099fc548 _ZN20CGMapStylePOIHandlerC1EP17CGMapPointContext=0x09272828 _ZN20CGMapStylePOIHandlerD1Ev=0x092728a0 _ZN20CGMapStylePOIHandlerD0Ev=0x09272938 */
#include "CGMapStylePOIHandler.h"
#include "CHBTrace.h"

struct FILE;
extern FILE standardError __asm__("d_09a61720");
extern const CHBTraceInfo traceSubTypes __asm__("d_09d85694");
extern const CHBTraceInfo traceTypeRange __asm__("d_09d856a0");
extern const CHBTraceInfo traceFind __asm__("d_09d856ac");
extern const CHBTraceInfo traceDump __asm__("d_09d856b8");
extern const char s_099fc558[] __asm__("s_099fc558");
extern const char s_099fc55c[] __asm__("s_099fc55c");
extern const char s_099fc56c[] __asm__("s_099fc56c");
extern const char s_099fc59c[] __asm__("s_099fc59c");
extern const char s_099fc5bc[] __asm__("s_099fc5bc");
extern const char s_099fc5c8[] __asm__("s_099fc5c8");
extern const char s_099fc5e4[] __asm__("s_099fc5e4");
extern const char s_099fc5f0[] __asm__("s_099fc5f0");
extern const char s_099fc600[] __asm__("s_099fc600");
extern const char s_099fc60c[] __asm__("s_099fc60c");
extern const char s_099fc618[] __asm__("s_099fc618");
extern const char s_099fc628[] __asm__("s_099fc628");
extern const char s_099fc64c[] __asm__("s_099fc64c");
extern const char s_099fc654[] __asm__("s_099fc654");
extern const char s_099fc658[] __asm__("s_099fc658");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" {
void *memset(void *target, int value, unsigned size);
unsigned strlen(const char *text);
char *strncpy(char *target, const char *source, unsigned size);
int sprintf(char *target, const char *format, ...);
int fprintf(FILE *file, const char *format, ...);
}

CGMapStylePOIHandler::CGMapStylePOIHandler(CGMapPointContext *context)
    : m_context(context), m_stylesOfSubType(0), m_stylesOfType(0), m_defaultStyle(0),
      m_tunnelStyle(context, CGMapStylePOI::TypeTunnel, &m_shadow, 0), m_styles(0), m_stylesOfGdbType(0),
      m_gdbStyles(0), m_count(0), m_gdbCount(0), m_maxType(0), m_minType((unsigned)-1), m_minGdbType((unsigned)-1),
      m_maxSubType(0), m_scale((unsigned)-1), m_shadowRanges(0), m_shadowRangeCount(0), m_shadow(0),
      m_mode(ModeNone), m_hoppingSpeed(15), m_order(1)
{
}

CGMapStylePOIHandler::~CGMapStylePOIHandler()
{
    unsigned i = 0;
    if (m_styles) {
        for (; i < m_count; i++)
            m_styles[i].~CGMapStylePOI();
    }
    operator delete(m_styles);
    m_styles = 0;
    delete m_defaultStyle;
    m_defaultStyle = 0;
    delete[] m_stylesOfType;
    delete[] m_stylesOfSubType;
}

void CGMapStylePOIHandler::updateShadow(int isStyleChanged)
{
    int i = 0;
    if (isStyleChanged == 1) {
        m_context->m_path.set(s_099fc558, 3);
        m_context->m_path.set(s_099fc55c, 6);
        m_shadowRangeCount = m_context->shadowRanges(&m_shadowRanges);
    }
    if (m_scale != m_context->m_scale && m_shadowRanges) {
        for (; i < m_shadowRangeCount; i++) {
            const SGMapStyleShadowRange &range = m_shadowRanges[i];
            if (m_context->m_scale >= range.m_from && m_context->m_scale <= range.m_to) {
                m_shadow = &range.m_shadow;
                break;
            }
        }
        m_scale = m_context->m_scale;
    }
}

void CGMapStylePOIHandler::addTypes(const SGMapStylePOIType *types, int count)
{
    CHBTrace trace(&traceSubTypes);
    if (types) {
        for (int i = 0; i < count; i++) {
            if (types[i].m_type > m_maxType)
                m_maxType = types[i].m_type;
            if (types[i].m_type < m_minType)
                m_minType = types[i].m_type;
            if (types[i].m_subType > m_maxSubType)
                m_maxSubType = types[i].m_subType;
        }
    }
    trace.info(s_099fc56c, m_maxType, m_minType, m_maxSubType);
}

void CGMapStylePOIHandler::addTypeRange(const unsigned *types, int count, unsigned *minimum, unsigned *maximum)
{
    CHBTrace trace(&traceTypeRange);
    int hasMinimum = 0;
    int hasMaximum = 0;
    if (types) {
        for (int i = 0; i < count; i++) {
            if (types[i] > *maximum) {
                *maximum = types[i];
                hasMaximum = 1;
            }
            if (types[i] < *minimum) {
                *minimum = types[i];
                hasMinimum = 1;
            }
        }
    }
    if (!hasMaximum)
        *maximum = *minimum;
    if (!hasMinimum)
        *minimum = *maximum;
    trace.info(s_099fc59c, m_maxType, m_minType);
}

void CGMapStylePOIHandler::loadStyles()
{
    const unsigned *types = 0;
    unsigned count = 0;
    unsigned i = 0;
    unsigned size;
    m_context->m_path.set(s_099fc558, 3);
    m_context->m_path.set(s_099fc5bc, 6);
    if (m_context->m_properties.data(m_context->m_path, &types, &count) == 1 && count && types && m_mode == ModeNone) {
        m_mode = ModeTypes;
        m_count = count;
        addTypeRange(types, count, &m_minType, &m_maxType);
        size = m_maxType - m_minType + 1;
        if (m_styles)
            hbAssertFailed(102, s_099fc5c8);
        if (m_stylesOfType)
            hbAssertFailed(103, s_099fc5c8);
        m_styles = (CGMapStylePOI *)CGMapStylePOI::operator new(m_count * sizeof(CGMapStylePOI));
        unsigned bytes = size * sizeof(CGMapStylePOI *);
        m_stylesOfType = (CGMapStylePOI **)operator new[](bytes);
        memset(m_stylesOfType, 0, bytes);
        if (m_styles && m_stylesOfType) {
            for (; i < m_count; i++) {
                unsigned index = types[i] - m_minType;
                m_stylesOfType[index] = &m_styles[i];
                ::new (&m_styles[i]) CGMapStylePOI(m_context, index, 1, &m_shadow, 0);
            }
        }
        m_defaultStyle = new CGMapStylePOI(m_context, CGMapStylePOI::TypeDefault, &m_shadow, 0);
    }
    m_context->m_path.set(s_099fc5e4, 6);
    if (m_context->m_properties.data(m_context->m_path, &types, &count) == 1 && count && types && m_mode == ModeNone) {
        const SGMapStylePOIType *pairs = (const SGMapStylePOIType *)types;
        m_mode = ModeSubTypes;
        m_count = count / 2;
        addTypes(pairs, m_count);
        size = m_maxType - m_minType + 1;
        if (m_styles)
            hbAssertFailed(143, s_099fc5c8);
        if (m_stylesOfSubType)
            hbAssertFailed(144, s_099fc5c8);
        if (!m_styles)
            m_styles = (CGMapStylePOI *)CGMapStylePOI::operator new(m_count * sizeof(CGMapStylePOI));
        m_stylesOfSubType = new CGMapStylePOI **[size];
        for (i = 0; i < size; i++) {
            m_stylesOfSubType[i] = new CGMapStylePOI *[m_maxSubType + 1];
            memset(m_stylesOfSubType[i], 0, (m_maxSubType + 1) * sizeof(CGMapStylePOI *));
        }
        if (m_styles && m_stylesOfSubType) {
            for (i = 0; i < m_count; i++) {
                unsigned type = ((const SGMapStylePOIType *)types)[i].m_type;
                unsigned index = type - m_minType;
                unsigned subType = ((const SGMapStylePOIType *)types)[i].m_subType;
                ::new (&m_styles[i]) CGMapStylePOI(m_context, type, subType, &m_shadow, 0);
                m_stylesOfSubType[index][subType] = &m_styles[i];
            }
        }
    }
    m_context->m_path.set(s_099fc5f0, 6);
    int speed = 0;
    if (m_context->m_properties.number(m_context->m_path, &speed) == 1 && speed)
        m_hoppingSpeed = speed;
    m_context->m_path.set(s_099fc600, 6);
    int order = 0;
    if (m_context->m_properties.number(m_context->m_path, &order) == 1) {
        switch (order) {
        case 0:
            m_order = 0;
            break;
        case 1:
            m_order = 1;
            break;
        }
    }
    m_context->m_path.set(s_099fc60c, 6);
    if (m_context->m_properties.data(m_context->m_path, &types, &count) == 1 && count && types) {
        unsigned maximum = 0;
        m_gdbCount = count;
        addTypeRange(types, count, &m_minGdbType, &maximum);
        unsigned size = m_maxType - m_minType + 1;
        m_gdbStyles = (CGMapStylePOI *)CGMapStylePOI::operator new(m_gdbCount * sizeof(CGMapStylePOI));
        m_stylesOfGdbType = new CGMapStylePOI *[size];
        memset(m_stylesOfGdbType, 0, size * sizeof(CGMapStylePOI *));
        if (m_gdbStyles && m_stylesOfGdbType) {
            for (i = 0; i < m_gdbCount; i++) {
                m_stylesOfGdbType[types[i] - m_minGdbType] = &m_gdbStyles[i];
                ::new (&m_gdbStyles[i]) CGMapStylePOI(m_context, types[i], 0, &m_shadow, 1);
            }
        }
    }
    updateShadow(1);
}

CGMapStylePOI *CGMapStylePOIHandler::find(int id, unsigned subId)
{
    CGMapStylePOI *result = 0;
    CHBTrace trace(&traceFind);
    trace.info(s_099fc618, id, subId);
    int offset = id - m_minType;
    unsigned index = 0;
    if (offset >= 0)
        index = (unsigned short)offset;
    if (m_mode == ModeTypes && m_stylesOfType) {
        if (index < m_maxType - m_minType + 1)
            result = m_stylesOfType[id];
    } else if (m_mode == ModeSubTypes && m_stylesOfSubType) {
        if (index < m_maxType - m_minType + 1) {
            if (subId <= m_maxSubType && m_stylesOfSubType[index][subId])
                result = m_stylesOfSubType[index][subId];
            else
                result = m_stylesOfSubType[index][0];
        }
    }
    if (!result && m_defaultStyle && m_defaultStyle->isVisible()) {
        trace.info(s_099fc628, id, subId);
        result = m_defaultStyle;
    }
    return result;
}

void CGMapStylePOIHandler::dumpTypes()
{
    CHBTrace trace(&traceDump);
    char line[500];
    char item[12];
    unsigned i = 0;
    unsigned j;
    int length = 0;
    if (m_mode == ModeTypes && m_stylesOfType) {
        for (; i < m_maxType - m_minType + 1; i++) {
            if (m_stylesOfType[i]) {
                sprintf(item, s_099fc64c, m_stylesOfType[i]->type());
                strncpy(&line[length], item, strlen(item));
                length += strlen(item);
            }
        }
        line[length] = 0;
        trace.info(s_099fc654, line);
        fprintf(&standardError, s_099fc654, line);
    } else if (m_mode == ModeSubTypes && m_stylesOfSubType) {
        for (i = 0; i < m_maxType - m_minType + 1; i++) {
            for (j = 0; j <= m_maxSubType; j++) {
                if (m_stylesOfSubType[i] && m_stylesOfSubType[i][j]) {
                    sprintf(item, s_099fc658, m_stylesOfSubType[i][j]->type(), m_stylesOfSubType[i][j]->subType());
                    strncpy(&line[length], item, strlen(item));
                    length += strlen(item);
                }
            }
            line[length] = 0;
            trace.info(s_099fc654, line);
            fprintf(&standardError, s_099fc654, line);
            length = 0;
        }
    }
}

CGMapStylePOI *CGMapStylePOIHandler::findGdbStyle(int type)
{
    CGMapStylePOI *result = 0;
    int index = type - m_minGdbType;
    if (m_stylesOfGdbType) {
        if ((index < m_gdbCount) & (index >= 0))
            result = m_stylesOfGdbType[index];
    }
    return result;
}
