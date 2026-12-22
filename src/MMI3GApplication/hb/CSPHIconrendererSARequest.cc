/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7dd4c");
extern const char sourceFile[] __asm__("s_09985e18");
extern const char unknownRequest[] __asm__("s_09986580");

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
};

struct CSPHIconrendererSARequest {
    void send() __asm__("FUN_09052374");

    short m_client;
    short m_type;
    char m_4[4];
    int m_resourceIdForTMCEventIconValue;
    int m_resourceIdForTMCEventIconValue2;
    int m_resourceIdForPOIIconValue;
    int m_resourceIdForPOIIconValue2;
    int m_renderingInformationForRoadIconValue;
    int m_renderingInformationForRoadIconValue2;
};

class CSPHIconrendererSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_09052394");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHIconrendererSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(536, sourceFile);
    short type = stream->m_type;
    CSPHIconrendererSARequest request;
    CSPHIconrendererSARequest *message = &request;
    message->m_client = id();
    message->m_type = type;
    if (type == 1000) {
        stream->readInt(request.m_resourceIdForTMCEventIconValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_resourceIdForTMCEventIconValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1001) {
        stream->readInt(request.m_resourceIdForPOIIconValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_resourceIdForPOIIconValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        stream->readInt(request.m_renderingInformationForRoadIconValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_renderingInformationForRoadIconValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
