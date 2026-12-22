/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8SABEntryC1ERKS_=0x085bdcc8 _ZN8SABEntryC1Ev=0x085bf2b0 _ZN8SABEntryD1Ev=0x085bd820 _ZN9SABNumberC1Ev=0x085bd1a8 _ZN9SABNumberD1Ev=0x085bd210 _ZN9CHBStringaSERKS_=0x080641d0 _ZN13SCategoryListC1ERKS_=0x0882cb0c _ZN13SCategoryListC1Ev=0x0882c4a0 _ZN13SCategoryListD1Ev=0x0882c4b8 _ZN15CBthsStringListC1Ev=0x080642b0 _ZN15CBthsStringListD1Ev=0x0804d4b0 */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceUpdateEntry __asm__("d_09cfd490");
extern const char msgUpdateEntry[] __asm__("s_096642f8");
extern const char msgCreateCopy[] __asm__("s_0966431c");
extern const char msgUpdateForbidden[] __asm__("s_09664348");

void CBthsPhoneBook::updateEntry(int res, const SABEntry &entry)
{
    CHBTrace trace(&traceUpdateEntry);
    if (trace.isEnabled(64))
        trace.debug(msgUpdateEntry, m_ctrl->bthsId());
    SABEntry copy(entry);
    SABNumber number;
    if (res == 0) {
        copy.m_name.setLastName(m_entry.m_name.m_lastName);
        copy.m_name.setFirstName(m_entry.m_name.m_firstName);
        for (int i = 0; i < m_entry.m_numbers.count(); i++) {
            number.m_number = m_entry.m_numbers[i].m_number;
            number.m_category = m_entry.m_numbers[i].m_category;
            copy.setNumber(number, int(i));
        }
        if (entry.storageType() == 0) {
            m_addressbook.updateEntry(copy, 1);
        } else {
            trace.info(msgCreateCopy);
            if (m_addressbook.writeAllowedState() == 2 && m_addressbook.writeAllowed()) {
                m_addressbook.createEntry(copy);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(msgUpdateForbidden, m_ctrl->bthsId());
                if (m_ctrl->m_access.api())
                    m_ctrl->m_access.api()->respAddressBookUpdateEntry(10, m_ctrl->m_request.m_userData);
                m_activeFunction = 0;
                m_ctrl->endRequest();
            }
        }
    } else {
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->respAddressBookUpdateEntry(4, m_ctrl->m_request.m_userData);
        m_activeFunction = 0;
        m_ctrl->endRequest();
    }
}

extern const CHBTraceInfo traceCreateEntry __asm__("d_09cfd664");
extern const char msgCreateEntry[] __asm__("s_096645bc");
extern const char msgCreateForbidden[] __asm__("s_096645ec");

int CBthsPhoneBook::insertEntry(SPhoneBookEntry entry)
{
    CHBTrace trace(&traceCreateEntry);
    if (trace.isEnabled(64))
        trace.debug(msgCreateEntry, m_ctrl->bthsId());
    SABNumber number;
    SABEntry created;
    created.m_10 = entry.m_lastName;
    created.m_name.setLastName(entry.m_lastName);
    created.m_name.setFirstName(entry.m_firstName);
    for (int i = 0; i < entry.m_numbers.count(); i++) {
        int preferred = 0;
        number.m_number = entry.m_numbers[i];
        number.m_category = categoriesToBitfield(entry.m_categories[i], preferred);
        if (preferred)
            created.setPreferredNumber(i);
        created.setNumber(number, int(i));
    }
    m_activeFunction = 5;
    if (m_addressbook.writeAllowedState() == 2 && m_addressbook.writeAllowed()) {
        m_addressbook.createEntry(created);
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgCreateForbidden, m_ctrl->bthsId());
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->respAddressBookCreateEntry(0, 10, m_ctrl->m_request.m_userData);
        m_activeFunction = 0;
        m_ctrl->endRequest();
    }
    return 1;
}

extern const CHBTraceInfo traceResolveNumbers __asm__("d_09cfd514");
extern const char msgResolveNumbers[] __asm__("s_09664a24");
extern const char msgResolveNumbersFailed[] __asm__("s_09664a5c");

