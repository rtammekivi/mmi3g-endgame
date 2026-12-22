/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8SABEntryC1Ev=0x085bf2b0 _ZN8SABEntryD1Ev=0x085bd820 _ZN9SABNumberC1Ev=0x085bd1a8 _ZN9SABNumberD1Ev=0x085bd210 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9CHBStringaSEPKc=0x0806a1b8 _ZN9CHBStringpLERKS_=0x0806a1f4 _ZN12CBthsIntListC1Ev=0x08073e7c _ZN12CBthsIntListD1Ev=0x0804d504 _ZN15CBthsStringListC1Ev=0x080642b0 _ZN15CBthsStringListD1Ev=0x0804d4b0 _ZN14SCategoryListsC1Ev=0x088393a0 _ZN14SCategoryListsD1Ev=0x0882c4e0 _ZN13SCategoryListC1ERKS_=0x0882cb0c _ZN13SCategoryListD1Ev=0x0882c4b8 _ZN12SABViewEntryC1ERKS_=0x08837ef0 _ZN10SBookEntryC1Ev=0x08837b9c _ZN10SBookEntryD1Ev=0x08839334 _Znaj=0x0807e760 */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceRead __asm__("d_09cfd6d0");
extern const char msgRead[] __asm__("s_09664260");
extern const char msgReadError[] __asm__("s_09664288");

int CBthsPhoneBook::readEntry(unsigned book, int first, int count)
{
    CHBTrace trace(&traceRead);
    if (trace.isEnabled(64))
        trace.debug(msgRead, m_ctrl->bthsId());
    int accepted = 1;
    int identifier = m_dialed.m_identifier;
    int result = 1;
    switch (book) {
    case 0:
        identifier = m_dialed.m_identifier;
        accepted = readDialed(first, count);
        break;
    case 8:
        identifier = m_received.m_identifier;
        accepted = readReceived(first, count);
        break;
    case 1:
        identifier = m_missed.m_identifier;
        accepted = readMissed(first, count);
        break;
    case 10:
        identifier = m_service.m_identifier;
        accepted = readService(first, count);
        break;
    case 2:
        identifier = m_ownNumber.m_identifier;
        accepted = readOwnNumber(first, count);
        break;
    case 9:
        identifier = m_combined.m_identifier;
        accepted = readCombined(first, count);
        break;
    case 3:
        identifier = m_identifier;
        accepted = readPhoneBook(first, count);
        break;
    default:
        result = 4;
        break;
    }
    if (accepted != 1) {
        result = 4;
        if (trace.isEnabled(64))
            trace.debug(msgReadError, m_ctrl->bthsId());
    }
    if (book != 3) {
        if (m_ctrl->m_access.api()) {
            int userData = m_ctrl->m_request.m_userData;
            m_ctrl->m_access.api()->respPbkReadEntry(book, identifier, 0, 0, result, userData);
        }
        m_ctrl->endRequest();
    }
    return accepted;
}

extern const CHBTraceInfo traceCreate __asm__("d_09cfd6ac");
extern const char msgCreate[] __asm__("s_0966438c");
extern const char msgWrongPhonebook[] __asm__("s_096643b4");

int CBthsPhoneBook::createEntry(const SNewBookEntry &entry)
{
    CHBTrace trace(&traceCreate);
    if (trace.isEnabled(64))
        trace.debug(msgCreate, m_ctrl->bthsId());
    int accepted = 1;
    SABEntry created;
    if (entry.m_book == 3 && entry.m_identifier == m_identifier) {
        created.m_10 = entry.m_name;
        created.m_name.setLastName(entry.m_name);
        created.m_numbers[0].m_number = entry.m_number;
        created.m_numbers[0].m_category = entry.m_category;
        m_addressbook.createEntry(created);
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgWrongPhonebook, m_ctrl->bthsId());
        accepted = 0;
    }
    return accepted;
}

extern const CHBTraceInfo traceWrite __asm__("d_09cfd658");
extern const char msgWrite[] __asm__("s_09664ad4");
extern const char msgUpdate[] __asm__("s_09664b04");

int CBthsPhoneBook::writeEntry(SPhoneBookEntry entry)
{
    CHBTrace trace(&traceWrite);
    if (trace.isEnabled(64))
        trace.debug(msgWrite, m_ctrl->bthsId());
    SABNumber number;
    trace.info(msgUpdate, entry.m_id, entry.m_storage);
    m_entry.clear();
    m_entry.m_10 = entry.m_lastName;
    m_entry.m_name.setLastName(entry.m_lastName);
    m_entry.m_name.setFirstName(entry.m_firstName);
    for (int i = 0; i < entry.m_numbers.count(); i++) {
        int preferred = 0;
        number.m_number = entry.m_numbers[i];
        number.m_category = categoriesToBitfield(entry.m_categories[i], preferred);
        if (preferred)
            m_entry.setPreferredNumber(i);
        m_entry.m_numbers.insert(i, 1, &number);
    }
    m_updateCrc = entry.m_crc;
    m_activeFunction = 6;
    m_addressbook.readEntry(entry.m_id);
    return 1;
}
