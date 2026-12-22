/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 _ZN14CSwdlImageInfoC1EPKv=0x086eb71c _ZN14CSwdlImageInfoD1Ev=0x086eb648 */
#include "CASWDLString.h"
#include "libcImports.h"

class CSwdlDeviceLock {
public:
    CSwdlDeviceLock(void *mutex);
    ~CSwdlDeviceLock();

    void *m_vtable;
    void *m_mutex;
};

extern int s_flashUsers __asm__("d_09a39520");
extern int s_flashLockUsers __asm__("d_09a3951c");
extern char s_usersMutex[] __asm__("d_09cf588c");
extern char s_flashMutex[] __asm__("d_09cf5884");
extern char s_flashLockMutex[] __asm__("d_09cf587c");
void destroyMutex(void *mutex) __asm__("FUN_0807c6cc");

void releaseFlashAccess() __asm__("FUN_086e2ee8");
void releaseFlashAccess()
{
    CSwdlDeviceLock lock(s_usersMutex);
    if (--s_flashUsers == 0)
        destroyMutex(s_flashMutex);
}

void releaseFlashLock() __asm__("FUN_086e2fec");
void releaseFlashLock()
{
    CSwdlDeviceLock lock(s_usersMutex);
    if (--s_flashLockUsers == 0)
        destroyMutex(s_flashLockMutex);
}

char characterAt(const CASWDLString &text, unsigned index) __asm__("FUN_086e3694");
char characterAt(const CASWDLString &text, unsigned index)
{
    if (index > (unsigned)text.m_text.length())
        return 0;
    return *text.mid(index).c_str();
}

struct CSwdlResult {
    CSwdlResult &operator=(int state) __asm__("FUN_086e4020");
    int m_0;
    int m_4;
    int m_code;
};

CSwdlResult &CSwdlResult::operator=(int state)
{
    if (state == 1)
        m_code = 2;
    else if (state == 2)
        m_code = 3;
    else if (state == 0)
        m_code = 7;
    else
        m_code = 0;
    return *this;
}

int endsWith(const CASWDLString &text, const CASWDLString &end) __asm__("FUN_086e3630");
int endsWith(const CASWDLString &text, const CASWDLString &end)
{
    if (end.isEmpty())
        return 1;
    int at = text.find(end);
    return at >= 0 && at == text.length() - end.length();
}

struct CSwdlHandle {
    int isOpen() const __asm__("FUN_086edbc6");
    int get() const __asm__("FUN_086edbae");
};

int syncHandle(int fd) __asm__("FUN_086e8aac");
int seekHandle(int fd, int offset, int whence) __asm__("FUN_086e9bd0");
int readHandle(int fd, void *data, int size) __asm__("FUN_086e9e94");

class CGSwdlFlashBase {
public:
    bool sync(const CSwdlHandle &handle) __asm__("FUN_086de29c");
    bool seek(const CSwdlHandle &handle, int offset, int whence) __asm__("FUN_086de3cc");
    bool read(const CSwdlHandle &handle, int size, void *data, int *done) __asm__("FUN_086de2e4");
};

bool CGSwdlFlashBase::sync(const CSwdlHandle &handle)
{
    bool ok = false;
    if (!handle.isOpen())
        return false;
    if (syncHandle(handle.get()) != -1)
        ok = true;
    return ok;
}

bool CGSwdlFlashBase::seek(const CSwdlHandle &handle, int offset, int whence)
{
    bool ok = false;
    if (!handle.isOpen())
        return false;
    if (seekHandle(handle.get(), offset, whence) != -1)
        ok = true;
    return ok;
}

bool CGSwdlFlashBase::read(const CSwdlHandle &handle, int size, void *data, int *done)
{
    bool ok = false;
    if (!handle.isOpen())
        return ok;
    int count = readHandle(handle.get(), data, size);
    *done = count;
    int valid = count != -1, complete = size == count;
    if (valid & complete)
        ok = true;
    return ok;
}

struct CSwdlByteSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int put(unsigned char value);
    int putWord(unsigned value) __asm__("FUN_086e44bc");
};

int CSwdlByteSink::putWord(unsigned value)
{
    if (!put(value >> 8))
        return 0;
    if (!put(value))
        return 0;
    return 1;
}

int hashFile(const char *name) __asm__("FUN_086ea12c");
CASWDLString fileName(const void *entry) __asm__("FUN_086ec2c8");

int checkFile(int, const void *entry) __asm__("FUN_086ec420");
int checkFile(int, const void *entry)
{
    int hash = hashFile(fileName(entry).c_str());
    return hash == 0 ? 1 : -1;
}

void *openStream(void *self, const void *entry) __asm__("FUN_086ec84c");
int writeStream(const void *data, int size, int count, void *stream) __asm__("FUN_086e7e40");

int writeEntry(void *self, const void *entry, const void *data, int size) __asm__("FUN_086ec9b4");
int writeEntry(void *self, const void *entry, const void *data, int size)
{
    void *stream = openStream(self, entry);
    if (!stream)
        return -1;
    if (writeStream(data, 1, size, stream) != size)
        return -1;
    return size;
}

CHBString entryKey(const void *entry) __asm__("FUN_086ed188");

struct CSwdlJobMap {
    void add(const CHBString &key, const int &value) __asm__("FUN_08620b88");
    void *find(const CHBString &key) __asm__("FUN_0861eab8");
    void remove(void *position) __asm__("FUN_086a2c88");
    int *at(void *position) __asm__("FUN_0861e1ac");
};

struct CSwdlJobTable {
    void add(const void *entry, int value) __asm__("FUN_086eaff0");
    void remove(const void *entry) __asm__("FUN_086eae7c");
    int get(const void *entry) __asm__("FUN_086eab68");
    int m_0[17];
    CSwdlJobMap m_jobs;
};

void CSwdlJobTable::add(const void *entry, int value)
{
    m_jobs.add(entryKey(entry), value);
}

void CSwdlJobTable::remove(const void *entry)
{
    void *position = m_jobs.find(entryKey(entry));
    m_jobs.remove(position);
}

int CSwdlJobTable::get(const void *entry)
{
    void *position = m_jobs.find(entryKey(entry));
    return *m_jobs.at(position);
}

extern char s_flashDevice[] __asm__("d_09a39524");
extern char s_flashDeviceMutex[] __asm__("d_09cf5908");
extern const char s_defaultDevice[] __asm__("d_095cf30c");

CASWDLString flashDevice() __asm__("FUN_086ec264");
CASWDLString flashDevice()
{
    if (strlen(s_flashDevice) == 0) {
        CSwdlDeviceLock lock(s_flashDeviceMutex);
        strcpy(s_flashDevice, s_defaultDevice);
    }
    return CASWDLString(s_flashDevice);
}
