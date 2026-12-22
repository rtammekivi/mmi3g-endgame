/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8SABEntryC1Ev=0x085bf2b0 _ZN8SABEntryD1Ev=0x085bd820 _ZN9SABNumberC1Ev=0x085bd1a8 _ZN9SABNumberD1Ev=0x085bd210 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9CHBStringaSEPKc=0x0806a1b8 _ZN9CHBStringpLERKS_=0x0806a1f4 _ZN12CBthsIntListC1Ev=0x08073e7c _ZN12CBthsIntListD1Ev=0x0804d504 _ZN15CBthsStringListC1Ev=0x080642b0 _ZN15CBthsStringListD1Ev=0x0804d4b0 _ZN14SCategoryListsC1Ev=0x088393a0 _ZN14SCategoryListsD1Ev=0x0882c4e0 _ZN13SCategoryListC1ERKS_=0x0882cb0c _ZN13SCategoryListD1Ev=0x0882c4b8 _ZN12SABViewEntryC1ERKS_=0x08837ef0 _ZN10SBookEntryC1Ev=0x08837b9c _ZN10SBookEntryD1Ev=0x08839334 _Znaj=0x0807e760 */
#include "CBthsHmiCtrlClass.h"

void toUpper(CHBString &text) __asm__("FUN_08c79a3c");

extern const char emptyText[] __asm__("d_09663b78");
extern const CHBTraceInfo traceSpellerResult __asm__("d_09cfd520");
extern const char msgSpellerResult[] __asm__("s_096646d0");
extern const char msgSpellerFailed[] __asm__("s_09664700");
extern const char msgUniqueChars[] __asm__("s_0966473c");
extern const char msgSpellerMatch[] __asm__("s_09664768");
extern const char msgNot[] __asm__("s_09663c30");
extern const char msgModeOverview[] __asm__("s_0966478c");
extern const char msgModeMini[] __asm__("s_096647cc");
extern const char msgModeDetailed[] __asm__("s_09664808");
extern const char msgModeFull[] __asm__("s_09664848");
extern const char msgSpellerReady[] __asm__("s_09664884");

void CBthsPhoneBook::responseSpellerResult(const int &res, const SABViewEntryList &entries, int more,
                                           int total, const CHBString &match)
{
    CHBTrace trace(&traceSpellerResult);
    if (trace.isEnabled(64))
        trace.debug(msgSpellerResult, m_ctrl->bthsId(), match.c_str());
    int found = 1;
    if (res)
        trace.error(msgSpellerFailed, m_ctrl->bthsId(), res);
    if ((unsigned)match.length() < (unsigned)m_spellerMatch.length())
        found = 0;
    if (trace.isEnabled(64))
        trace.debug(msgUniqueChars, match.c_str(), m_spellerMatch.c_str());
    trace.info(msgSpellerMatch, found ? emptyText : msgNot);
    m_spellerMatch = match;
    if (m_spellerReady == 1) {
        if (m_searching) {
            if (entries.count() > 0) {
                SABViewEntry first(entries[0]);
                SABViewEntry last(entries.last());
                m_firstChar = first.firstCharacter();
                m_lastChar = last.firstCharacter();
            } else {
                m_firstChar = 0;
                m_lastChar = 0;
            }
        }
        if (more == 0 && m_searching == 1) {
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->respAddressBookSpeller(emptyText, 12, m_ctrl->m_request.m_userData);
            m_activeFunction = more;
            m_ctrl->endRequest();
        } else if (m_listMode == 0) {
            sendList(0, entries, found);
            if (trace.isEnabled(64))
                trace.debug(msgModeOverview, m_ctrl->bthsId());
        } else if (m_listMode == 1) {
            sendList(2, entries, found);
            if (trace.isEnabled(64))
                trace.debug(msgModeMini, m_ctrl->bthsId());
        } else if (m_listMode == 2) {
            sendList(1, entries, found);
            if (trace.isEnabled(64))
                trace.debug(msgModeDetailed, m_ctrl->bthsId());
        } else {
            sendList(3, entries, found);
            if (trace.isEnabled(64))
                trace.debug(msgModeFull, m_ctrl->bthsId());
        }
    } else {
        m_spellerReady = 1;
        if (trace.isEnabled(64))
            trace.debug(msgSpellerReady, m_ctrl->bthsId());
    }
}

extern const CHBTraceInfo traceSearch __asm__("d_09cfd67c");
extern const char msgSearch[] __asm__("s_096637ec");
extern const char msgAdd[] __asm__("s_09663820");
extern const char msgRemove[] __asm__("s_09663844");
extern const char msgFlush[] __asm__("s_09663868");
extern const char msgUnknownMode[] __asm__("s_0966388c");
extern const char msgInUse[] __asm__("s_096638ac");

int CBthsPhoneBook::searchSpeller(int mode, const CHBString &text)
{
    CHBTrace trace(&traceSearch);
    if (trace.isEnabled(64))
        trace.debug(msgSearch, m_ctrl->bthsId());
    CHBString upper(text);
    toUpper(upper);
    int accepted = 1;
    if (m_activeFunction == 0) {
        m_activeFunction = 4;
        switch (mode) {
        case 0:
            if (trace.isEnabled(64))
                trace.debug(msgAdd, m_ctrl->bthsId(), text.c_str());
            m_searching = 1;
            m_spellerMatch.append(upper);
            if (m_ctrl->bthsId() == 1)
                m_addressbook.spellerAdd(upper);
            else
                m_addressbook.spellerAddShared(upper);
            break;
        case 1:
            if (trace.isEnabled(64))
                trace.debug(msgRemove, m_ctrl->bthsId());
            m_searching = 1;
            m_spellerMatch = CHBString();
            if (m_ctrl->bthsId() == 1)
                m_addressbook.spellerRemove();
            else
                m_addressbook.spellerRemoveShared();
            break;
        case 2:
            if (trace.isEnabled(64))
                trace.debug(msgFlush, m_ctrl->bthsId());
            m_searching = 0;
            m_spellerMatch = CHBString();
            if (m_ctrl->bthsId() == 1)
                m_addressbook.spellerFlush(1, m_searchCount);
            else
                m_addressbook.spellerFlushShared(1, m_searchCount);
            break;
        default:
            accepted = 0;
            m_activeFunction = 0;
            trace.warning(msgUnknownMode);
            break;
        }
    } else {
        trace.warning(msgInUse);
        accepted = 0;
    }
    return accepted;
}
