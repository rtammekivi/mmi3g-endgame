/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CHBTrace.h"

CHBStringIterator udFind(const CHBString &self, const CHBString &s, CHBStringIterator from) __asm__("FUN_087eba88");
CHBStringIterator udFind(const CHBString &self, const CHBString &s, CHBStringIterator from)
{
    return self.find(from, s, 0);
}

int hbListCheckIndex(const void *list, int index, int line) __asm__("FUN_080849dc");

struct ShortList {
    int m_count;
    int m_capacity;
    short *m_data;
    short m_default;
    short &at(int i) __asm__("FUN_087ec7dc");
};

short &ShortList::at(int i)
{
    if (hbListCheckIndex(this, i, 851))
        return m_data[i];
    return m_default;
}

extern "C" void *memcpy(void *dst, const void *src, unsigned n);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char udeFile[] __asm__("s_096339f0");

void udeCopyShorts(short *dst, const short *src, int n) __asm__("FUN_087ebab8");
void udeCopyShorts(short *dst, const short *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(117, udeFile);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * 2);
}

void opDeleteArr(void *p) __asm__("FUN_0807e79c");

struct CAMDataBuffer {
    int m_count;
    int m_capacity;
    short *m_data;
    void freeData() __asm__("FUN_087ec2a8");
};

void CAMDataBuffer::freeData()
{
    if (m_data)
        opDeleteArr(m_data);
    m_data = 0;
}

class CAMUserDataExportF;
class CPersistenceProxyF {
public:
    int requestGetProfileDataOfProfile(CAMUserDataExportF *client, int a, int b, int c, int d, int e, int f, int g) __asm__("FUN_09030650");
};
class CAMUserDataExportF {
public:
    int requestProfileData(int a, int b, int c, int d, int e, int f, int g) __asm__("FUN_087ebb4c");
    char m_pad[20];
    CPersistenceProxyF *m_proxy;
};
int CAMUserDataExportF::requestProfileData(int a, int b, int c, int d, int e, int f, int g)
{
    if (m_proxy)
        return m_proxy->requestGetProfileDataOfProfile(this, a, b, c, d, e, f, g);
    hbAssertFailed(0x21a, udeFile);
    return 0;
}

extern const char msgProcessEvent[] __asm__("s_09633ec0");
extern const char msgExportFailed[] __asm__("s_09633ee4");
extern const char msgImportFailed[] __asm__("s_09633f4c");
int udeTimerMatches(int id, int timer) __asm__("FUN_080949b0");
struct CAMUserDataExportE;
class CSPHSoundStubE {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void responseCreateExportFile(const void *name, const int &result);
    virtual void responseImportFile(const void *name, const int &result);
};
struct CAMOwnerE {
    CSPHSoundStubE *soundStub() { return (CSPHSoundStubE *)((char *)this + 0xe0); }
};
struct CUdeEvent {
    char m_pad[20];
    int m_id;
};
struct CAMUserDataExportE {
    void processEvent(const CUdeEvent &ev) __asm__("FUN_087ec1a8");
    char m_pad[44];
    CAMOwnerE *m_owner;
    char m_name[0x17c + 32 - 48];
    int m_importTimer;
    int m_exportTimer;
};

void CAMUserDataExportE::processEvent(const CUdeEvent &ev)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1c8);
    trace.info(msgProcessEvent);
    if (udeTimerMatches(ev.m_id, m_exportTimer)) {
        trace.error(msgExportFailed);
        if (!m_owner)
            hbAssertFailed(0x1b3, udeFile);
        else
            m_owner->soundStub()->responseCreateExportFile(m_name, 0);
    } else if (udeTimerMatches(ev.m_id, m_importTimer)) {
        trace.error(msgImportFailed);
        if (!m_owner)
            hbAssertFailed(0x1bd, udeFile);
        else
            m_owner->soundStub()->responseImportFile(m_name, 0);
    }
}
