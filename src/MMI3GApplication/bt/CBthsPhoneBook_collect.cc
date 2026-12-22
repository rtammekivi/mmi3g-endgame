/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8SABEntryC1Ev=0x085bf2b0 _ZN8SABEntryD1Ev=0x085bd820 _ZN9SABNumberC1Ev=0x085bd1a8 _ZN9SABNumberD1Ev=0x085bd210 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9CHBStringaSEPKc=0x0806a1b8 _ZN9CHBStringpLERKS_=0x0806a1f4 _ZN12CBthsIntListC1Ev=0x08073e7c _ZN12CBthsIntListC1ERKS_=0x080bbb08 _ZN12CBthsIntListD1Ev=0x0804d504 _ZN15CBthsStringListC1Ev=0x080642b0 _ZN15CBthsStringListC1ERKS_=0x0806c508 _ZN15CBthsStringListD1Ev=0x0804d4b0 _ZN14SCategoryListsC1Ev=0x088393a0 _ZN14SCategoryListsD1Ev=0x0882c4e0 _ZN13SCategoryListC1ERKS_=0x0882cb0c _ZN13SCategoryListD1Ev=0x0882c4b8 _ZN12SABViewEntryC1ERKS_=0x08837ef0 _ZN10SBookEntryC1Ev=0x08837b9c _ZN10SBookEntryD1Ev=0x08839334 _ZN17CBthsPinStateListC1Ev=0x08838c78 _ZN17CBthsPinStateListC1ERKS_=0x08839ca4 _ZN17CBthsPinStateListD1Ev=0x08839378 */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceCollect __asm__("d_09cfd4cc");
extern const char msgCollect[] __asm__("s_09664b24");
extern const char msgSizes[] __asm__("s_09664b5c");
extern const char msgIdentifier[] __asm__("s_09664ba4");
extern const char msgProfileInfo[] __asm__("s_09664c00");
extern const char msgMatching[] __asm__("s_09664c5c");
extern const char msgNoMatching[] __asm__("s_09664c94");
extern const char dummyIdentifier[] __asm__("s_09664d08");
extern const char nameUnknown[] __asm__("s_09664d18");
extern const char msgInvalidProfile[] __asm__("s_09664d20");
extern const char msgProfilesNotValid[] __asm__("s_09664d58");
extern const char msgHomeNotValid[] __asm__("s_09664d84");

static inline bool isNull(const CHBString &text)
{
    return *(char *const *)&text == hbEmptyString;
}

static inline void updateProfile(CTelephonyBookStub *stub, const int &profile, const int &state)
{
    stub->updateActiveProfile(profile, state);
}

enum { PIN_TRUSTED, PIN_REQUIRED, PIN_NONE };

