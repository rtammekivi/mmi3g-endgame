/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN20CSwdlFlashStatisticsC1Ev=0x086e3288 _ZN20CSwdlFlashStatisticsD1Ev=0x086e32a4 _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 _ZN16CSwdlUpdateBlockC1Ev=0x086de010 _ZN16CSwdlUpdateBlockD1Ev=0x086de0a0 _ZN12CSwdlVersionC1Eii=0x0860f394 _ZN12CSwdlVersionD1Ev=0x0860caa4 */
#pragma interface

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

class CSwdlFlashStatistics {
public:
    CSwdlFlashStatistics();
    ~CSwdlFlashStatistics();
    void count(int result) __asm__("FUN_086e32d8");
    int result() const __asm__("FUN_086e3330");

    int m_vtable;
    char m_ok;
    char m_failed;
    char m_retried;
    char m_skipped;
    char m_total;
};

struct CSwdlTargetInfo {
    CHBString m_name;
    int m_kind;
    int m_unit;
    int m_size;
    int m_versionOk;
    int m_sourceOk;
};

struct CSwdlTargetName {
    int m_0;
    CASWDLString m_name;
    CASWDLString name() const __asm__("FUN_08609e88");
};

class CSwdlTarget {
public:
    void updateResult() __asm__("FUN_086df3f0");
    CSwdlTargetInfo info() const __asm__("FUN_086df4dc");

    CSwdlTargetName m_name;
    unsigned char m_kind;
    int m_unit;
    int m_size;
    int m_unitCount;
    int m_sizeCount;
    CASWDLString m_source;
    CASWDLString m_version;
    int m_versionResult;
    int m_sourceResult;
    int m_result;
};

void CSwdlTarget::updateResult()
{
    CSwdlFlashStatistics statistics;
    if (m_unit || m_unitCount)
        statistics.count(m_sourceResult);
    if (m_size || m_sizeCount)
        statistics.count(m_versionResult);
    int result = statistics.result();
    m_result = result;
}

CSwdlTargetInfo CSwdlTarget::info() const
{
    CSwdlTargetInfo info;
    info.m_name = m_name.name().c_str();
    info.m_kind = m_kind;
    info.m_unit = m_unit;
    info.m_size = m_size;
    info.m_sourceOk = m_sourceResult == 0;
    info.m_versionOk = m_versionResult == 0;
    return info;
}

struct CSwdlSource {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getInt(unsigned *value);
    int getLong(unsigned long long *value) __asm__("FUN_086e7952");
};

int CSwdlSource::getLong(unsigned long long *value)
{
    unsigned high = 0;
    if (!getInt(&high))
        return 0;
    unsigned low = 0;
    if (!getInt(&low))
        return 0;
    *value = (unsigned long long)high << 32 | low;
    return 1;
}

struct CSwdlOffset {
    int get() const __asm__("FUN_0860aaf0");
    int readInt(const unsigned char *data) const __asm__("FUN_086df120");
};

int CSwdlOffset::readInt(const unsigned char *data) const
{
    int value = 0;
    value += data[get() + 3] << 24;
    value += data[get() + 2] << 16;
    value += data[get() + 1] << 8;
    value += data[get()];
    return value;
}

class CSwdlUpdateBlock {
public:
    CSwdlUpdateBlock();
    ~CSwdlUpdateBlock();
    int read(int size, int offset, int count, int *value) __asm__("FUN_086ded08");
    CHBString m_device;
    CHBString m_name;
};

int findSection(const void *data, int id) __asm__("FUN_086db5b8");

int sectionEnd(const void *data, int id, int offset) __asm__("FUN_086db800");
int sectionEnd(const void *data, int id, int offset)
{
    int section = findSection(data, id);
    if (section == -1)
        return -1;
    int value = 0;
    CSwdlUpdateBlock block;
    if (block.read(12, offset + section, 4, &value))
        return -1;
    return section + 4;
}

class CSwdlVersion {
public:
    CSwdlVersion(int major, int minor);
    ~CSwdlVersion();
    int m_data[7];
};

struct CSwdlDevice {
    int m_0[6];
    void *m_mutex;
    CASWDLString versionText(const CASWDLString &name, int kind, const CSwdlVersion &fallback) __asm__("FUN_086e1008");
    CASWDLString defaultVersion(const CASWDLString &name, int kind) __asm__("FUN_086e149c");
    CASWDLString partVersion(int unit, int kind, int part, const CASWDLString &section) __asm__("FUN_086e1510");
    CASWDLString applicationVersion(int unit, int kind, int part) __asm__("FUN_086e1760");
    CASWDLString bootloaderVersion(int unit, int kind, int part) __asm__("FUN_086e17e0");
};

