/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c memset=0x0804b7cc _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZN20CGMapStyleStreetSignC1EP17CGMapStyleContexttPPK16SGMapStyleShadow=0x0927b0a4 _ZN20CGMapStyleStreetSignD1Ev=0x0927b10c _ZN27CGMapStyleStreetSignHandlerC1EP17CGMapStyleContext=0x09271bdc _ZN27CGMapStyleStreetSignHandlerD1Ev=0x09271c10 */
#include "CGMapStyleStreetSignHandler.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceSignHandler __asm__("d_09d85670");
extern const CHBTraceInfo traceSignLookup __asm__("d_09d85664");
extern const char s_099fc31c[] __asm__("s_099fc31c");
extern const char s_099fc324[] __asm__("s_099fc324");
extern const char s_099fc330[] __asm__("s_099fc330");
extern const char s_099fc350[] __asm__("s_099fc350");
extern const char s_099fc378[] __asm__("s_099fc378");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *memset(void *target, int value, unsigned size);

CGMapStyleStreetSignHandler::CGMapStyleStreetSignHandler(CGMapStyleContext *context)
    : m_context(context), m_signs(0), m_count(0), m_indexOfType(0), m_firstType(0), m_lastType(0),
      m_scale((unsigned)-1), m_shadowRanges(0), m_shadowRangeCount(0), m_shadow(0), m_defaultSign(context, 0, 0)
{
}

CGMapStyleStreetSignHandler::~CGMapStyleStreetSignHandler()
{
    unsigned i = 0;
    if (m_signs) {
        for (; i < m_count; i++)
            m_signs[i].~CGMapStyleStreetSign();
        operator delete(m_signs);
    }
    delete[] m_indexOfType;
}

void CGMapStyleStreetSignHandler::loadSigns()
{
    CHBTrace trace(&traceSignHandler);
    unsigned i = 0;
    m_context->m_path.set(s_099fc31c, 3);
    m_context->m_path.set(s_099fc324, 6);
    const unsigned *types;
    m_count = 0;
    types = 0;
    if (m_context->m_properties.data(m_context->m_path, &types, &m_count) && m_count && types) {
        if (types[0] != 0)
            hbAssertFailed(75, s_099fc330);
        m_firstType = types[0];
        m_lastType = types[m_count - 1];
        m_indexOfType = new unsigned[m_lastType - m_firstType + 1];
        m_signs = (CGMapStyleStreetSign *)operator new(m_count * sizeof(CGMapStyleStreetSign));
        if (m_indexOfType && m_signs) {
            memset(m_indexOfType, 0, (m_lastType - m_firstType) * sizeof(unsigned) + sizeof(unsigned));
            for (; i < m_count; i++) {
                m_indexOfType[types[i]] = i;
                new (&m_signs[i]) CGMapStyleStreetSign(m_context, types[i], &m_shadow);
            }
        }
    } else {
        trace.warning(s_099fc350);
    }
}

CGMapStyleStreetSign &CGMapStyleStreetSignHandler::sign(unsigned type)
{
    CHBTrace trace(&traceSignLookup);
    if (m_signs && m_indexOfType) {
        unsigned usable = usableType(type);
        if (usable <= m_lastType)
            return m_signs[m_indexOfType[usable]];
    }
    return m_defaultSign;
}

void CGMapStyleStreetSignHandler::updateShadow(int isStyleChanged)
{
    int i = 0;
    if (isStyleChanged == 1) {
        m_context->m_path.set(s_099fc31c, 3);
        m_context->m_path.set(s_099fc378, 6);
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
