/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CVCardParserC1EP7CHBListIP17CAddressbookEntryEPKS0_IyE=0x088a652c _ZN15CAddressbookUrlC1Ev=0x085c0080 _ZN16CAddressbookNameC1Ev=0x085bf8a4 */

#include "CHBTrace.h"
#include "CVCardParser.h"

extern const CHBTraceInfo traceVCardParser __asm__("d_09d002a0");
extern const char interfaceVersion[] __asm__("s_09691774");
extern const char getInterfaceFailedText[] __asm__("s_0969177c");
extern const char initFailedText[] __asm__("s_0969179c");
extern const CHBTraceInfo traceVCardProperty __asm__("d_09d00264");
extern const char propertyText[] __asm__("s_096917d8");
extern const char dataListText[] __asm__("s_09691814");
extern const char unknownParamText[] __asm__("s_09691860");
extern const char paramText[] __asm__("s_0969187c");
extern const CHBTraceInfo traceVCardToString __asm__("d_09d00270");

CVCardParser::CVCardParser(CHBList<CAddressbookEntry *> *entries, const CHBList<unsigned long long> *hashcodes)
    : m_entries(entries), m_hashcodes(const_cast<CHBList<unsigned long long> *>(hashcodes)), m_maxEntries(0),
      m_entry(0), m_status(0), m_handle(0), m_phoneCount(0), m_incomplete(0)
{
    CHBTrace trace(&traceVCardParser);
    int available;
    m_interface = getPdiParserInterface(interfaceVersion, &available);
    if (!available) {
        trace.error(getInterfaceFailedText);
    } else {
        int result = m_interface.init(this, propertyReceived, m_buffer, 3, 2, &m_handle);
        if (result)
            trace.error(initFailedText, result);
    }
}

bool CVCardParser::hasParam(const char *name, const CVCardProperty &property)
{
    for (unsigned i = 0; i < MAX_PARAMS; i++) {
        if (property.m_params->m_values[i] == PARAM_END)
            break;
        const char *text;
        if (m_interface.paramName(property.m_params->m_values[i], &text) == 0 && hbCompare(text, name) == 0)
            return true;
    }
    return false;
}

void CVCardParser::traceProperty(const char *name, const CVCardProperty &property)
{
    CHBTrace trace(&traceVCardProperty);
    trace.info(propertyText, name, property.m_startFlag, property.m_charset, property.m_encoding);
    unsigned i;
    for (i = 0; i < property.m_data->m_count; i++)
        trace.info(dataListText, i, property.m_data->m_items[i].m_subType,
                   property.m_data->m_items[i].m_complete, property.m_data->m_items[i].m_size,
                   property.m_data->m_items[i].m_value);
    for (i = 0; i < MAX_PARAMS; i++) {
        if (property.m_params->m_values[i] == PARAM_END)
            break;
        const char *text;
        if (m_interface.paramName(property.m_params->m_values[i], &text))
            trace.info(unknownParamText, property.m_params->m_values[i]);
        else
            trace.info(paramText, text);
    }
}

CHBString CVCardParser::toString(const char *value, int charset)
{
    CHBTrace trace(&traceVCardToString);
    return CHBString(value);
}
