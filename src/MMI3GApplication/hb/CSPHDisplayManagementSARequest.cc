/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9SAIntListD1Ev=0x080728e0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN30CSPHDisplayManagementSARequestC1Ev=0x090c7958 _ZN30CSPHDisplayManagementSARequestD1Ev=0x090c7984 _ZN8SAScreenC1Ev=0x090c792c _ZN12SAScreenListC1Ei=0x090c79b0 _ZN12SAScreenListD1Ev=0x088e4b2c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7f08c");
extern const char sourceFile[] __asm__("s_099aab64");
extern const char unknownRequest[] __asm__("s_099abc5c");

struct SAIntList {
    ~SAIntList();

    int m_0[4];
};

struct SAScreen {
    SAScreen();
    int m_0;
    SAIntList m_4;
};

struct SAScreenList {
    SAScreenList(int count);
    ~SAScreenList();
    SAScreenList &operator=(const SAScreenList &other) __asm__("FUN_090c7bb0");
    void append(const SAScreen &item) __asm__("FUN_088e553c");

    int m_0[8];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readString(CHBString &value) __asm__("FUN_08703df4");
    void readScreen(SAScreen &value) __asm__("FUN_090c7a4c");
};

struct CSPHDisplayManagementSARequest {
    CSPHDisplayManagementSARequest();
    ~CSPHDisplayManagementSARequest();
    void send() __asm__("FUN_090c7db8");

    short m_0;
    short m_2;
    char m_pad4[4];
    SAScreenList m_8;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    CHBString m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
};

class CSPHDisplayManagementSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_090c7dd8");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHDisplayManagementSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(828, sourceFile);
    short type = stream->m_type;
    CSPHDisplayManagementSARequest request;
    CSPHDisplayManagementSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SAScreenList list(count);
        for (int i = 0; i < count; ++i) {
            SAScreen item;
            stream->readScreen(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(item);
        }
        request.m_8 = list;
    } else if (type == 1001) {
        stream->readInt(request.m_40);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_44);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_48 = value;
        stream->readInt(request.m_52);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_56);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1003) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_60 = value;
        stream->readInt(request.m_64);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_68);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_72);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1004) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_76 = value;
        stream->readInt(request.m_80);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_84);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_88);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1005) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_92 = value;
    } else if (type == 1006) {
        stream->readInt(request.m_96);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_100);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1007) {
        stream->readInt(request.m_104);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1008) {
        stream->readInt(request.m_108);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1009) {
        stream->readInt(request.m_112);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_116 = value;
    } else if (type == 1010) {
        stream->readInt(request.m_120);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1011) {
        stream->readInt(request.m_124);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_128);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1012) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_132 = value;
        stream->readInt(request.m_136);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1013) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_140 = value;
    } else if (type == 1014) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_144 = value;
        stream->readInt(request.m_148);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1015) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_152 = value;
    } else if (type == 1016) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_156 = value;
        stream->readInt(request.m_160);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1017) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_164 = value;
    } else if (type == 1018) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_168 = value;
        stream->readInt(request.m_172);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1019) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_176 = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
