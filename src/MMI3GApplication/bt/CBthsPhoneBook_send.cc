/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8SABEntryC1Ev=0x085bf2b0 _ZN8SABEntryD1Ev=0x085bd820 _ZN9SABNumberC1Ev=0x085bd1a8 _ZN9SABNumberD1Ev=0x085bd210 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9CHBStringaSEPKc=0x0806a1b8 _ZN9CHBStringpLERKS_=0x0806a1f4 _ZN12CBthsIntListC1Ev=0x08073e7c _ZN12CBthsIntListD1Ev=0x0804d504 _ZN15CBthsStringListC1Ev=0x080642b0 _ZN15CBthsStringListD1Ev=0x0804d4b0 _ZN14SCategoryListsC1Ev=0x088393a0 _ZN14SCategoryListsD1Ev=0x0882c4e0 _ZN13SCategoryListC1ERKS_=0x0882cb0c _ZN13SCategoryListD1Ev=0x0882c4b8 _ZN12SABViewEntryC1ERKS_=0x08837ef0 _ZN10SBookEntryC1Ev=0x08837b9c _ZN10SBookEntryD1Ev=0x08839334 _Znaj=0x0807e760 */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceSendEntries __asm__("d_09cfd700");
extern const char msgSendEntries[] __asm__("s_09664630");
extern const char msgUnknownFunction[] __asm__("s_09664654");

void CBthsPhoneBook::sendEntries()
{
    CHBTrace trace(&traceSendEntries);
    if (trace.isEnabled(64))
        trace.debug(msgSendEntries, m_ctrl->bthsId());
    if (m_pendingEntries.count() > 0) {
        unsigned id = m_pendingEntries[0];
        m_addressbook.readEntry(id);
        m_pendingEntries.remove(0, 0);
    } else {
        switch (m_activeFunction) {
        case 1:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookRead(1, m_ctrl->m_request.m_userData);
            break;
        case 2:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookReadNext(1, m_ctrl->m_request.m_userData);
            break;
        case 3:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookRemove(1, m_ctrl->m_request.m_userData);
            break;
        case 4:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookSpeller(m_spellerMatch.c_str(), 1, m_ctrl->m_request.m_userData);
            break;
        default:
            trace.warning(msgUnknownFunction);
            break;
        }
        m_ctrl->endRequest();
        m_activeFunction = 0;
    }
}

extern const char emptyText[] __asm__("d_09663b78");
extern const CHBTraceInfo traceSendList __asm__("d_09cfd6f4");
extern const char msgSendList[] __asm__("s_09664674");
extern const char msgUnknownListMode[] __asm__("s_096646a8");

void CBthsPhoneBook::sendList(unsigned mode, const SABViewEntryList &entries, int found)
{
    CHBTrace trace(&traceSendList);
    if (trace.isEnabled(64))
        trace.debug(msgSendList, m_ctrl->bthsId(), mode, m_spellerMatch.c_str());
    int i;
    int result = 1;
    if (!found)
        result = 12;
    switch (mode) {
    case 2:
        for (i = 0; i < entries.count(); i++) {
            if (CBthsApi *api = m_ctrl->m_access.api()) {
                const SABViewEntry &entry = entries[i];
                const SABViewEntry &last = entries[i];
                api->eventAddressBookEntryId(entry.m_id, last.m_id);
            }
            if (m_searching == 1 && (int)entries[i].m_id == m_lastChar)
                break;
        }
        switch (m_activeFunction) {
        case 1:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookRead(result, m_ctrl->m_request.m_userData);
            break;
        case 2:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookReadNext(result, m_ctrl->m_request.m_userData);
            break;
        case 3:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookRemove(result, m_ctrl->m_request.m_userData);
            break;
        case 4:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookSpeller(m_spellerMatch.c_str(), result, m_ctrl->m_request.m_userData);
            break;
        default:
            trace.warning(msgUnknownFunction);
            break;
        }
        m_activeFunction = 0;
        m_ctrl->endRequest();
        break;
    case 1:
        for (i = 0; i < entries.count(); i++) {
            int storage = 11;
            switch (entries[i].storageType()) {
            case 0:
                storage = 11;
                break;
            case 1:
                storage = 5;
                break;
            case 2:
                storage = 4;
                break;
            }
            if (CBthsApi *api = m_ctrl->m_access.api()) {
                const SABViewEntry &entry = entries[i];
                const CHBString &source = entries[i].m_name;
                CHBString name(source);
                api->eventAddressBookOverview(entry.m_id, storage, name);
            }
            if (m_searching == 1 && (int)entries[i].m_id == m_lastChar)
                break;
        }
        switch (m_activeFunction) {
        case 1:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookRead(result, m_ctrl->m_request.m_userData);
            break;
        case 2:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookReadNext(result, m_ctrl->m_request.m_userData);
            break;
        case 3:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookRemove(result, m_ctrl->m_request.m_userData);
            break;
        case 4:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookSpeller(m_spellerMatch.c_str(), result, m_ctrl->m_request.m_userData);
            break;
        default:
            trace.warning(msgUnknownFunction);
            break;
        }
        m_activeFunction = 0;
        m_ctrl->endRequest();
        break;
    case 0:
        for (i = 0; i < entries.count(); i++) {
            int storage = 11;
            switch (entries[i].storageType()) {
            case 0:
                storage = 11;
                break;
            case 1:
                storage = 5;
                break;
            case 2:
                storage = 4;
                break;
            }
            if (CBthsApi *api = m_ctrl->m_access.api()) {
                const SABViewEntry &entry = entries[i];
                const SABViewEntry &last = entries[i];
                CHBString name(entries[i].m_name);
                api->eventAddressBookName(entry.m_id, last.m_id, storage, CHBString(emptyText), name);
            }
            if (m_searching == 1 && (int)entries[i].m_id == m_lastChar)
                break;
        }
        switch (m_activeFunction) {
        case 1:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookRead(result, m_ctrl->m_request.m_userData);
            break;
        case 2:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookReadNext(result, m_ctrl->m_request.m_userData);
            break;
        case 3:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookRemove(result, m_ctrl->m_request.m_userData);
            break;
        case 4:
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookSpeller(m_spellerMatch.c_str(), result, m_ctrl->m_request.m_userData);
            break;
        default:
            trace.warning(msgUnknownFunction);
            break;
        }
        m_activeFunction = 0;
        m_ctrl->endRequest();
        break;
    case 3:
        m_pendingEntries.resize(0, 0);
        m_178 = mode;
        for (i = 0; i < entries.count(); i++) {
            m_pendingEntries.append(entries[i].m_id);
            if (m_searching == 1 && (int)entries[i].m_id == m_lastChar)
                break;
        }
        sendEntries();
        break;
    default:
        trace.warning(msgUnknownListMode);
        break;
    }
}

