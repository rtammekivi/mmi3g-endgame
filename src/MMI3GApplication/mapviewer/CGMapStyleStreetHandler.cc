/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN23CGMapStyleStreetHandlerD1Ev=0x09268c00 _ZN16CGMapStyleStreetC1EP17CGMapPointContextPKcii=0x092698f4 _ZN14CGMapStyleTrailC1EP17CGMapPointContexti=0x09271238 _ZN21CGMapStyleStreetRulesD1Ev=0x092693d0 strcpy=0x08048cd0 strcat=0x0804a8ec sprintf=0x0804bf58 memset=0x0804b7cc _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN14CGMapStylePath7setHashEij=0x08d1c288 _ZN15CGMapStyleTrailC1EP17CGMapPointContexti=0x09271238 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 */
#include "CGMapStyleStreetHandler.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStyle __asm__("d_09d83c44");
extern const char *const streetStyleNames[] __asm__("d_09a5f14c");
extern const char s_CGMapStyleStreetHandler_cpp[] __asm__("s_099fad64");
extern const char s_IPD[] __asm__("s_099fad80");
extern const char s_line[] __asm__("s_099fad84");
extern const char s_rendering[] __asm__("s_099fad8c");
extern const char s_rules[] __asm__("s_099fad98");
extern const char s_lineD[] __asm__("s_099fada0");
extern const char s_trail[] __asm__("s_099fada8");
extern const char s_trailI[] __asm__("s_099fadb0");

int hashName(const char *name, int length) __asm__("FUN_08d1dd98");
extern "C" char *strcpy(char *target, const char *source);
extern "C" char *strcat(char *target, const char *source);
extern "C" int sprintf(char *target, const char *format, ...);
extern "C" void *memset(void *target, int value, unsigned size);
void operator delete(void *memory) throw();
void *operator new[](unsigned size) throw();

enum { Path_Object = 3, Path_Name = 5, Path_Property = 6 };

CGMapStyleStreetHandler::~CGMapStyleStreetHandler()
{
    unsigned i = 0;
    if (m_styles) {
        for (i = 0; i < m_styleCount; i++)
            m_styles[i].~CGMapStyleStreet();
        operator delete(m_styles);
    }
    if (m_ipdStyles) {
        for (i = 0; i < m_ipdStyleCount; i++)
            m_ipdStyles[i].~CGMapStyleStreet();
        operator delete(m_ipdStyles);
    }
    if (m_ruleStyles) {
        for (i = 0; i < m_ruleStyleCount; i++)
            m_ruleStyles[i].~CGMapStyleStreet();
        operator delete(m_ruleStyles);
    }
    if (m_stylesOfRule)
        delete[] m_stylesOfRule;
}

void CGMapStyleStreetHandler::update(int isStyleChanged, int scale, bool isForced, int isDefault)
{
    unsigned i = 0;
    if (m_styles) {
        for (i = 0; i < m_styleCount; i++)
            m_styles[i].update(isStyleChanged, scale, isForced, isDefault);
    }
    if (m_ipdStyles) {
        for (i = 0; i < m_ipdStyleCount; i++)
            m_ipdStyles[i].update(isStyleChanged, scale, isForced, isDefault);
    }
    if (m_ruleStyles) {
        for (i = 0; i < m_ruleStyleCount; i++)
            m_ruleStyles[i].update(isStyleChanged, scale, isForced, isDefault);
    }
    if (m_trails) {
        for (i = 0; i < m_trailCount; i++)
            m_trails[i].update(isStyleChanged, scale, isForced, isDefault);
    }
}

CGMapStyleStreet *CGMapStyleStreetHandler::style(const SGMapStreet *const street)
{
    CHBTrace trace(&traceStyle);
    if (!m_styles)
        hbAssertFailed(267, s_CGMapStyleStreetHandler_cpp);
    CGMapStyleStreet *result;
    int row;
    int index = 63;
    if (m_ipdStyles && m_hasIPDStyles == 1 && (street->m_flags & SGMapStreet::FlagIPD)) {
        if (street->m_type == SGMapStreet::TypeStreet)
            index = street->m_class;
        row = index < m_ipdStyleCount ? index : DefaultClass;
        if (m_ipdStyles[row].isDefined() == 1)
            return &m_ipdStyles[row];
    }
    if (street->m_type == SGMapStreet::TypeRoute) {
        index = street->m_class >> 2;
        if (((m_ruleStyles != 0) & (index <= 7)) != 0) {
            result = m_rules.find(street, 0);
            if (result)
                return result;
        }
    }
    if (street->m_type == SGMapStreet::TypeStreet)
        index = street->m_class;
    row = index;
    if (index >= m_styleCount)
        row = DefaultClass;
    result = &m_styles[row];
    return result;
}

