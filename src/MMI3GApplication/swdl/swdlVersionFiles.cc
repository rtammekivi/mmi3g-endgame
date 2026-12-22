/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 _ZN19CGetFFSStringTargetC1Ev=0x086e6200 _ZN19CGetFFSStringTargetD1Ev=0x086e6554 _ZN10CSwdlEventC1Ei=0x086b3878 _ZN10CSwdlEventD1Ev=0x086b3890 _ZN16CSwdlUpdateBlockC1Ev=0x086de010 _ZN16CSwdlUpdateBlockD1Ev=0x086de0a0 _ZN11CSwdlBufferC1EPcb=0x0860aac4 _ZN11CSwdlBufferD1Ev=0x0860cae4 */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

class CSwdlDeviceLock {
public:
    CSwdlDeviceLock(void *mutex);
    ~CSwdlDeviceLock();

    void *m_vtable;
    void *m_mutex;
};

int isEqual(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");
extern const char s_dot[] __asm__("d_095cdd10");
extern const char s_slash[] __asm__("d_095cdd14");

CASWDLString withoutPath(const CASWDLString &text) __asm__("FUN_086df184");
CASWDLString withoutPath(const CASWDLString &text)
{
    int at = text.find(CASWDLString(s_dot));
    if (at == -1) {
        at = text.find(CASWDLString(s_slash));
        if (at == -1)
            return text;
    }
    return text.mid(at + 1);
}

extern const char s_common[] __asm__("s_095cde1c");
extern const char s_true[] __asm__("s_095cde28");

struct CSwdlConfig {
    int m_0[6];
    void *m_mutex;
    CASWDLString value(const CASWDLString &section, const CASWDLString &key) __asm__("FUN_086e149c");
    int isSet(const CASWDLString &key) __asm__("FUN_086e19e4");
};

int CSwdlConfig::isSet(const CASWDLString &key)
{
    CSwdlDeviceLock lock(m_mutex);
    CASWDLString value = this->value(CASWDLString(s_common), CASWDLString(key.c_str()));
    return isEqual(CASWDLString(s_true), value);
}

class CGetFFSStringTarget {
public:
    CGetFFSStringTarget();
    ~CGetFFSStringTarget();
    int isMissing(const CASWDLString &name, int flags) __asm__("FUN_086e732c");
    char m_data[200];
};

struct CSwdlSettings {
    CSwdlConfig *config() __asm__("FUN_08677a48");
};
void *swdlApplication() __asm__("FUN_08681224");

extern const char s_clientErrorFile[] __asm__("s_095cb4b0");
extern const char s_clientError[] __asm__("s_095cb4dc");
extern const char s_deadDeviceFile[] __asm__("s_095cb4f0");
extern const char s_deadDevice[] __asm__("s_095cb51c");

bool simulateClientError() __asm__("FUN_086d6108");
bool simulateClientError()
{
    CGetFFSStringTarget target;
    if (target.isMissing(CASWDLString(s_clientErrorFile), 0))
        return true;
    if (((CSwdlSettings *)swdlApplication())->config()->isSet(CASWDLString(s_clientError)))
        return true;
    return false;
}

bool simulateDeadDevice() __asm__("FUN_086d61c4");
bool simulateDeadDevice()
{
    CGetFFSStringTarget target;
    if (target.isMissing(CASWDLString(s_deadDeviceFile), 0))
        return true;
    if (((CSwdlSettings *)swdlApplication())->config()->isSet(CASWDLString(s_deadDevice)))
        return true;
    return false;
}

extern const CHBTraceInfo s_inicTrace __asm__("d_09ce5484");
extern const char s_scriptInfo[] __asm__("s_095c9b1c");
extern const char s_startDriver[] __asm__("s_095c9b44");
extern const char s_driverScript[] __asm__("s_095c9b54");
extern const char s_scriptRunning[] __asm__("s_095c9b70");
int runCommand(const char *command) __asm__("FUN_085d08d4");

void startInicUpdate(void *) __asm__("FUN_086d1344");
void startInicUpdate(void *)
{
    CHBTrace trace(&s_inicTrace);
    CGetFFSStringTarget target;
    int running = target.isMissing(CASWDLString(s_scriptInfo), 0) ^ 1;
    if (running) {
        trace.info(s_startDriver);
        runCommand(s_driverScript);
    } else {
        trace.error(s_scriptRunning);
    }
}

extern const char s_dateLong[] __asm__("s_095c9ed0");
extern const char s_dateShort[] __asm__("s_095c9edc");
int scan(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

int packDate(const CASWDLString &text, int longForm) __asm__("FUN_086d1e54");
int packDate(const CASWDLString &text, int longForm)
{
    unsigned year = 0;
    unsigned month = 0;
    unsigned day = 0;
    CASWDLString format(longForm ? s_dateLong : s_dateShort);
    if (scan(text.c_str(), format.c_str(), &year, &month, &day) == 3)
        return (year << 9 | month << 3 | day) - 2848;
    return 1;
}

extern const char s_mainVersions[] __asm__("s_095c9e0c");
extern const char s_hgd[] __asm__("s_095c9fb0");
int strncmp(const char *a, const char *b, unsigned size) __asm__("FUN_0804b44c");

int findVersionDate(const char *data) __asm__("FUN_086d2268");
int findVersionDate(const char *data)
{
    if (!data)
        hbAssertFailed(359, s_mainVersions);
    for (int i = 0; i < 256; i++) {
        const char *p = data + i;
        if (strncmp(p, s_hgd, 4) == 0)
            return packDate(CASWDLString(p + 8), 1);
    }
    return 0;
}

class CSwdlEvent {
public:
    CSwdlEvent(int id);
    ~CSwdlEvent();
    void send() __asm__("FUN_086d845c");
    int m_data[2];
};

struct CSwdlSystemAdapter {
    int m_0[16];
    int m_40[3];
    void *m_mutex;
    int m_active;
    void stateChanged(const int &state, const int &kind) __asm__("FUN_086d847c");
};

void CSwdlSystemAdapter::stateChanged(const int &state, const int &kind)
{
    CSwdlDeviceLock lock(m_mutex);
    if (kind == 2) {
        if (m_active == 0 && state == 25) {
            CSwdlEvent(1).send();
            m_active = 1;
        } else if (m_active != 0 && state == 27) {
            m_active = 0;
            CSwdlEvent(2).send();
        }
    }
}

class CSwdlUpdateBlock {
public:
    CSwdlUpdateBlock();
    ~CSwdlUpdateBlock();
    int read(int size, int offset, int count, void *data) __asm__("FUN_086ded08");
    CHBString m_device;
    CHBString m_name;
};

class CSwdlBuffer {
public:
    CSwdlBuffer(char *data, bool owned);
    ~CSwdlBuffer();
    char *data() __asm__("FUN_0860aaf0");
    int readInt(int offset) __asm__("FUN_086df120");
    int m_data[2];
};

bool isBlockValid(void *, int offset) __asm__("FUN_086db9c0");
bool isBlockValid(void *, int offset)
{
    CSwdlUpdateBlock block;
    CSwdlBuffer buffer(new char[8], true);
    if (block.read(10, offset, 8, buffer.data()))
        return false;
    bool ok = false;
    if (buffer.readInt(0) == -1 && buffer.readInt(4) == 0x29922992)
        ok = true;
    return ok;
}

extern const CHBTraceInfo s_receivedTrace __asm__("d_09ce56f8");
extern const char s_receivedRead[] __asm__("s_095cbfa8");
extern const char s_receivedData[] __asm__("s_095cbfe4");
extern const char s_receivedFile[] __asm__("s_095cbfcc");

struct CCOMReceivedEventData {
    int m_0;
    unsigned char *m_data;
    int m_size;
    int m_c;
    int m_position;
    unsigned doRead(unsigned char *data, unsigned size) __asm__("FUN_086d897c");
};

unsigned CCOMReceivedEventData::doRead(unsigned char *data, unsigned size)
{
    unsigned count = 0;
    CHBTrace trace(&s_receivedTrace);
    trace.info(s_receivedRead, size);
    for (unsigned i = 0; i < size; i++) {
        if (m_position >= m_size) {
            hbAssertFailed(128, s_receivedFile);
            break;
        }
        data[i] = m_data[m_position];
        trace.info(s_receivedData, i, m_data[m_position]);
        m_position++;
        count++;
    }
    return count;
}
