/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SActivationStateC1ERKS_=0x087366f8 _ZN16SActivationStateD1Ev=0x08736718 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo mpyFeaturesTrace __asm__("d_09d06c0c");
extern const CHBTraceInfo resetVariablesTrace __asm__("d_09d06b28");
extern const CHBTraceInfo deleteStorageTrace __asm__("d_09d06ae0");
extern const char msgThreeWayAdded[] __asm__("s_096ffe30");
extern const char msgEnhancedCallAdded[] __asm__("s_096ffe64");
extern const char msgAddToConferenceAdded[] __asm__("s_096ffe9c");
extern const char msgEnhancedStatusAdded[] __asm__("s_096fff20");
extern const char msgFeaturesRemoved[] __asm__("s_096fff90");
extern const char msgResetAllVariables[] __asm__("s_096fd7b0");
extern const char msgExecDeleteStorage[] __asm__("s_096fd154");
extern const char msgDeletingStorage[] __asm__("s_096fd174");

enum { DATA_NOT_AVAILABLE, DATA_INVALID, DATA_OK };

enum {
    TFEAT_3WAY = 8,
    TFEAT_ENHCALL = 16,
    TFEAT_ENHSTAT = 32,
    TFEAT_ADD_TO_CONFERENCE = 64,
    TFEAT_MPY = TFEAT_3WAY | TFEAT_ENHCALL | TFEAT_ENHSTAT | TFEAT_ADD_TO_CONFERENCE
};

struct SActivationState {
    SActivationState(const SActivationState &other);
    ~SActivationState();
    int m_activationState;
    int m_mode;
    unsigned char m_features;
    CHBString m_hfpVersion;
};

struct SMpyFeatures {
    int m_0;
    int m_releaseHeld;
    int m_holdActive;
    int m_releaseCall;
    int m_holdCall;
    int m_addToConference;
    int m_24;
    int m_enhancedStatus;
};

class CPhoneMpyData {
public:
    const SMpyFeatures &features() const { return m_features; }

    char m_0[320];
    SMpyFeatures m_features;
    char m_352[60];
    int m_featuresState;
};

class CTelephonyState {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void setActivationState(const SActivationState &state);

    const SActivationState &activationState() const { return m_activationState; }

private:
    char m_4[104];
    SActivationState m_activationState;
};

class CTelephonyMpyHandler {
public:
    void updateFeatures(int available) __asm__("FUN_0898eb10");

private:
    char m_0[20];
    CPhoneMpyData *m_data;
    char m_24[20];
    CTelephonyState *m_state;
};

void CTelephonyMpyHandler::updateFeatures(int available)
{
    CHBTrace trace(&mpyFeaturesTrace);
    SActivationState state(m_state->activationState());
    if (available) {
        const SMpyFeatures &features = m_data->features();
        if (m_data->m_featuresState == DATA_OK) {
            if (features.m_releaseHeld && features.m_holdActive) {
                state.m_features |= TFEAT_3WAY;
                trace.info(msgThreeWayAdded);
            }
            if (features.m_releaseCall && features.m_holdCall) {
                state.m_features |= TFEAT_ENHCALL;
                trace.info(msgEnhancedCallAdded);
            }
            if (features.m_addToConference) {
                state.m_features |= TFEAT_ADD_TO_CONFERENCE;
                trace.info(msgAddToConferenceAdded);
            }
            if (features.m_enhancedStatus) {
                state.m_features |= TFEAT_ENHSTAT;
                trace.info(msgEnhancedStatusAdded);
            }
        }
    } else {
        state.m_features &= ~TFEAT_MPY;
        trace.info(msgFeaturesRemoved);
    }
    m_state->setActivationState(state);
}

class CPhonebookList {
public:
    void clear() __asm__("FUN_08989b28");

private:
    int m_0[9];
};

struct SStorageObject {
    int m_storage;
    int m_object;
};

class CStorageObjectList {
public:
    int count() const { return m_count; }
    const SStorageObject &operator[](int i) const __asm__("FUN_089891cc");
    void remove(int first, int last) __asm__("FUN_08989120");
    void clear() __asm__("FUN_0898a738");

private:
    int m_count;
    int m_4[4];
};

class CStorageSizeList {
public:
    void resize(int count, const SStorageObject &fill) __asm__("FUN_0898b008");

private:
    int m_0[5];
};

class CPhonebookFSM {
public:
    void trigger() __asm__("FUN_0921f33c");
};

class CPhonebookDownloadCtrl {
public:
    CPhonebookFSM &fsm() __asm__("FUN_089a26f0");
    void deleteEntry(int storage, int external, int object) __asm__("FUN_089a2858");

private:
    char m_0[1888];
};

class CDownloadIndication {
public:
    void setIndication(int on) __asm__("FUN_091b5760");
    void setCount(int count) __asm__("FUN_091b5724");
};

class CTelephonyDevice {
public:
    char m_0[1784];
    CPhonebookDownloadCtrl m_download;
    CDownloadIndication m_indication;
};

class CTelephonyPhonebookCtrl {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void setDownloadState(const int &state);

    void resetAllVariables() __asm__("FUN_0898b084");
    void deleteNextStorage() __asm__("FUN_08989204");

private:
    void notify(unsigned id) __asm__("FUN_091420a4");

    char m_4[108];
    CPhonebookList m_phoneList;
    CPhonebookList m_simList;
    CPhonebookList m_dialedList;
    CPhonebookList m_receivedList;
    CPhonebookList m_missedList;
    CPhonebookList m_ownList;
    char m_328[92];
    CTelephonyDevice *m_device;
    char m_424[12];
    int m_436;
    int m_440;
    char m_444[16];
    CStorageObjectList m_deletions;
    int m_deleting;
    char m_484[24];
    CStorageSizeList m_storageSizes;
};

void CTelephonyPhonebookCtrl::resetAllVariables()
{
    CHBTrace trace(&resetVariablesTrace);
    trace.info(msgResetAllVariables);
    m_phoneList.clear();
    notify(0xc0000001);
    m_dialedList.clear();
    notify(0xc0000003);
    m_missedList.clear();
    notify(0xc0000006);
    m_simList.clear();
    notify(0xc0000002);
    m_receivedList.clear();
    notify(0xc0000004);
    m_ownList.clear();
    notify(0xc0000005);
    setDownloadState(1);
    m_device->m_indication.setIndication(0);
    m_device->m_indication.setCount(0);
    m_deletions.clear();
    m_deleting = 0;
    SStorageObject none = { 0, 0 };
    m_storageSizes.resize(0, none);
    m_440 = 0;
    m_436 = 0;
}

inline int isExternalStorage(int storage)
{
    if (storage >= 6 && storage <= 9)
        return 0;
    return 1;
}

void CTelephonyPhonebookCtrl::deleteNextStorage()
{
    CHBTrace trace(&deleteStorageTrace);
    if (!m_deleting && m_deletions.count() > 0) {
        trace.info(msgExecDeleteStorage, m_deletions[0].m_storage, m_deletions[0].m_object);
        trace.info(msgDeletingStorage, m_deletions[0].m_storage);
        m_deleting = 1;
        int external = isExternalStorage(m_deletions[0].m_storage);
        const int &storage = m_deletions[0].m_storage;
        const int &object = m_deletions[0].m_object;
        m_device->m_download.deleteEntry(storage, external, object);
        m_deletions.remove(0, 0);
    } else if (m_deletions.count() == 0) {
        m_device->m_download.fsm().trigger();
    }
}
