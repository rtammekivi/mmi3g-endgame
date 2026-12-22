/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CSPHSoundSARequestC1Ev=0x090f813c _ZN18CSPHSoundSARequestD1Ev=0x090f8170 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7f94c");
extern const char sourceFile[] __asm__("s_099bfa28");
extern const char unknownRequest[] __asm__("s_099c1b98");

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readShort(short &value) __asm__("FUN_086fcf04");
    void readBool(int &value) __asm__("FUN_09052b3c");
    void readString(CHBString &value) __asm__("FUN_08703df4");
};

struct CSPHSoundSARequest {
    CSPHSoundSARequest();
    ~CSPHSoundSARequest();
    void send() __asm__("FUN_090fc32c");

    short m_client;
    short m_type;
    char m_4[4];
    int m_setVolumeValue;
    short m_setVolumeValue2;
    int m_getVolumeValue;
    int m_increaseVolumeValue;
    char m_increaseVolumeValue2;
    int m_decreaseVolumeValue;
    char m_decreaseVolumeValue2;
    int m_setBassValue;
    short m_setBassValue2;
    int m_getBassValue;
    int m_increaseBassValue;
    char m_increaseBassValue2;
    int m_decreaseBassValue;
    char m_decreaseBassValue2;
    int m_setTrebleValue;
    short m_setTrebleValue2;
    int m_getTrebleValue;
    int m_increaseTrebleValue;
    char m_increaseTrebleValue2;
    int m_decreaseTrebleValue;
    char m_decreaseTrebleValue2;
    int m_setFaderValue;
    short m_setFaderValue2;
    int m_getFaderValue;
    int m_increaseFaderValue;
    char m_increaseFaderValue2;
    int m_decreaseFaderValue;
    char m_decreaseFaderValue2;
    int m_setBalanceValue;
    short m_setBalanceValue2;
    int m_getBalanceValue;
    int m_increaseBalanceValue;
    char m_increaseBalanceValue2;
    int m_decreaseBalanceValue;
    char m_decreaseBalanceValue2;
    int m_setSubwooferValue;
    short m_setSubwooferValue2;
    int m_getSubwooferValue;
    int m_setSurroundLevelValue;
    short m_setSurroundLevelValue2;
    int m_getSurroundLevelValue;
    int m_setVolumeLevelingValue;
    short m_setVolumeLevelingValue2;
    int m_getVolumeLevelingValue;
    int m_setSoundSetValue;
    int m_setSoundSetValue2;
    int m_getSoundSetValue;
    int m_setDynSoundControlValue;
    short m_setDynSoundControlValue2;
    int m_getDynSoundControlValue;
    int m_setInputGainOffsetValue;
    short m_setInputGainOffsetValue2;
    int m_getInputGainOffsetValue;
    int m_setLoweringEntertainmentValue;
    int m_setLoweringEntertainmentValue2;
    short m_setLoweringEntertainmentValue3;
    int m_getLoweringEntertainmentValue;
    int m_getLoweringEntertainmentValue2;
    int m_revertToFactorySettingsValue;
    int m_getMenuVolumeRangeValue;
    int m_getInputGainOffsetRangeValue;
    int m_setSurroundOnOffValue;
    int m_setSurroundOnOffValue2;
    int m_getMenuVolEntRangeValue;
    CHBString m_createExportFileValue;
    short m_createExportFileValue2;
    CHBString m_importFileValue;
    short m_importFileValue2;
    char m_278[2];
};

class CSPHSoundSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_090fc34c");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHSoundSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(2173, sourceFile);
    short type = stream->m_type;
    CSPHSoundSARequest request;
    CSPHSoundSARequest *message = &request;
    message->m_client = id();
    message->m_type = type;
    if (type == 1000) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setVolumeValue = value;
        stream->readShort(request.m_setVolumeValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1001) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getVolumeValue = value;
    } else if (type == 1002) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseVolumeValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseVolumeValue2 = value2;
    } else if (type == 1003) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseVolumeValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseVolumeValue2 = value2;
    } else if (type == 1004) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setBassValue = value;
        stream->readShort(request.m_setBassValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1005) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getBassValue = value;
    } else if (type == 1006) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseBassValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseBassValue2 = value2;
    } else if (type == 1007) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseBassValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseBassValue2 = value2;
    } else if (type == 1008) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setTrebleValue = value;
        stream->readShort(request.m_setTrebleValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1009) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getTrebleValue = value;
    } else if (type == 1010) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseTrebleValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseTrebleValue2 = value2;
    } else if (type == 1011) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseTrebleValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseTrebleValue2 = value2;
    } else if (type == 1012) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setFaderValue = value;
        stream->readShort(request.m_setFaderValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1013) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getFaderValue = value;
    } else if (type == 1014) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseFaderValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseFaderValue2 = value2;
    } else if (type == 1015) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseFaderValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseFaderValue2 = value2;
    } else if (type == 1016) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setBalanceValue = value;
        stream->readShort(request.m_setBalanceValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1017) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getBalanceValue = value;
    } else if (type == 1018) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseBalanceValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_increaseBalanceValue2 = value2;
    } else if (type == 1019) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseBalanceValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_decreaseBalanceValue2 = value2;
    } else if (type == 1020) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setSubwooferValue = value;
        stream->readShort(request.m_setSubwooferValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1021) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getSubwooferValue = value;
    } else if (type == 1022) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setSurroundLevelValue = value;
        stream->readShort(request.m_setSurroundLevelValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1023) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getSurroundLevelValue = value;
    } else if (type == 1024) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setVolumeLevelingValue = value;
        stream->readShort(request.m_setVolumeLevelingValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1025) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getVolumeLevelingValue = value;
    } else if (type == 1026) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setSoundSetValue = value;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setSoundSetValue2 = value2;
    } else if (type == 1027) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getSoundSetValue = value;
    } else if (type == 1028) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setDynSoundControlValue = value;
        stream->readShort(request.m_setDynSoundControlValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1029) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getDynSoundControlValue = value;
    } else if (type == 1030) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setInputGainOffsetValue = value;
        stream->readShort(request.m_setInputGainOffsetValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1031) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getInputGainOffsetValue = value;
    } else if (type == 1032) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setLoweringEntertainmentValue = value;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setLoweringEntertainmentValue2 = value2;
        stream->readShort(request.m_setLoweringEntertainmentValue3);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1033) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getLoweringEntertainmentValue = value;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getLoweringEntertainmentValue2 = value2;
    } else if (type == 1034) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_revertToFactorySettingsValue = value;
    } else if (type == 1035) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getMenuVolumeRangeValue = value;
    } else if (type == 1036) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getInputGainOffsetRangeValue = value;
    } else if (type == 1037) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setSurroundOnOffValue = value;
        stream->readBool(request.m_setSurroundOnOffValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1038) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_getMenuVolEntRangeValue = value;
    } else if (type == 1039) {
        stream->readString(request.m_createExportFileValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_createExportFileValue2 = value;
    } else if (type == 1040) {
        stream->readString(request.m_importFileValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_importFileValue2 = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
