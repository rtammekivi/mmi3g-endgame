/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CSPHSoundSAEventnwEj=0x0807e738 _ZN16CSPHSoundSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7f940");
extern const char sourceFile[] __asm__("s_099bfa28");
extern const char menuVolumeRangeResponse[] __asm__("s_099c1494");
extern const char inputGainOffsetRangeResponse[] __asm__("s_099c14d0");
extern const char surroundOnOffResponse[] __asm__("s_099c1510");
extern const char menuVolEntRangeResponse[] __asm__("s_099c1548");
extern const char updateCreateExportFileResponse[] __asm__("s_099c1584");
extern const char updateImportFileResponse[] __asm__("s_099c15c4");
extern const char loweringEntertainmentUpdate[] __asm__("s_099c1600");
extern const char volumeUpdate[] __asm__("s_099c1640");
extern const char trebleUpdate[] __asm__("s_099c1670");
extern const char bassUpdate[] __asm__("s_099c16a0");
extern const char balanceUpdate[] __asm__("s_099c16d0");
extern const char faderUpdate[] __asm__("s_099c1704");
extern const char subwooferUpdate[] __asm__("s_099c1734");
extern const char dynSoundControlUpdate[] __asm__("s_099c1768");
extern const char surroundLevelUpdate[] __asm__("s_099c17a4");
extern const char volumeLevelingUpdate[] __asm__("s_099c17dc");
extern const char soundSetUpdate[] __asm__("s_099c1814");
extern const char inputGainOffsetUpdate[] __asm__("s_099c1848");
extern const char volumeRangeUpdate[] __asm__("s_099c1884");
extern const char trebleRangeUpdate[] __asm__("s_099c18bc");
extern const char bassRangeUpdate[] __asm__("s_099c18f4");
extern const char balanceRangeUpdate[] __asm__("s_099c1928");
extern const char faderRangeUpdate[] __asm__("s_099c1960");
extern const char subwooferRangeUpdate[] __asm__("s_099c1994");
extern const char surrLevelRangeUpdate[] __asm__("s_099c19cc");
extern const char volLevelRangeUpdate[] __asm__("s_099c1a04");
extern const char mutePinStateUpdate[] __asm__("s_099c1a3c");
extern const char soundSetListUpdate[] __asm__("s_099c1a74");
extern const char activeAmplifiersUpdate[] __asm__("s_099c1aac");
extern const char currentConnectionUpdate[] __asm__("s_099c1ae8");
extern const char unknownEvent[] __asm__("s_099c1b24");

struct MenuVolumeRangeValue2 {
    int m_0[1];
};

struct LoweringEntertainment {
    int m_0[3];
};

struct Volume {
    int m_0[2];
};

struct Treble {
    int m_0[2];
};

struct Bass {
    int m_0[2];
};

struct Balance {
    int m_0[2];
};

struct Fader {
    int m_0[2];
};

struct Subwoofer {
    int m_0[2];
};

struct DynSoundControl {
    int m_0[2];
};

struct SurroundLevel {
    int m_0[2];
};

struct VolumeLeveling {
    int m_0[2];
};

struct SoundSet {
    int m_0[2];
};

struct InputGainOffset {
    int m_0[2];
};

struct SoundSetList {
    int m_0[12];
};

struct ActiveAmplifiers {
    int m_0[7];
};

