/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16ChangeFolderItemD1Ev=0x087743ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CSPHMediaSARequestC1Ev=0x090cfaf0 _ZN18CSPHMediaSARequestD1Ev=0x090cfb1c _ZN16ChangeFolderListC1Ei=0x08777400 _ZN16ChangeFolderListD1Ev=0x08776d68 _ZN16ChangeFolderItemC1Ev=0x09077a40 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7f26c");
extern const char sourceFile[] __asm__("s_099adcf4");
extern const char unknownRequest[] __asm__("s_099afab8");

struct ChangeFolderItem {
    ChangeFolderItem();
    ~ChangeFolderItem();

    int m_0[7];
};

struct ChangeFolderList {
    ChangeFolderList(int count);
    ~ChangeFolderList();
    ChangeFolderList &operator=(const ChangeFolderList &other) __asm__("FUN_08780c34");
    void append(const ChangeFolderItem &item) __asm__("FUN_08778968");

    int m_0[10];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readBool(int &value) __asm__("FUN_09052b3c");
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readString(CHBString &value) __asm__("FUN_08703df4");
    void get(ChangeFolderItem &value) __asm__("FUN_090cea74");
};

struct CSPHMediaSARequest {
    CSPHMediaSARequest();
    ~CSPHMediaSARequest();
    void send() __asm__("FUN_090d10a8");

    short m_client;
    short m_type;
    char m_4[4];
    int m_setBrowseModeValue;
    int m_enableContentFilterValue;
    long long m_setEntryValue;
    int m_setEntryValue2;
    char m_28[4];
    int m_seekValue;
    int m_seekValue2;
    int m_skipValue;
    long long m_setActiveMediaValue;
    int m_setActiveMediaValue2;
    int m_setPlaybackModeValue;
    int m_setVideoAngleValue;
    int m_setAudioStreamValue;
    int m_setSubtitleLanguageValue;
    CHBString m_setPreferredLanguageValue;
    ChangeFolderList m_changeFolderValue;
    long long m_loadDiscValue;
    int m_loadDiscValue2;
    long long m_ejectDiscValue;
    int m_ejectDiscValue2;
    long long m_listValue;
    int m_listValue2;
    int m_listValue3;
    int m_listValue4;
    int m_executeMenuCmdValue;
    int m_setVideoNormValue;
    int m_setVideoFormatValue;
    long long m_setRatingValue;
    int m_setRatingValue2;
    int m_setParentalMLValue;
    long long m_detailInfoValue;
    int m_stillSkipValue;
    long long m_fullyQualifiedNameValue;
    char m_208[4];
    int m_resetFactorySettingsValue;
};

class CSPHMediaSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_090d10c8");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHMediaSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(2220, sourceFile);
    short type = stream->m_type;
    CSPHMediaSARequest request;
    CSPHMediaSARequest *message = &request;
    message->m_client = id();
    message->m_type = type;
    if (type == 1009) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setBrowseModeValue = value;
    } else if (type == 1008) {
        stream->readBool(request.m_enableContentFilterValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1010) {
        stream->readLong(request.m_setEntryValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_setEntryValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1011) {
    } else if (type == 1012) {
    } else if (type == 1013) {
    } else if (type == 1014) {
    } else if (type == 1015) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_seekValue = value;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_seekValue2 = value2;
    } else if (type == 1016) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_skipValue = value;
    } else if (type == 1017) {
        stream->readLong(request.m_setActiveMediaValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setActiveMediaValue2 = value;
    } else if (type == 1000) {
        stream->readInt(request.m_setPlaybackModeValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1023) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setVideoAngleValue = value;
    } else if (type == 1024) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setAudioStreamValue = value;
    } else if (type == 1026) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setSubtitleLanguageValue = value;
    } else if (type == 1001) {
        stream->readString(request.m_setPreferredLanguageValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1018) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        ChangeFolderList list(count);
        for (int i = 0; i < count; ++i) {
            ChangeFolderItem item;
            stream->get(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(item);
        }
        request.m_changeFolderValue = list;
    } else if (type == 1019) {
        stream->readLong(request.m_loadDiscValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_loadDiscValue2 = value;
    } else if (type == 1020) {
        stream->readLong(request.m_ejectDiscValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_ejectDiscValue2 = value;
    } else if (type == 1021) {
        stream->readLong(request.m_listValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_listValue2 = value;
        stream->readInt(request.m_listValue3);
        if (lockStatus(&saLock) != -1)
            return 0;
        long long value2;
        stream->readLong(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_listValue4 = value2;
    } else if (type == 1022) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_executeMenuCmdValue = value;
    } else if (type == 1002) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setVideoNormValue = value;
    } else if (type == 1025) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setVideoFormatValue = value;
    } else if (type == 1003) {
        stream->readLong(request.m_setRatingValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setRatingValue2 = value;
    } else if (type == 1004) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setParentalMLValue = value;
    } else if (type == 1027) {
        stream->readLong(request.m_detailInfoValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1029) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_stillSkipValue = value;
    } else if (type == 1005) {
        stream->readLong(request.m_fullyQualifiedNameValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1006) {
    } else if (type == 1007) {
    } else if (type == 1028) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_resetFactorySettingsValue = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