void CBthsPhoneBook::collectProfileInfo(const CProfileSizeList &sizes)
{
    CHBTrace trace(&traceCollect);
    int state;
    int i;
    if (trace.isEnabled(64))
        trace.debug(msgCollect, m_ctrl->bthsId(), m_profiles.home(state));
    int result = 1;
    CBthsIntList ids;
    CBthsStringList names;
    CBthsStringList imeis;
    CBthsStringList imsis;
    CBthsIntList homes;
    CBthsIntList entryCounts;
    int pinState = PIN_NONE;
    CBthsPinStateList pinStates;
    ids.resize(0, 0);
    names.clear();
    imeis.clear();
    imsis.clear();
    homes.resize(0, 0);
    entryCounts.resize(0, 0);
    pinStates.resize(0, 0);
    int index = 0;
    if (trace.isEnabled(8)) {
        for (i = 0; i < sizes.count(); i++) {
            if (trace.isEnabled(64)) {
                const int &id = sizes[i].m_id;
                const int &size = sizes[i].m_size;
                trace.debug(msgSizes, m_ctrl->bthsId(), id, size);
            }
        }
    }
    const int &maxEntries = 5500;
    const int &home = m_profiles.home(state);
    if (m_profiles.homeState() == 2 && state == 2) {
        if (trace.isEnabled(8)) {
            for (i = 0; i < m_profileIdentifiers.count(); i++) {
                if (trace.isEnabled(64)) {
                    const int &id = m_profileIdentifiers[i].m_id;
                    const char *imei = m_profileIdentifiers[i].m_imei.c_str();
                    const char *imsi = m_profileIdentifiers[i].m_imsi.c_str();
                    trace.debug(msgIdentifier, m_ctrl->bthsId(), id, imei, imsi);
                }
            }
        }
        const CAddressbookProfileList &profiles = m_profiles.profiles(state);
        if (m_profiles.profilesState() == 2 && state == 2) {
            CBthsIntList trusted;
            for (i = 0; i < profiles.count(); i++) {
                if (trace.isEnabled(64)) {
                    const int &id = profiles[i].m_id;
                    const char *name = profiles[i].m_name.c_str();
                    const char *pin = profiles[i].m_pin.c_str();
                    trace.debug(msgProfileInfo, m_ctrl->bthsId(), id, name, pin);
                }
                if (profiles[i].m_id == home)
                    trusted = profiles[i].m_trusted;
            }
            for (int i = 0; i < sizes.count(); i++) {
                ids.append(sizes[i].m_id);
                entryCounts.append(sizes[i].m_size);
                for (int j = 0; j < sizes.count() && m_profileIdentifiers.count() > 0
                     && m_profileIdentifiers[index].m_id != sizes[i].m_id; j++) {
                    index++;
                    if (index >= m_profileIdentifiers.count())
                        index = 0;
                }
                if (m_profileIdentifiers.count() > 0 && m_profileIdentifiers[index].m_id == sizes[i].m_id) {
                    if (trace.isEnabled(64))
                        trace.debug(msgMatching, m_ctrl->bthsId());
                    imeis.append(m_profileIdentifiers[index].m_imei);
                    imsis.append(m_profileIdentifiers[index].m_imsi);
                } else {
                    if (trace.isEnabled(64)) {
                        const int &dummy = m_profileIdentifiers[index].m_id;
                        const int &id = sizes[i].m_id;
                        trace.debug(msgNoMatching, m_ctrl->bthsId(), index, dummy, i, id);
                    }
                    imeis.append(CHBString(dummyIdentifier));
                    imsis.append(CHBString(dummyIdentifier));
                }
                pinState = PIN_NONE;
                if (sizes[i].m_id == home) {
                    homes.append(1);
                    pinState = PIN_TRUSTED;
                } else {
                    homes.append(0);
                }
                if (pinState == PIN_NONE && trusted.indexOf(sizes[i].m_id) != -1)
                    pinState = PIN_TRUSTED;
                int k = 0;
                while (k < profiles.count() && profiles[k].m_id != sizes[i].m_id)
                    k++;
                if (k < profiles.count()) {
                    names.append(profiles[k].m_name);
                    if (pinState == PIN_NONE) {
                        if (isNull(profiles[k].m_pin) || profiles[k].m_pin.length() == 0)
                            pinState = PIN_NONE;
                        else
                            pinState = PIN_REQUIRED;
                    }
                } else {
                    names.append(CHBString(nameUnknown));
                    trace.warning(msgInvalidProfile);
                }
                pinStates.append(pinState);
            }
            if (CBthsApi *api = m_ctrl->m_access.api())
                api->eventAddressBookProfiles(ids, imeis, imsis, names, homes, entryCounts, pinStates, 5, maxEntries);
        } else {
            if (trace.isEnabled(64))
                trace.debug(msgProfilesNotValid, m_ctrl->bthsId());
            result = 4;
            if (CBthsApi *api = m_ctrl->m_access.api())
                api->eventAddressBookProfiles(ids, imeis, imsis, names, homes, entryCounts, pinStates, 5, maxEntries);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgHomeNotValid, m_ctrl->bthsId());
        result = 4;
        if (CBthsApi *api = m_ctrl->m_access.api())
            api->eventAddressBookProfiles(ids, imeis, imsis, names, homes, entryCounts, pinStates, 5, maxEntries);
    }
    m_collecting = 0;
    if (m_activeFunction == 7) {
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->respAddressBookGetProfiles(result, m_ctrl->m_request.m_userData);
        m_ctrl->endRequest();
        m_activeFunction = 0;
        const int &active = m_profiles.active(state);
        if (m_profiles.activeState() == 2 && state == 2)
            updateProfile(&m_telephony, active, state);
    }
}
