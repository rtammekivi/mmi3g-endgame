/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */

#include "CVCardExchangePresCtrl.h"

extern const CHBTraceInfo traceViewResult __asm__("d_09d0015c");
extern const char viewResultText[] __asm__("s_09690680");
extern const char okText[] __asm__("s_096907f0");
extern const char adbFullText[] __asm__("s_096907f4");
extern const char mediaRemovedText[] __asm__("s_09690800");
extern const char wrongFormatText[] __asm__("s_0969080c");
extern const char duplicateText[] __asm__("s_0969081c");
extern const CHBTraceInfo traceImportResult __asm__("d_09d00168");
extern const char importResultText[] __asm__("s_09690824");
extern const CHBTraceInfo traceExportResult __asm__("d_09d00144");
extern const char exportResultText[] __asm__("s_09690874");
extern const CHBTraceInfo traceSpellerResult __asm__("d_09d00150");
extern const char spellerResultText[] __asm__("s_09690a6c");
extern const char yesText[] __asm__("s_09690a64");
extern const char noText[] __asm__("s_09690a68");
extern const char entryText[] __asm__("s_09690acc");

const CAddressbookListEntry &entryAt(const CAddressbookListEntries &entries, int index) __asm__("FUN_0883bbec");
const CHBString &entryName(const CAddressbookListEntry &entry) __asm__("FUN_09073384");

void CVCardExchangePresCtrl::viewResult(const int &error, const CAddressbookListEntries &entries)
{
    CHBTrace trace(&traceViewResult);
    CSPHVCardExchangeStub::responseViewWindow(error, entries);
    trace.info(viewResultText);
    m_actions.finished();
}

CHBString CVCardExchangePresCtrl::statusText(int status)
{
    CHBString text;
    if (status == 0) {
        text = okText;
    } else {
        if (hasStatus(status, STATUS_ADB_FULL))
            text.append(adbFullText);
        if (hasStatus(status, STATUS_MEDIA_REMOVED))
            text.append(mediaRemovedText);
        if (hasStatus(status, STATUS_WRONG_FORMAT))
            text.append(wrongFormatText);
        if (hasStatus(status, STATUS_DUPLICATE))
            text.append(duplicateText);
    }
    return text;
}

void CVCardExchangePresCtrl::responseImportVCardResult(const int &error, const int &imported, const int &failed,
                                                       const int &reason)
{
    CHBTrace trace(&traceImportResult);
    CSPHVCardExchangeStub::responseImportVCard(error, imported, failed, reason);
    if (trace.isEnabled(64))
        trace.debug(importResultText, imported, failed, statusText(reason).c_str());
    m_actions.finished();
}

void CVCardExchangePresCtrl::responseExportVCardResult(const int &error, const int &exported, const int &failed,
                                                       const int &reason)
{
    CHBTrace trace(&traceExportResult);
    CSPHVCardExchangeStub::responseExportVCard(error, exported, failed, reason);
    if (trace.isEnabled(64))
        trace.debug(exportResultText, exported, failed, statusText(reason).c_str());
    m_actions.finished();
}

void CVCardExchangePresCtrl::spellerResult(const int &error, const CAddressbookListEntries &entries,
                                           const int &totalHits, const CHBString &validCharacters,
                                           const CHBString &uniqueCharacters, const int &fullMatch)
{
    CHBTrace trace(&traceSpellerResult);
    CSPHVCardExchangeStub::responseSpeller(error, entries, totalHits, validCharacters, uniqueCharacters, fullMatch);
    if (trace.isEnabled(64))
        trace.debug(spellerResultText, totalHits, validCharacters.c_str(), uniqueCharacters.c_str(),
                    fullMatch ? yesText : noText);
    for (int i = 0; i < entries.count(); i++)
        if (trace.isEnabled(64)) {
            long long id = entryAt(entries, i).id();
            const CHBString &name = entryName(entryAt(entries, i));
            trace.debug(entryText, id, name.c_str());
        }
    m_actions.finished();
}

void CVCardExchangePresCtrl::spellerResult(int &, const int &error, const CAddressbookListEntries &entries,
                                           const int &totalHits, const CHBString &validCharacters,
                                           const CHBString &prefix, const int &reserved)
{
    spellerResult(error, entries, totalHits, validCharacters, prefix, reserved);
}