CGMapStyleTrail *CGMapStyleStreetHandler::trail(int index)
{
    CGMapStyleTrail *trail = 0;
    if (((m_trails != 0) & (index >= 0)) != 0 && index < (int)m_trailCount)
        trail = &m_trails[index];
    return trail;
}

int CGMapStyleStreetHandler::enableLine(int type, int index, int isEnabled)
{
    int isChanged = 0;
    switch (type) {
    case Type_Street:
        if (index >= 0 && index < (int)m_styleCount && m_styles)
            isChanged = m_styles[index].enableLine(isEnabled);
        break;
    case Type_Trail:
        if (m_trails && m_styleCount && index < (int)m_trailCount)
            isChanged = m_trails[index].enableLine(isEnabled);
        break;
    case Type_IPD:
        if (index >= 0 && index < (int)m_ipdStyleCount && m_ipdStyles)
            isChanged = m_ipdStyles[index].enableLine(isEnabled);
        break;
    }
    return isChanged;
}

int CGMapStyleStreetHandler::hasIPDStyles()
{
    char name[52];
    int hasStyles = 0;
    const SGMapStyleTracesEntry *entries = 0;
    unsigned count = StyleCount;
    for (unsigned i = 0; i < count; i++) {
        strcpy(name, streetStyleNames[i]);
        strcat(name, s_IPD);
        m_context->m_path.set(s_line, Path_Object);
        m_context->m_path.setHash(hashName(name, -1), Path_Name);
        m_context->m_path.set(s_rendering, Path_Property);
        if (m_context->m_properties.traces(m_context->m_path, &entries) && entries) {
            hasStyles = 1;
            break;
        }
    }
    return hasStyles;
}

void CGMapStyleStreetHandler::load()
{
    unsigned i = 0;
    char name[32];
    char ipdName[52];
    const SGMapStreetRule *rules;
    const unsigned *data;
    unsigned size;
    m_context->m_path.set(s_line, Path_Object);
    m_context->m_path.set(s_rules, Path_Property);
    rules = 0;
    unsigned ruleCount = m_context->m_properties.streetRules(m_context->m_path, &rules);
    if (rules) {
        unsigned maximum = 0;
        for (i = 0; i < ruleCount; i++) {
            if (rules[i].m_style > maximum)
                maximum = rules[i].m_style;
        }
        m_ruleStyles = static_cast<CGMapStyleStreet *>(operator new((maximum + 1) * sizeof(CGMapStyleStreet)));
        m_stylesOfRule = new CGMapStyleStreet *[maximum + 1];
        memset(m_stylesOfRule, 0, (maximum + 1) * sizeof(CGMapStyleStreet *));
        if (m_ruleStyles) {
            m_ruleStyleCount = maximum + 1;
            for (i = 0; i < m_ruleStyleCount; i++) {
                sprintf(name, s_lineD, i);
                new (&m_ruleStyles[i]) CGMapStyleStreet(m_context, name, i, 0);
                m_ruleStyles[i].setRule(rules[i].m_value);
                m_stylesOfRule[i] = &m_ruleStyles[i];
            }
        }
    }
    m_styleCount = StyleCount;
    m_styles = static_cast<CGMapStyleStreet *>(operator new(StyleCount * sizeof(CGMapStyleStreet)));
    if (m_styles) {
        for (i = 0; i < m_styleCount; i++)
            new (&m_styles[i]) CGMapStyleStreet(m_context, streetStyleNames[i], i, 0);
    }
    m_hasIPDStyles = hasIPDStyles();
    if (m_hasIPDStyles == 1) {
        m_ipdStyleCount = StyleCount;
        m_ipdStyles = static_cast<CGMapStyleStreet *>(operator new(StyleCount * sizeof(CGMapStyleStreet)));
        if (m_ipdStyles) {
            for (i = 0; i < m_ipdStyleCount; i++) {
                strcpy(ipdName, streetStyleNames[i]);
                strcat(ipdName, s_IPD);
                new (&m_ipdStyles[i]) CGMapStyleStreet(m_context, ipdName, i, 1);
            }
        }
    }
    m_rules.setClassCount(CGMapStyleStreetRules::ClassCount);
    m_rules.add(rules, ruleCount, m_stylesOfRule);
    size = 0;
    m_context->m_path.set(s_trail, Path_Object);
    m_context->m_path.set(s_rendering, Path_Property);
    for (;;) {
        sprintf(name, s_trailI, m_trailCount);
        m_context->m_path.set(name, Path_Name);
        if (!m_context->m_properties.data(m_context->m_path, &data, &size))
            break;
        m_trailCount++;
    }
    if (m_trailCount) {
        m_trails = static_cast<CGMapStyleTrail *>(operator new(m_trailCount * sizeof(CGMapStyleTrail)));
        if (m_trails) {
            for (i = 0; i < m_trailCount; i++)
                new (&m_trails[i]) CGMapStyleTrail(m_context, i);
        } else {
            m_trailCount = 0;
        }
    }
}
