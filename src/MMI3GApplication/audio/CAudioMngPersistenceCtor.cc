/* cflags: -gcc=3.4 -Os -fcheck-new -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CAudioMngPersistenceC1Ev=0x08369044 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZTV20CAudioMngPersistence=0x09496654 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBObjectC2Ev=0x08075388 _ZN25CAudioPersistencyListenerC2Ev=0x08368a68 _ZN23CAudioPersistencyClientC2ERK9CHBStringP25CAudioPersistencyListener=0x0836b9d0 _ZN25CPersistencySysCtrlClientC1ERK9CHBStringP35CPersistencySysCtrlClientDataMapper=0x08523eb4 _ZN17CPersistenceValueC1Ei=0x08369014 */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tracePersistence __asm__("d_09cd918c");
extern const char msgConstructor[] __asm__("s_09496c28");

int currentThread() __asm__("FUN_0807543c");
const char *const &threadName(const int &thread) __asm__("FUN_08074a88");

static inline const char *currentThreadName()
{
    return threadName(currentThread());
}

enum { SOUND_SETTING_COUNT = 36 };

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CAudioPersistencyListener {
public:
    CAudioPersistencyListener();
    virtual ~CAudioPersistencyListener();
    virtual void onDataSetProfileVolumeChanged();
    virtual void onDataSetProfileBassChanged();
    virtual void onDataSetProfileTrebleChanged();
    virtual void onDataSetProfileBalanceChanged();
    virtual void onDataSetProfileFaderChanged();
    virtual void onDataSetProfileInputGainChanged();
    virtual void onDataSetProfileVolEntNavChanged();
    virtual void onDataSetProfileVolEntApsChanged();
    virtual void onDataSetProfileSubwooferChanged();
    virtual void onDataSetProfileSurrLevelChanged();
    virtual void onDataSetProfileSoundSetChanged();
    virtual void onDataSetProfileDynSndCtrlChanged();
    virtual void onDataSetProfileOnVolPlayMinChanged();
    virtual void onDataSetProfileOnVolPlayMaxChanged();
    virtual void onDataSetProfileVolLevelChanged();
    virtual void onDataSetProfileSubActivityChanged();
    virtual void onDataSetProfileSurroundModeChanged();
    virtual void onProfileSettingError();
    virtual void onGeneralSettingError();
    virtual void processEmptyGeneralData();
    virtual void processEmptyProfileData();
    virtual void onResponseTimeout();
    virtual void processPersistencyReady();
};

class CPersistencySysCtrlClientDataMapper {
public:
    virtual ~CPersistencySysCtrlClientDataMapper();
    virtual void registerClient(const CHBString &name);
    virtual void processProfileData();
    virtual void processGeneralData();
    virtual void requestStoreProfilePersistency();
    virtual void requestStoreGeneralPersistency();

private:
    int m_4[5];
};

class CAudioPersistencyClient : public CPersistencySysCtrlClientDataMapper {
public:
    CAudioPersistencyClient(const CHBString &name, CAudioPersistencyListener *listener);
    virtual ~CAudioPersistencyClient();

private:
    int m_24[205];
};

class CPersistencySysCtrlClient {
public:
    CPersistencySysCtrlClient(const CHBString &name, CPersistencySysCtrlClientDataMapper *mapper);
    ~CPersistencySysCtrlClient();

private:
    int m_0[29];
};

class CPersistenceValue {
public:
    CPersistenceValue(int count);

private:
    char *m_data;
    int m_count;
};

struct SPersistenceVersion {
    SPersistenceVersion(int version) : m_version(version) {}

    unsigned short m_version;
};

class CAudioMngPersistence : public CHBObject, public CAudioPersistencyListener, public CAudioPersistencyClient {
public:
    CAudioMngPersistence();
    virtual ~CAudioMngPersistence();
    virtual void onDataSetProfileVolumeChanged();
    virtual void onDataSetProfileBassChanged();
    virtual void onDataSetProfileTrebleChanged();
    virtual void onDataSetProfileBalanceChanged();
    virtual void onDataSetProfileFaderChanged();
    virtual void onDataSetProfileInputGainChanged();
    virtual void onDataSetProfileVolEntNavChanged();
    virtual void onDataSetProfileVolEntApsChanged();
    virtual void onDataSetProfileSubwooferChanged();
    virtual void onDataSetProfileSurrLevelChanged();
    virtual void onDataSetProfileSoundSetChanged();
    virtual void onDataSetProfileDynSndCtrlChanged();
    virtual void onDataSetProfileOnVolPlayMinChanged();
    virtual void onDataSetProfileOnVolPlayMaxChanged();
    virtual void onDataSetProfileVolLevelChanged();
    virtual void onDataSetProfileSubActivityChanged();
    virtual void onDataSetProfileSurroundModeChanged();
    virtual void requestStoreProfilePersistency();
    virtual void requestStoreGeneralPersistency();
    virtual void processEmptyGeneralData();
    virtual void processEmptyProfileData();
    virtual void processPersistencyReady();

private:
    CAudioMngPersistence *self() { return this; }

    CHBString m_name;
    CPersistencySysCtrlClient m_client;
    CPersistenceValue *m_values[SOUND_SETTING_COUNT];
    unsigned short m_version;
};

CAudioMngPersistence::CAudioMngPersistence()
    : CAudioPersistencyClient(currentThreadName(), self()), m_name(currentThreadName()),
      m_client(m_name, this), m_version(0x1004)
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgConstructor);
    for (unsigned i = 0; i < SOUND_SETTING_COUNT; i++)
        m_values[i] = 0;
    m_values[0] = new CPersistenceValue(14);
    m_values[1] = new CPersistenceValue(1);
    m_values[2] = new CPersistenceValue(1);
    m_values[3] = new CPersistenceValue(6);
    m_values[4] = new CPersistenceValue(6);
    m_values[5] = new CPersistenceValue(7);
    m_values[6] = new CPersistenceValue(6);
    m_values[7] = new CPersistenceValue(7);
    m_values[8] = new CPersistenceValue(7);
    m_values[9] = new CPersistenceValue(1);
    m_values[10] = new CPersistenceValue(5);
    m_values[13] = new CPersistenceValue(26);
    m_values[11] = new CPersistenceValue(1);
    m_values[20] = new CPersistenceValue(2);
    m_values[21] = new CPersistenceValue(6);
    m_values[22] = new CPersistenceValue(6);
    m_values[35] = new CPersistenceValue(7);
}