extern const CHBTraceInfo traceGetEntry __asm__("d_09cfd550");
extern const char msgGetEntry[] __asm__("s_09664ef8");
extern const char msgGetEntryFailed[] __asm__("s_09664f28");
extern const char msgCrc[] __asm__("s_09664f64");
extern const char msgUnknownActive[] __asm__("s_09664f98");

void CBthsPhoneBook::responseGetEntryResult(const int &res, const SABEntry &entry)
{
    CHBTrace trace(&traceGetEntry);
    if (trace.isEnabled(64))
        trace.debug(msgGetEntry, m_ctrl->bthsId());
    CBthsStringList numbers;
    CBthsIntList types;
    SCategoryLists categories;
    if (res)
        trace.error(msgGetEntryFailed, m_ctrl->bthsId(), res);
    m_entryCrc = entryCrc(entry);
    if (trace.isEnabled(64))
        trace.debug(msgCrc, m_ctrl->bthsId(), entry.m_id[0], m_entryCrc);
    switch (m_activeFunction) {
    case 6:
        updateEntry(res, entry);
        break;
    case 1:
    case 2:
    case 4:
        if (m_178 == 0) {
            int storage = 11;
            switch (entry.storageType()) {
            case 0:
                storage = 11;
                break;
            case 1:
                storage = 5;
                break;
            case 2:
                storage = 4;
                break;
            }
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->eventAddressBookName(entry.m_id[0], m_entryCrc, storage, CHBString(entry.m_name.m_firstName), CHBString(entry.m_name.m_lastName));
        } else {
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->eventAddressBookEntryId(entry.m_id[0], m_entryCrc);
        }
        sendEntries();
        break;
    case 3:
        if (entry.m_numbers.count() > 0) {
            numbers.clear();
            types.resize(0, 0);
            categories.clear();
            int preferred = entry.preferredNumber();
            for (int i = 0; i < entry.m_numbers.count(); i++) {
                numbers.append(entry.m_numbers[i].m_number);
                const char *text = entry.m_numbers[i].m_number.c_str();
                if (text && *text == '+')
                    types.append(145);
                else
                    types.append(129);
                categories.append(categoriesFromBitfield(entry.m_numbers[i].m_category, i == preferred));
            }
            int storage = 11;
            switch (entry.storageType()) {
            case 0:
                storage = 11;
                break;
            case 1:
                storage = 5;
                break;
            case 2:
                storage = 4;
                break;
            }
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->eventAddressBookEntry(entry.m_id[0], m_entryCrc, storage, CHBString(entry.m_name.m_firstName), CHBString(entry.m_name.m_lastName), numbers.count(), numbers, types, categories);
        }
        sendEntries();
        break;
    default:
        trace.error(msgUnknownActive, m_activeFunction);
        break;
    }
}
