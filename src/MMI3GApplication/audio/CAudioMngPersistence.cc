/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo tracePersistence __asm__("d_09cd918c");
extern const char msgEmptyGeneral[] __asm__("s_09496ed4");
extern const char msgEmptyProfile[] __asm__("s_09496f04");
extern const char msgVolume[] __asm__("s_09496c4c");
extern const char msgBass[] __asm__("s_09496c70");
extern const char msgTreble[] __asm__("s_09496c90");
extern const char msgBalance[] __asm__("s_09496cb4");
extern const char msgFader[] __asm__("s_09496cd8");
extern const char msgInputGain[] __asm__("s_09496cfc");
extern const char msgVolEntNav[] __asm__("s_09496d24");
extern const char msgVolEntAps[] __asm__("s_09496d4c");
extern const char msgSubwoofer[] __asm__("s_09496d74");
extern const char msgSurrLevel[] __asm__("s_09496d9c");
extern const char msgSoundSet[] __asm__("s_09496dc4");
extern const char msgDynSndCtrl[] __asm__("s_09496de8");
extern const char msgOnVolPlayMin[] __asm__("s_09496e10");
extern const char msgOnVolPlayMax[] __asm__("s_09496e38");
extern const char msgVolLevel[] __asm__("s_09496e60");
extern const char msgSubActivity[] __asm__("s_09496e84");
extern const char msgSurroundMode[] __asm__("s_09496eac");

struct CPersistenceEntry {
    int m_w[12];
};

class CAudioMngPersistence {
public:
    void onDataSetProfileVolumeChanged() __asm__("FUN_0836948c");
    void onDataSetProfileBassChanged() __asm__("FUN_083694ec");
    void onDataSetProfileTrebleChanged() __asm__("FUN_0836954c");
    void onDataSetProfileBalanceChanged() __asm__("FUN_083695b0");
    void onDataSetProfileFaderChanged() __asm__("FUN_08369614");
    void onDataSetProfileInputGainChanged() __asm__("FUN_08369678");
    void onDataSetProfileVolEntNavChanged() __asm__("FUN_083696dc");
    void onDataSetProfileVolEntApsChanged() __asm__("FUN_08369740");
    void onDataSetProfileSubwooferChanged() __asm__("FUN_083697a4");
    void onDataSetProfileSurrLevelChanged() __asm__("FUN_08369808");
    void onDataSetProfileSoundSetChanged() __asm__("FUN_0836986c");
    void onDataSetProfileDynSndCtrlChanged() __asm__("FUN_083698d0");
    void onDataSetProfileOnVolPlayMinChanged() __asm__("FUN_08369934");
    void onDataSetProfileOnVolPlayMaxChanged() __asm__("FUN_08369998");
    void onDataSetProfileVolLevelChanged() __asm__("FUN_083699fc");
    void onDataSetProfileSubActivityChanged() __asm__("FUN_08369a60");
    void onDataSetProfileSurroundModeChanged() __asm__("FUN_08369ac4");
    void processEmptyGeneralData() __asm__("FUN_08369b28");
    void processEmptyProfileData() __asm__("FUN_08369b70");
    void restore(int id, CPersistenceEntry *entry) __asm__("FUN_08368ec0");

private:
    char m_pad[76];
    CPersistenceEntry m_entries[17];
};

void CAudioMngPersistence::onDataSetProfileVolumeChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgVolume);
    restore(0, &m_entries[0]);
}

void CAudioMngPersistence::onDataSetProfileBassChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgBass);
    restore(5, &m_entries[1]);
}

void CAudioMngPersistence::onDataSetProfileTrebleChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgTreble);
    restore(6, &m_entries[2]);
}

void CAudioMngPersistence::onDataSetProfileBalanceChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgBalance);
    restore(3, &m_entries[3]);
}

void CAudioMngPersistence::onDataSetProfileFaderChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgFader);
    restore(4, &m_entries[4]);
}

void CAudioMngPersistence::onDataSetProfileInputGainChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgInputGain);
    restore(13, &m_entries[5]);
}

void CAudioMngPersistence::onDataSetProfileVolEntNavChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgVolEntNav);
    restore(2, &m_entries[6]);
}

void CAudioMngPersistence::onDataSetProfileVolEntApsChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgVolEntAps);
    restore(1, &m_entries[7]);
}

void CAudioMngPersistence::onDataSetProfileSubwooferChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgSubwoofer);
    restore(7, &m_entries[8]);
}

void CAudioMngPersistence::onDataSetProfileSurrLevelChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgSurrLevel);
    restore(8, &m_entries[9]);
}

void CAudioMngPersistence::onDataSetProfileSoundSetChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgSoundSet);
    restore(10, &m_entries[10]);
}

void CAudioMngPersistence::onDataSetProfileDynSndCtrlChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgDynSndCtrl);
    restore(11, &m_entries[11]);
}

void CAudioMngPersistence::onDataSetProfileOnVolPlayMinChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgOnVolPlayMin);
    restore(21, &m_entries[12]);
}

void CAudioMngPersistence::onDataSetProfileOnVolPlayMaxChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgOnVolPlayMax);
    restore(22, &m_entries[13]);
}

void CAudioMngPersistence::onDataSetProfileVolLevelChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgVolLevel);
    restore(9, &m_entries[14]);
}

void CAudioMngPersistence::onDataSetProfileSubActivityChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgSubActivity);
    restore(20, &m_entries[15]);
}

void CAudioMngPersistence::onDataSetProfileSurroundModeChanged()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgSurroundMode);
    restore(35, &m_entries[16]);
}

void CAudioMngPersistence::processEmptyGeneralData()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgEmptyGeneral);
}

void CAudioMngPersistence::processEmptyProfileData()
{
    CHBTrace trace(&tracePersistence);
    trace.warning(msgEmptyProfile);
}
