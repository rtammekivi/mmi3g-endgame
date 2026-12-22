/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 __udivdi3_i4=0x0804c428 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo tiPrintInfo __asm__("d_09d02314");
extern const CHBTraceInfo tiCheckSyncState __asm__("d_09d02320");
extern const CHBTraceInfo tiSetSwReleaseLog __asm__("d_09d0232c");
extern const CHBTraceInfo tiSetTrainLog __asm__("d_09d02338");
extern const char sLogTrain[] __asm__("s_096ae724");
extern const char sLogVersion[] __asm__("s_096ae734");
extern const char sTrain[] __asm__("s_096ae75c");
extern const char sVersion[] __asm__("s_096ae76c");
extern const char sSeparator[] __asm__("d_096ae794");
extern const char sNewline[] __asm__("d_096ae798");

struct FILE;
extern FILE hbStderr __asm__("d_09a61720");
int hbFprintf(FILE *f, const char *fmt, ...) __asm__("FUN_0804a7f0");
void hbLog(int module, int level, const char *fmt, ...) __asm__("FUN_08082e60");
unsigned long long hbClockTime(int id) __asm__("FUN_080807f0");

struct CSPHPersistenceData {
    const char &at(int index) const __asm__("FUN_0832be04");
    int m_0[4];
};

class CMostPayload {
public:
    CMostPayload();
    ~CMostPayload();
    int m_0[6];
};

struct CReceivedMap {
    int count;
    int m_4[6];
    int *at(int index) __asm__("FUN_0865d038");
    void set(const int &key, const int &value) __asm__("FUN_086650b4");
};

struct CSystemInfo {
    CHBString printInfo() const __asm__("FUN_088e6898");
    int isComplete() __asm__("FUN_088e6a74");
    void setRelease(int id, const CSPHPersistenceData &data) __asm__("FUN_088e6b38");
    void setTrain(int id, const CHBString &name) __asm__("FUN_088e6c5c");

    CHBString train;
    CHBString release;
    int major;
    int minor;
    int build;
    CReceivedMap received;
};

unsigned currentTimeMs() __asm__("FUN_088e6a20");
unsigned currentTimeMs()
{
    return hbClockTime(0) / 1000000;
}

unsigned elapsedSince(const unsigned &start) __asm__("FUN_088e6a4c");
unsigned elapsedSince(const unsigned &start)
{
    unsigned now = currentTimeMs();
    return start > now ? 0 : now - start;
}

CHBString CSystemInfo::printInfo() const
{
    CHBTrace t(&tiPrintInfo);
    CHBString first;
    CHBString second;
    hbLog(0, 5, sLogTrain, train.c_str());
    hbLog(0, 5, sLogVersion, release.c_str(), major, minor, build);
    hbFprintf(&hbStderr, sTrain, train.c_str());
    hbFprintf(&hbStderr, sVersion, release.c_str(), major, minor, build);
    return first + sSeparator + second + sNewline;
}

int CSystemInfo::isComplete()
{
    CHBTrace t(&tiCheckSyncState);
    int complete = 1;
    for (int i = 0; i < received.count; i++)
        if (*received.at(i) == 0)
            complete = 0;
    return complete;
}

void CSystemInfo::setRelease(int id, const CSPHPersistenceData &data)
{
    CHBTrace t(&tiSetSwReleaseLog);
    CMostPayload payload;
    char name[64];
    int length = data.at(7);
    if (length > 63)
        length = 63;
    int i;
    for (i = 0; i < length; i++)
        name[i] = data.at(i + 8);
    name[i] = 0;
    release += name;
    major = data.at(23);
    minor = data.at(35);
    build = (unsigned short)((unsigned char)data.at(47) | (unsigned char)data.at(46) << 8);
    received.set(id, 1);
    if (isComplete())
        printInfo();
}

void CSystemInfo::setTrain(int id, const CHBString &name)
{
    CHBTrace t(&tiSetTrainLog);
    train = name;
    received.set(id, 1);
    if (isComplete())
        printInfo();
}