void CBthsPhoneBook::responseResolvePhoneNumbers(const SResolvedNumberList &entries, const int &res)
{
    CHBTrace trace(&traceResolveNumbers);
    if (trace.isEnabled(64))
        trace.debug(msgResolveNumbers, m_ctrl->bthsId());
    CBthsStringList names;
    int i = 0;
    if (res) {
        trace.error(msgResolveNumbersFailed, m_ctrl->bthsId(), res);
        if (m_ctrl->m_access.api()) {
            int userData = m_ctrl->m_request.m_userData;
            m_ctrl->m_access.api()->respAddressBookResolve(0, m_numbersToResolve, m_numbersToResolve, 5, userData);
        }
    } else if (entries.count() != m_numbersToResolve.count()) {
        if (m_ctrl->m_access.api()) {
            int userData = m_ctrl->m_request.m_userData;
            m_ctrl->m_access.api()->respAddressBookResolve(0, m_numbersToResolve, m_numbersToResolve, 4, userData);
        }
        m_ctrl->endRequest();
    } else {
        for (; i < entries.count(); i++)
            names.append(entries[i].m_name);
        if (m_ctrl->m_access.api()) {
            int userData = m_ctrl->m_request.m_userData;
            m_ctrl->m_access.api()->respAddressBookResolve(names.count(), m_numbersToResolve, names, 1, userData);
        }
        m_ctrl->endRequest();
    }
}

extern const CHBTraceInfo traceCategories __asm__("d_09cfd478");
extern const char msgCategories[] __asm__("s_09664ec8");

static inline int isSet(unsigned bits, int bit)
{
    return (bits >> bit) & 1;
}

SCategoryList CBthsPhoneBook::categoriesFromBitfield(unsigned bits, int preferred)
{
    CHBTrace trace(&traceCategories);
    if (trace.isEnabled(64))
        trace.debug(msgCategories, m_ctrl->bthsId());
    SCategoryList categories;
    categories.resize(0, 0);
    if (isSet(bits, 1))
        categories.append(1);
    if (isSet(bits, 2))
        categories.append(2);
    if (isSet(bits, 6))
        categories.append(4);
    if (isSet(bits, 11))
        categories.append(8);
    if (isSet(bits, 3))
        categories.append(16);
    if (isSet(bits, 4))
        categories.append(32);
    if (isSet(bits, 5))
        categories.append(64);
    if (isSet(bits, 7))
        categories.append(128);
    if (isSet(bits, 8))
        categories.append(256);
    if (isSet(bits, 9))
        categories.append(512);
    if (isSet(bits, 10))
        categories.append(1024);
    if (isSet(bits, 12))
        categories.append(2048);
    if (preferred)
        categories.append(4096);
    return categories;
}

extern const CHBTraceInfo traceInitialize __asm__("d_09cfd49c");
extern const char msgInitialize[] __asm__("s_09664e0c");

void CBthsPhoneBook::initialize()
{
    CHBTrace trace(&traceInitialize);
    if (trace.isEnabled(64))
        trace.debug(msgInitialize, m_ctrl->bthsId());
    m_identifier = 0;
    m_dialed.m_count = 0;
    m_dialed.m_state = 0;
    m_dialed.m_identifier = 0;
    m_received.m_count = 0;
    m_received.m_state = 0;
    m_received.m_identifier = 0;
    m_ownNumber.m_count = 0;
    m_ownNumber.m_state = 0;
    m_ownNumber.m_identifier = 0;
    m_combined.m_count = 0;
    m_combined.m_state = 0;
    m_combined.m_identifier = 0;
    m_missed.m_count = 0;
    m_missed.m_state = 0;
    m_missed.m_identifier = 0;
    m_service.m_count = 0;
    m_service.m_state = 0;
    m_service.m_identifier = 0;
    m_108[0] = 0;
    m_108[1] = 0;
    m_readState = 0;
    m_entryCount = 0;
    m_readCount = 0;
    m_total = 0;
    m_lastId = 0;
    m_pageSize = 50;
    m_activeFunction = 0;
    m_spellerReady = 0;
    m_searching = 0;
    m_firstChar = 0;
    m_lastChar = 0;
    m_searchCount = 10;
    m_pendingEntries.resize(0, 0);
    m_maxEntries = 99999;
    m_178 = 0;
    m_profileIdentifiers.clear();
    m_collecting = 0;
}
