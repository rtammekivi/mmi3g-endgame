/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN16CAddressbookNaviC1Ev=0x085bfd98 _ZN16CAddressbookNaviD1Ev=0x085bfd48 _ZN14CNaviContainerC1Ev=0x085cfef0 _ZN14CNaviContainerD1Ev=0x0855e270 _Znwj=0x0807e738 _ZN17CAddressbookEntryC1Ev=0x085bf2b0 _ZN7CHBListIP17CAddressbookEntryE6appendERKS1_=0x088a8780 _ZN7CHBListIyE6appendERKy=0x083fb8d8 atexit=0x0804bfac __tcf_0=0x088a6710 _ZGVZN12CVCardParser14handlePropertyEPK14CVCardPropertyE12naviLocation=0x09d002ac _ZZN12CVCardParser14handlePropertyEPK14CVCardPropertyE12naviLocation=0x09d002b4 */

#include "CHBTrace.h"
#include "CVCardParser.h"
#include "vCardText.h"

extern const CHBTraceInfo traceReadNaviLocation __asm__("d_09d0027c");
extern const char invalidLocationText[] __asm__("s_09691b90");
extern const char unknownTypeText[] __asm__("s_09691bb8");
extern const CHBTraceInfo traceHandleProperty __asm__("d_09d00288");
extern const char beginName[] __asm__("s_09691bec");
extern const char endName[] __asm__("s_09691bf4");
extern const char unexpectedPropertyText[] __asm__("s_09691bf8");
extern const char nameName[] __asm__("s_09691c14");
extern const char formattedNameName[] __asm__("s_09691c1c");
extern const char soundName[] __asm__("s_09691c24");
extern const char irmcNameText[] __asm__("s_09691c2c");
extern const char organizationName[] __asm__("s_09691c38");
extern const char titleName[] __asm__("s_09691c3c");
extern const char emailName[] __asm__("s_09691c44");
extern const char urlName[] __asm__("s_09691c4c");
extern const char addressName[] __asm__("s_09691c50");
extern const char phoneName[] __asm__("s_09691c54");
extern const char naviLocationName[] __asm__("s_09691c58");
extern const char dataCompleteText[] __asm__("s_09691c7c");
extern const char completeText[] __asm__("s_09691c74");
extern const char incompleteText[] __asm__("s_09691c78");

template <> void CHBList<CAddressbookEntry *>::append(CAddressbookEntry *const &entry);
template <> void CHBList<unsigned long long>::append(const unsigned long long &hashcode);

extern const CHBString emptyString __asm__("d_09a6b4c0");

int find(const CHBList<unsigned long long> &hashcodes, const unsigned long long &hashcode) __asm__("FUN_087b96b4");
void updateDescription(CAddressbookEntry &entry) __asm__("FUN_0887d2c4");
unsigned long long hashcodeOf(const CAddressbookEntry &entry) __asm__("FUN_08883e58");
void clear(CAddressbookName &name) __asm__("FUN_085bfac4");
void clear(CAddressbookUrl &url) __asm__("FUN_085c0234");

enum {
    NAVI_TYPE_HOME = 16,
    NAVI_TYPE_WORK = 32
};

enum {
    STATUS_FULL = 1,
    STATUS_DUPLICATE_ENTRY = 64
};

void CVCardParser::readNaviLocation(CAddressbookEntry &entry, CHBString text, const CVCardParams &params)
{
    CHBTrace trace(&traceReadNaviLocation);
    CAddressbookNavi navi;
    CNaviContainer container;
    if (decodeNaviLocation(text, container) == 1)
        navi.setContainer(container);
    if (navi.container().isEmpty()) {
        trace.error(invalidLocationText);
        return;
    }
    for (int i = 0; i < MAX_PARAMS; i++) {
        if (params.m_values[i] == PARAM_END) {
            trace.error(unknownTypeText);
            break;
        }
        if (params.m_values[i] == PARAM_WORK) {
            navi.setType(NAVI_TYPE_WORK);
            entry.setNavi(navi, 0);
            break;
        }
        if (params.m_values[i] == PARAM_HOME) {
            navi.setType(NAVI_TYPE_HOME);
            entry.setNavi(navi, 1);
            break;
        }
    }
}

int CVCardParser::handleProperty(const CVCardProperty *property)
{
    CHBTrace trace(&traceHandleProperty);
    static CHBString naviLocation;
    const CVCardDataList *data = property->m_data;
    const CVCardParams *params = property->m_params;
    int charset = property->m_charset;
    if (!property)
        return 2;
    if (!params)
        return 2;
    switch (property->m_type) {
    case PROPERTY_BEGIN:
        m_incomplete = 1;
        traceProperty(beginName, *property);
        if (!m_entry)
            m_entry = new CAddressbookEntry;
        m_entry->clear();
        clear(m_name);
        clear(m_url);
        m_phoneCount = 0;
        break;
    case PROPERTY_END:
        m_incomplete = 0;
        traceProperty(endName, *property);
        if (m_entry) {
            m_entry->setName(m_name);
            m_entry->setUrl(m_url, 0);
            updateDescription(*m_entry);
            if (m_hashcodes) {
                unsigned long long hashcode = hashcodeOf(*m_entry);
                if (find(*m_hashcodes, hashcode) == -1) {
                    m_hashcodes->append(hashcode);
                    if (m_hashcodes->count() > m_maxEntries)
                        m_status |= STATUS_FULL;
                    m_entries->append(m_entry);
                    m_entry = 0;
                } else {
                    m_status |= STATUS_DUPLICATE_ENTRY;
                }
            } else {
                m_entries->append(m_entry);
                m_entry = 0;
            }
        } else {
            trace.warning(unexpectedPropertyText);
        }
        break;
    case PROPERTY_NAME:
        traceProperty(nameName, *property);
        readName(m_name, *data, *params, charset);
        break;
    case PROPERTY_FORMATTED_NAME:
        traceProperty(formattedNameName, *property);
        break;
    case PROPERTY_SOUND:
        traceProperty(soundName, *property);
        if (hasParam(irmcNameText, *property))
            readNameSound(m_name, *data, *params, charset);
        break;
    case PROPERTY_ORGANIZATION:
        traceProperty(organizationName, *property);
        readOrganization(m_name, *data, *params, charset);
        break;
    case PROPERTY_TITLE:
        traceProperty(titleName, *property);
        readTitle(m_name, *data, *params, charset);
        break;
    case PROPERTY_EMAIL:
        traceProperty(emailName, *property);
        readEmail(m_url, *data, *params, charset);
        break;
    case PROPERTY_URL:
        traceProperty(urlName, *property);
        readUrl(m_url, *data, *params, charset);
        break;
    case PROPERTY_ADDRESS:
        traceProperty(addressName, *property);
        if (m_entry)
            readAddress(*m_entry, *data, *params, charset);
        break;
    case PROPERTY_PHONE:
        traceProperty(phoneName, *property);
        if (m_entry)
            readPhone(*m_entry, *data, *params, charset);
        break;
    case PROPERTY_EXTENSION:
        traceProperty(property->m_name, *property);
        if (hbCompare(naviLocationName, property->m_name) == 0 && data->m_count) {
            if (property->m_startFlag)
                naviLocation = emptyString;
            naviLocation += data->m_items[0].m_value;
            trace.info(dataCompleteText, data->m_items[0].m_complete ? completeText : incompleteText);
            if (data->m_items[0].m_complete) {
                if (m_entry)
                    readNaviLocation(*m_entry, naviLocation, *params);
                naviLocation = emptyString;
            }
        }
        break;
    }
    return 0;
}
