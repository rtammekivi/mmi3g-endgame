/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CProfileNamesC1ERKS_=0x088a3780 _ZN13CProfileNamesD1Ev=0x08894b90 */

#include "CVCardExchangePresCtrl.h"

extern const char separatorText[] __asm__("s_0969077c");
extern const char replacementText[] __asm__("s_09690988");
extern const CHBTraceInfo traceMaxLocalEntries __asm__("d_09d001f8");
extern const char maxLocalEntriesNotReadyText[] __asm__("s_09690780");
extern const CHBTraceInfo traceActiveProfileStorage __asm__("d_09d00204");
extern const char activeProfileNotReadyText[] __asm__("s_096907a4");
extern const CHBTraceInfo traceActiveLocStorage __asm__("d_09d0021c");
extern const char activeLocStorageNotReadyText[] __asm__("s_096907c8");
extern const char profileText[] __asm__("s_09690b34");

extern int unknownStorageState __asm__("d_09a50248");

int profileStorage(int profile) __asm__("FUN_0888f170");

static inline void replaceSeparators(CHBString &name)
{
    CHBStringIterator it;
    it = name.begin();
    while (true) {
        it = name.find(separatorText, it);
        if (!(name.end() == it))
            name.replace(it, 1, replacementText);
        else
            break;
    }
}

int &CVCardExchangePresCtrl::storageState(int storage)
{
    switch (storage) {
    case STORAGE_USB:
        return m_usbState;
    case STORAGE_SD_CARD_LEFT:
        return m_sdCardLeftState;
    case STORAGE_SD_CARD_RIGHT:
        return m_sdCardRightState;
    default:
        return unknownStorageState;
    }
}

void CVCardExchangePresCtrl::refresh(int storage)
{
    if (m_viewType == storage) {
        m_view->requestStartView(m_viewType, m_windowSize);
        m_view->requestViewSize();
    }
    if (m_spellerType == storage)
        m_speller->requestStartSpeller(m_spellerType, m_listSize);
}

int CVCardExchangePresCtrl::maxLocalEntries()
{
    CHBTrace trace(&traceMaxLocalEntries);
    int validity;
    int entries = getMaxLocalEntries(validity);
    if (validity == 2)
        return entries;
    trace.error(maxLocalEntriesNotReadyText);
    return 0;
}

int CVCardExchangePresCtrl::activeProfileStorage()
{
    CHBTrace trace(&traceActiveProfileStorage);
    int validity;
    int profile = getActiveProfile(validity);
    if (validity == 2)
        return profileStorage(profile);
    trace.error(activeProfileNotReadyText);
    return profileStorage(0);
}

int CVCardExchangePresCtrl::activeLocStorage()
{
    CHBTrace trace(&traceActiveLocStorage);
    int validity;
    int storage = getActiveLocStorage(validity);
    if (validity == 2)
        return storage;
    trace.error(activeLocStorageNotReadyText);
    return 1;
}

CHBString CVCardExchangePresCtrl::activeProfileName()
{
    CHBString name(profileText);
    int validity;
    int profile = getActiveProfile(validity);
    if (validity == 2) {
        if (profile != 0) {
            int namesValidity;
            CProfileNames names = getProfileNames(namesValidity);
            if (namesValidity != 2)
                return name;
            for (int i = 0; i < names.count(); i++) {
                if (names[i].m_id == profile) {
                    name += names[i].m_name;
                    break;
                }
            }
            replaceSeparators(name);
        }
    }
    return name;
}
