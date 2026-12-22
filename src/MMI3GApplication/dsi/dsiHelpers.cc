/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 _ZN8CMsgViewC1EPKv=0x08701e40 _ZN8CMsgViewD1Ev=0x087021fc _ZN10CImageViewC1EPKv=0x086eb71c _ZN10CImageViewD1Ev=0x086eb648 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "libcImports.h"

struct CDSIReader {
    int m_0;
    int m_4;
    int m_size;
    int m_position;
    unsigned char *m_data;
    short readShort() __asm__("FUN_086ffc0c");
    float readFloat() __asm__("FUN_086ffc50");
    int readInt() __asm__("FUN_086ffbb4");
};

extern char s_dsiTrace[] __asm__("d_09cf5e04");
void reportDsiError(void *trace, int error) __asm__("FUN_086fb7b4");

short CDSIReader::readShort()
{
    int next = m_position + 2;
    if (next > m_size) {
        reportDsiError(s_dsiTrace, 6);
        return 0;
    }
    int high = m_data[m_position] << 8;
    int low = m_data[m_position + 1];
    m_position = next;
    return low | high;
}

struct CFloatWords {
    short m_low;
    short m_high;
    void swap() __asm__("FUN_086ff908");
};

void CFloatWords::swap()
{
    short low = m_low;
    m_low = m_high;
    m_high = low;
}

float CDSIReader::readFloat()
{
    union {
        CFloatWords words;
        float value;
        double align;
    } u;
    u.words.m_low = readShort();
    u.words.m_high = readShort();
    u.words.swap();
    return u.value;
}

int CDSIReader::readInt()
{
    int next = m_position + 4;
    if (next > m_size) {
        reportDsiError(s_dsiTrace, 6);
        return 0;
    }
    int value = m_data[m_position] << 24 | m_data[m_position + 1] << 16 | m_data[m_position + 2] << 8
        | m_data[m_position + 3];
    m_position = next;
    return value;
}

int errorOfResult(int, int result) __asm__("FUN_086fcffe");
int errorOfResult(int, int result)
{
    switch (result) {
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 0;
    }
}

static inline int validFlag(int valid)
{
    if (!valid)
        return 0;
    return 1;
}

int attributeFlags(int valid, int secured, int locked, int hidden) __asm__("FUN_086ee880");
int attributeFlags(int valid, int secured, int locked, int hidden)
{
    int flags = validFlag(valid);
    flags = secured ? flags | 0x4000 : flags;
    return locked ? flags | 0x2000 : hidden ? flags | 0x1000 : flags;
}

struct CMessagePassingChannel {
    char m_0[64];
    char m_40[28];
    const char *m_name;
    CHBString describe() const __asm__("FUN_086fc4c8");
};

extern const char s_messagePassing[] __asm__("s_095d4964");

CHBString CMessagePassingChannel::describe() const
{
    CHBString text;
    text.format(s_messagePassing, m_name);
    return text;
}

struct CSocketAddress {
    char m_0[24];
    const char *m_address;
    int m_port;
};

struct CSocketAddressList {
    CSocketAddress *&at(int index) __asm__("FUN_0805f3e4");
};

struct CDSISocketChannel {
    int m_0[13];
    CSocketAddressList m_addresses;
    CHBString describe() __asm__("FUN_086fbf14");
};

extern const char s_sockets[] __asm__("s_095d46a0");

CHBString CDSISocketChannel::describe()
{
    CHBString text;
    CSocketAddress *address = m_addresses.at(0);
    text.format(s_sockets, address->m_address, address->m_port);
    return text;
}

struct CMsgView {
    CMsgView(const void *data);
    ~CMsgView();
    char m_data[664];
};

struct CImageView {
    CImageView(const void *data);
    ~CImageView();
    char m_data[152];
};

struct CWorker {
    void run(void *job) __asm__("FUN_08083618");
};

void runMessageJob(const void **data, CWorker &worker) __asm__("FUN_086fc73c");
void runMessageJob(const void **data, CWorker &worker)
{
    CMsgView view(*data);
    worker.run(&view);
}

void runImageJob(const void **data, CWorker &worker) __asm__("FUN_086dc1dc");
void runImageJob(const void **data, CWorker &worker)
{
    CImageView view(*data);
    worker.run(&view);
}

extern const char s_serviceAdapter[] __asm__("s_095d4d18");

struct CDSIService {
    char m_0[288];
    int m_id;
};

struct CDSIServiceAdapter {
    int m_0[5];
    CDSIService *m_service;
    int m_18[25];
    int m_7c[5];
    int m_serviceId;
    void setService(CDSIService *service) __asm__("FUN_086fd5d8");
    bool isReady(int, int active) __asm__("FUN_086fd088");
    int state() __asm__("FUN_086fd060");
    CDSIService *peer() __asm__("FUN_086fd076");
};

void CDSIServiceAdapter::setService(CDSIService *service)
{
    if (!service)
        hbAssertFailed(650, s_serviceAdapter);
    m_service = service;
    m_serviceId = service->m_id;
}

extern const CHBTraceInfo s_configTrace __asm__("d_09cf5d54");
extern const char s_envValue[] __asm__("s_095d316c");
extern const char s_envDefault[] __asm__("s_095d3188");

const char *environmentValue(int, const char *name, const char *fallback) __asm__("FUN_086f9580");
const char *environmentValue(int, const char *name, const char *fallback)
{
    CHBTrace trace(&s_configTrace);
    const char *value = getenv(name);
    const char *result;
    if (value) {
        result = value;
        trace.info(s_envValue, name, result);
    } else {
        result = fallback;
        trace.info(s_envDefault, name, result);
    }
    return result;
}