struct CSPHSoundSAEvent {
    CSPHSoundSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void put(const MenuVolumeRangeValue2 &value) __asm__("FUN_090f9ca0");
    void put(const LoweringEntertainment &value) __asm__("FUN_090f9780");
    void put(const Volume &value) __asm__("FUN_090f9800");
    void put(const Treble &value) __asm__("FUN_090f986c");
    void put(const Bass &value) __asm__("FUN_090f98d8");
    void put(const Balance &value) __asm__("FUN_090f9944");
    void put(const Fader &value) __asm__("FUN_090f99b0");
    void put(const Subwoofer &value) __asm__("FUN_090f9a1c");
    void put(const DynSoundControl &value) __asm__("FUN_090f9a88");
    void put(const SurroundLevel &value) __asm__("FUN_090f9af4");
    void put(const VolumeLeveling &value) __asm__("FUN_090f9b60");
    void put(const SoundSet &value) __asm__("FUN_090f9bcc");
    void put(const InputGainOffset &value) __asm__("FUN_090f9c34");
    void put(const SoundSetList &value) __asm__("FUN_090f9d0c");
    void put(const ActiveAmplifiers &value) __asm__("FUN_090f9e14");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHSoundSAAttributes {
    char m_0[100];
    LoweringEntertainment m_loweringEntertainment;
    Volume m_volume;
    Treble m_treble;
    Bass m_bass;
    Balance m_balance;
    Fader m_fader;
    Subwoofer m_subwoofer;
    DynSoundControl m_dynSoundControl;
    SurroundLevel m_surroundLevel;
    VolumeLeveling m_volumeLeveling;
    SoundSet m_soundSet;
    InputGainOffset m_inputGainOffset;
    MenuVolumeRangeValue2 m_volumeRange;
    MenuVolumeRangeValue2 m_trebleRange;
    MenuVolumeRangeValue2 m_bassRange;
    MenuVolumeRangeValue2 m_balanceRange;
    MenuVolumeRangeValue2 m_faderRange;
    MenuVolumeRangeValue2 m_subwooferRange;
    MenuVolumeRangeValue2 m_surrLevelRange;
    MenuVolumeRangeValue2 m_volLevelRange;
    int m_mutePinState;
    SoundSetList m_soundSetList;
    ActiveAmplifiers m_activeAmplifiers;
    int m_currentConnection;
    int m_volumeValid;
    int m_trebleValid;
    int m_bassValid;
    int m_balanceValid;
    int m_faderValid;
    int m_dynSoundControlValid;
    int m_surroundLevelValid;
    int m_volumeLevelingValid;
    int m_soundSetValid;
    int m_loweringEntertainmentValid;
    int m_subwooferValid;
    int m_inputGainOffsetValid;
    int m_bassRangeValid;
    int m_balanceRangeValid;
    int m_volumeRangeValid;
    int m_trebleRangeValid;
    int m_faderRangeValid;
    int m_subwooferRangeValid;
    int m_surrLevelRangeValid;
    int m_volLevelRangeValid;
    int m_mutePinStateValid;
    int m_soundSetListValid;
    int m_activeAmplifiersValid;
    int m_currentConnectionValid;
    char m_412[24];
    int m_menuVolumeRangeResult;
    MenuVolumeRangeValue2 m_menuVolumeRangeValue2;
    int m_surroundOnOffValue2;
    int m_menuVolEntRangeResult;
    unsigned short m_updateCreateExportFileResult;
    char m_454[2];
    int m_updateCreateExportFileValue2;
};

class CSPHSoundSA {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int session(unsigned id);
    void onEvent(unsigned id) __asm__("FUN_090faf20");

private:
    const CSPHSoundSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHSoundSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHSoundSAAttributes *m_attributes;
};

static inline CSPHSoundSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHSoundSAEvent *event = new CSPHSoundSAEvent(7, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(2822, sourceFile);
    return event;
}

void CSPHSoundSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(2813, sourceFile);
    CSPHSoundSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(menuVolumeRangeResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_menuVolumeRangeResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->put(attributes()->m_menuVolumeRangeValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000001) {
        trace.info(inputGainOffsetRangeResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_menuVolumeRangeResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->put(attributes()->m_menuVolumeRangeValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(surroundOnOffResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_menuVolumeRangeResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeBool(attributes()->m_surroundOnOffValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000005) {
        trace.info(menuVolEntRangeResponse, name(), 2003);
        event->setType(4, 2003);
        event->writeInt32(attributes()->m_menuVolEntRangeResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->put(attributes()->m_menuVolumeRangeValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(updateCreateExportFileResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeInt32(attributes()->m_updateCreateExportFileResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeBool(attributes()->m_updateCreateExportFileValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000003) {
        trace.info(updateImportFileResponse, name(), 2005);
        event->setType(4, 2005);
        event->writeInt32(attributes()->m_updateCreateExportFileResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeBool(attributes()->m_updateCreateExportFileValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000009) {
        event->setType(2, 1);
        int valid = attributes()->m_loweringEntertainmentValid;
        event->put(attributes()->m_loweringEntertainment);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(loweringEntertainmentUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000000) {
        event->setType(2, 2);
        int valid = attributes()->m_volumeValid;
        event->put(attributes()->m_volume);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(volumeUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 3);
        int valid = attributes()->m_trebleValid;
        event->put(attributes()->m_treble);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(trebleUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 4);
        int valid = attributes()->m_bassValid;
        event->put(attributes()->m_bass);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(bassUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 5);
        int valid = attributes()->m_balanceValid;
        event->put(attributes()->m_balance);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(balanceUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 6);
        int valid = attributes()->m_faderValid;
        event->put(attributes()->m_fader);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(faderUpdate, name(), 6, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 7);
        int valid = attributes()->m_subwooferValid;
        event->put(attributes()->m_subwoofer);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(subwooferUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 8);
        int valid = attributes()->m_dynSoundControlValid;
        event->put(attributes()->m_dynSoundControl);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(dynSoundControlUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 9);
        int valid = attributes()->m_surroundLevelValid;
        event->put(attributes()->m_surroundLevel);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(surroundLevelUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 10);
        int valid = attributes()->m_volumeLevelingValid;
        event->put(attributes()->m_volumeLeveling);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(volumeLevelingUpdate, name(), 10, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 11);
        int valid = attributes()->m_soundSetValid;
        event->put(attributes()->m_soundSet);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(soundSetUpdate, name(), 11, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 12);
        int valid = attributes()->m_inputGainOffsetValid;
        event->put(attributes()->m_inputGainOffset);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(inputGainOffsetUpdate, name(), 12, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 13);
        int valid = attributes()->m_volumeRangeValid;
        event->put(attributes()->m_volumeRange);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(volumeRangeUpdate, name(), 13, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 14);
        int valid = attributes()->m_trebleRangeValid;
        event->put(attributes()->m_trebleRange);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(trebleRangeUpdate, name(), 14, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 15);
        int valid = attributes()->m_bassRangeValid;
        event->put(attributes()->m_bassRange);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(bassRangeUpdate, name(), 15, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 16);
        int valid = attributes()->m_balanceRangeValid;
        event->put(attributes()->m_balanceRange);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(balanceRangeUpdate, name(), 16, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 17);
        int valid = attributes()->m_faderRangeValid;
        event->put(attributes()->m_faderRange);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(faderRangeUpdate, name(), 17, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 18);
        int valid = attributes()->m_subwooferRangeValid;
        event->put(attributes()->m_subwooferRange);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(subwooferRangeUpdate, name(), 18, flag(valid));
    } else if (id == 0xc0000012) {
        event->setType(2, 19);
        int valid = attributes()->m_surrLevelRangeValid;
        event->put(attributes()->m_surrLevelRange);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(surrLevelRangeUpdate, name(), 19, flag(valid));
    } else if (id == 0xc0000013) {
        event->setType(2, 20);
        int valid = attributes()->m_volLevelRangeValid;
        event->put(attributes()->m_volLevelRange);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(volLevelRangeUpdate, name(), 20, flag(valid));
    } else if (id == 0xc0000014) {
        event->setType(2, 21);
        int valid = attributes()->m_mutePinStateValid;
        event->writeBool(attributes()->m_mutePinState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mutePinStateUpdate, name(), 21, flag(valid));
    } else if (id == 0xc0000015) {
        event->setType(2, 22);
        int valid = attributes()->m_soundSetListValid;
        event->put(attributes()->m_soundSetList);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(soundSetListUpdate, name(), 22, flag(valid));
    } else if (id == 0xc0000016) {
        event->setType(2, 23);
        int valid = attributes()->m_activeAmplifiersValid;
        event->put(attributes()->m_activeAmplifiers);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(activeAmplifiersUpdate, name(), 23, flag(valid));
    } else if (id == 0xc0000017) {
        event->setType(2, 24);
        int valid = attributes()->m_currentConnectionValid;
        event->writeInt32(attributes()->m_currentConnection);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(currentConnectionUpdate, name(), 24, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(3327, sourceFile);
    if (!send(event))
        hbAssertFailed(3329, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(3336, sourceFile);
done:
    if (event)
        event->destroy();
}
