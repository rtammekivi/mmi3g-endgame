/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CBthsHmiCtrlClass.h"

extern const char msgWrongIdentifier[] __asm__("s_09663384");
extern const CHBTraceInfo traceDelete __asm__("d_09cfd6b8");
extern const char msgDelete[] __asm__("s_09663360");

enum { UNUSED_IDENTIFIER = 999999 };

int CBthsPhoneBook::deleteBook(unsigned book, int identifier, int userData)
{
    CHBTrace trace(&traceDelete);
    if (trace.isEnabled(64))
        trace.debug(msgDelete, m_ctrl->bthsId());
    int current = 0;
    int list;
    switch (book) {
    case 0:
        list = 0;
        current = m_dialed.m_identifier;
        break;
    case 8:
        list = 0;
        current = m_received.m_identifier;
        break;
    case 1:
        list = 1;
        current = m_missed.m_identifier;
        break;
    case 10:
        list = 1;
        current = m_service.m_identifier;
        break;
    case 2:
        list = 2;
        current = m_ownNumber.m_identifier;
        break;
    case 9:
        list = 2;
        current = m_combined.m_identifier;
        break;
    case 3:
        current = UNUSED_IDENTIFIER;
        break;
    default:
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->respPbkDelete(book, 0, 4, userData);
        break;
    }
    if (identifier == current) {
        m_telephony.deleteList(list);
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->respPbkDelete(book, current, 1, userData);
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgWrongIdentifier, m_ctrl->bthsId());
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->respPbkDelete(book, current, 4, userData);
    }
    return 1;
}

extern const CHBTraceInfo traceDeleteEntry __asm__("d_09cfd6c4");
extern const char msgDeleteEntry[] __asm__("s_096642c4");

int CBthsPhoneBook::deleteBookEntry(unsigned book, int identifier, int index, int userData)
{
    CHBTrace trace(&traceDeleteEntry);
    if (trace.isEnabled(64))
        trace.debug(msgDeleteEntry, m_ctrl->bthsId(), index);
    int accepted = 1;
    int current = 0;
    int list;
    int state;
    int id = 0;
    switch (book) {
    case 0:
        list = 0;
        current = m_dialed.m_identifier;
        state = m_telephony.m_data->m_dialedState;
        id = m_telephony.m_data->m_dialed[index].m_id;
        break;
    case 8:
        list = 0;
        current = m_received.m_identifier;
        state = m_telephony.m_data->m_receivedState;
        id = m_telephony.m_data->m_received[index].m_id;
        break;
    case 1:
        list = 1;
        current = m_missed.m_identifier;
        state = m_telephony.m_data->m_missedState;
        id = m_telephony.m_data->m_missed[index].m_id;
        break;
    case 10:
        list = 1;
        current = m_service.m_identifier;
        state = m_telephony.m_data->m_serviceState;
        id = m_telephony.m_data->m_service[index].m_id;
        break;
    case 2:
        list = 2;
        current = m_ownNumber.m_identifier;
        state = m_telephony.m_data->m_ownNumberState;
        id = m_telephony.m_data->m_ownNumber[index].m_id;
        break;
    case 9:
        list = 2;
        current = m_combined.m_identifier;
        state = m_telephony.m_data->m_combinedState;
        id = m_telephony.m_data->m_combined[index].m_id;
        break;
    case 3:
        current = UNUSED_IDENTIFIER;
        break;
    default:
        accepted = 0;
        break;
    }
    bool valid = identifier == current;
    if (valid && state == 2) {
        m_telephony.deleteListEntry(list, id);
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgWrongIdentifier, m_ctrl->bthsId());
        accepted = 0;
    }
    if (m_ctrl->m_access.api())
        m_ctrl->m_access.api()->respPbkDeleteEntry(book, current, 0, 1, userData);
    return accepted;
}
