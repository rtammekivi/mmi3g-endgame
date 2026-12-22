/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 _ZN11CTextFormatC1Eiiic=0x08c56f64 _ZN11CTextFormatD1Ev=0x08c57098 */
#define CASWDLSTRING_FROM_TEXT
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

struct CSwdlHandle {
    int isOpen() const __asm__("FUN_086edbc6");
    int get() const __asm__("FUN_086edbae");
    static CSwdlHandle *open(CSwdlHandle *handle, int fd) __asm__("FUN_086edb90");
};

extern const char s_flashBase[] __asm__("s_095cd1f4");
int writeHandle(int fd, const void *data, int size) __asm__("FUN_086e9d08");
int openFile(const char *name, int flags, int mode) __asm__("FUN_086e86f4");

class CGSwdlFlashBase {
public:
    bool write(const CSwdlHandle &handle, int size, const void *data, int *done) __asm__("FUN_086de348");
};

bool CGSwdlFlashBase::write(const CSwdlHandle &handle, int size, const void *data, int *done)
{
    bool ok = false;
    if (!handle.isOpen())
        hbAssertFailed(761, s_flashBase);
    if (!handle.isOpen())
        return false;
    int count = writeHandle(handle.get(), data, size);
    *done = count;
    int valid = count != -1, complete = size == count;
    if (valid & complete)
        ok = true;
    return ok;
}

struct CSwdlPart {
    CASWDLString m_name;
    CASWDLString m_version;
};

struct CSwdlPartList {
    int count() __asm__("FUN_086df6f4");
    void *position(int index) __asm__("FUN_086dfa90");
    void *next(int index) __asm__("FUN_086dfdb8");
};

CSwdlPart &partAt(void *position) __asm__("FUN_086df69c");
int isEqual(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");
extern const char s_noPart[] __asm__("d_095cdd80");

struct CSwdlDevice {
    int m_0;
    CSwdlPartList m_parts;
    int m_8[4];
    void *m_mutex;
    CASWDLString partName(int index) __asm__("FUN_086dfaa8");
    CASWDLString partVersion(int index) __asm__("FUN_086dfb38");
    int partIndex(const CASWDLString &name) __asm__("FUN_086dfdd0");
};

CASWDLString CSwdlDevice::partName(int index)
{
    CSwdlDeviceLock lock(m_mutex);
    if (index >= 0 && index < m_parts.count())
        return partAt(m_parts.position(index)).m_name;
    return CASWDLString(s_noPart);
}

CASWDLString CSwdlDevice::partVersion(int index)
{
    CSwdlDeviceLock lock(m_mutex);
    if (index >= 0 && index < m_parts.count())
        return partAt(m_parts.position(index)).m_version;
    return CASWDLString(s_noPart);
}

int CSwdlDevice::partIndex(const CASWDLString &name)
{
    CSwdlDeviceLock lock(m_mutex);
    int count = m_parts.count();
    for (int i = 0; i < count; i++) {
        if (isEqual(name, partAt(m_parts.next(i)).m_name))
            return i;
    }
    return -1;
}

CASWDLString middle(const CASWDLString &text, int from, int to) __asm__("FUN_08609bb0");

int hasTextAt(const CASWDLString &text, const CASWDLString &part, unsigned at) __asm__("FUN_086e35b0");
int hasTextAt(const CASWDLString &text, const CASWDLString &part, unsigned at)
{
    unsigned end = part.length() + at;
    if (end > (unsigned)text.length())
        return 0;
    if (text.length() == 0 && part.length() == 0)
        return 1;
    return isEqual(middle(text, at, end), part);
}

extern char s_flashDeviceMutex[] __asm__("d_09cf5908");
CASWDLString filePath(const char *name) __asm__("FUN_086ec2c8");

struct CSwdlOpenFiles {
    int find(const CASWDLString &name) __asm__("FUN_086ec808");
    void **at(int index) __asm__("FUN_086ec684");
};

struct CSwdlFileTable {
    int m_0;
    CSwdlOpenFiles m_files;
    void *open(const char *name) __asm__("FUN_086ec84c");
};

void *CSwdlFileTable::open(const char *name)
{
    CSwdlDeviceLock lock(s_flashDeviceMutex);
    CASWDLString path = filePath(name);
    int index = m_files.find(path);
    if (index == -1)
        return 0;
    return *m_files.at(index);
}

struct CSwdlSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int put(unsigned char value);
    virtual void v4();
    virtual void v5();
    virtual int putInt(int value);
    int putLong(unsigned value) __asm__("FUN_086e48cc");
    int m_4[10];
    CASWDLString m_name;
};

int CSwdlSink::putLong(unsigned value)
{
    int ok = 1;
    if (!m_name.isEmpty()) {
        if (!put(value >> 24) || !put(value >> 16) || !put(value >> 8) || !put(value))
            ok = 0;
    }
    return ok;
}