CASWDLString CSwdlDevice::defaultVersion(const CASWDLString &name, int kind)
{
    CSwdlDeviceLock lock(m_mutex);
    return versionText(name, kind, CSwdlVersion(1, 1));
}

extern const char s_application[] __asm__("s_095cde00");
extern const char s_bootloader[] __asm__("s_095cde0c");

CASWDLString CSwdlDevice::applicationVersion(int unit, int kind, int part)
{
    CSwdlDeviceLock lock(m_mutex);
    return partVersion(unit, kind, part, CASWDLString(s_application));
}

CASWDLString CSwdlDevice::bootloaderVersion(int unit, int kind, int part)
{
    CSwdlDeviceLock lock(m_mutex);
    return partVersion(unit, kind, part, CASWDLString(s_bootloader));
}

extern const short *s_tolower __asm__("d_09a610ec");
extern const short *s_toupper __asm__("d_09a610f8");

CASWDLString toLower(const CASWDLString &text) __asm__("FUN_086e34c8");
CASWDLString toLower(const CASWDLString &text)
{
    char *buffer = new char[text.m_text.length() + 1];
    strcpy(buffer, text.m_text.c_str());
    for (char *p = buffer; *p; p++)
        *p = s_tolower[*p];
    CASWDLString result(buffer);
    delete[] buffer;
    return result;
}

CASWDLString toUpper(const CASWDLString &text) __asm__("FUN_086e353c");
CASWDLString toUpper(const CASWDLString &text)
{
    char *buffer = new char[text.m_text.length() + 1];
    strcpy(buffer, text.m_text.c_str());
    for (char *p = buffer; *p; p++)
        *p = s_toupper[*p];
    CASWDLString result(buffer);
    delete[] buffer;
    return result;
}

CASWDLString flashDevice() __asm__("FUN_086ec264");
struct CASWDLPath : CASWDLString {
    CASWDLString &append(const CASWDLString &text) __asm__("FUN_08609cd4");
};

CASWDLString filePath(const char *name) __asm__("FUN_086ec2c8");
CASWDLString filePath(const char *name)
{
    CASWDLString path = flashDevice();
    if (name && *name == '/')
        ((CASWDLPath &)path).append(CASWDLString(name + 1));
    else
        ((CASWDLPath &)path).append(CASWDLString(name));
    return path;
}

int renameFile(const char *from, const char *to) __asm__("FUN_086ea25c");

int renameEntry(void *, const char *from, const char *to) __asm__("FUN_086ec338");
int renameEntry(void *, const char *from, const char *to)
{
    int error = renameFile(filePath(from).c_str(), filePath(to).c_str());
    return error == 0 ? 1 : -1;
}

int moveEntry(void *, const char *from, const char *to) __asm__("FUN_086ec3ac");
int moveEntry(void *, const char *from, const char *to)
{
    int error = renameFile(filePath(from).c_str(), filePath(to).c_str());
    return error == 0 ? 1 : -1;
}

CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
extern const char s_versionPath[] __asm__("s_095c9e24");
extern const char s_versionSuffix[] __asm__("s_095c9e34");

CASWDLString versionFile(void *, const CASWDLString &name) __asm__("FUN_086d1b00");
CASWDLString versionFile(void *, const CASWDLString &name)
{
    return CASWDLString(s_versionPath) + name + CASWDLString(s_versionSuffix);
}

extern CHBString s_flashDeviceName __asm__("d_09ce57c8");
extern const char s_fs0[] __asm__("s_095cd180");
extern const char s_blockName[] __asm__("s_095cd18c");
extern const CHBTraceInfo s_blockTrace __asm__("d_09ce5838");
extern short s_blockCount __asm__("d_09a394f6");

CSwdlUpdateBlock::CSwdlUpdateBlock()
    : m_device(s_flashDeviceName.length() == 0 ? CHBString(s_fs0) : s_flashDeviceName)
{
    CHBTrace trace(&s_blockTrace);
    m_name.format(s_blockName, ++s_blockCount);
}

extern const CHBTraceInfo s_eraseTrace __asm__("d_09ce5808");
extern const char s_eraseRetry[] __asm__("s_095cd8b0");

struct CGSwdlFlashEraser {
    int eraseOnce(int from, int size) __asm__("FUN_086deb7c");
    int erase(int from, int size) __asm__("FUN_086dec8c");
};

int CGSwdlFlashEraser::erase(int from, int size)
{
    int error;
    CHBTrace trace(&s_eraseTrace);
    for (signed char i = 0; i < 10; i++) {
        error = eraseOnce(from, size);
        if (!error)
            break;
        trace.info(s_eraseRetry);
    }
    return error;
}
