/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CTmcSharedMemoryReadernwEj=0x0807e738 _ZN22CTmcSharedMemoryReaderC1Ev=0x080f8c08 */
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" int *__get_errno_ptr() __asm__("FUN_0804acc0") __attribute__((const));
extern "C" const char *errorText(int error) __asm__("FUN_080491bc");
extern "C" int openSharedMemory(const char *path, int flags, int mode) __asm__("FUN_080493d0");
extern "C" void *mapMemory(void *address, unsigned length, int protection, int flags, int file, int offset)
    __asm__("FUN_0804a240");
int hbGetPid() __asm__("FUN_0808085c");

enum { READ_WRITE = 2, ALL_ACCESS = 0777, PROTECTION_READ_WRITE = 0x300, SHARED = 1 };

class CTmcSharedMemoryReader {
public:
    static void *operator new(unsigned size) throw();
    CTmcSharedMemoryReader();
    virtual ~CTmcSharedMemoryReader();
    int initialize(void *address, unsigned length) __asm__("FUN_080fb608");
    int version(int &major, int &minor) const __asm__("FUN_080fb64a");

private:
    int m_4[5];
};

class CTmcSharedMemoryFactory {
public:
    CTmcSharedMemoryReader *attach(int address, int length, int pid, const CHBString &path, int offset)
        __asm__("FUN_080dfc08");

private:
    void reportError(const CHBString &path) __asm__("FUN_080dfcc8");
    CTmcSharedMemoryReader *createReader(void *address, const CHBString &path, int length) __asm__("FUN_080dfd24");
};

extern const CHBTraceInfo traceFactory __asm__("d_09a6c88c");
extern const char s_mapFailed[] __asm__("s_093e3e48");
extern const char s_mapped[] __asm__("s_093e3e6c");
extern const char s_version[] __asm__("s_093e3e94");
extern const char s_noVersion[] __asm__("s_093e3ebc");
extern const char s_notInitialized[] __asm__("s_093e3ee4");

CTmcSharedMemoryReader *CTmcSharedMemoryFactory::attach(int address, int length, int pid, const CHBString &path, int offset)
{
    void *memory = (void *)address;
    if (pid != hbGetPid()) {
        int file = openSharedMemory(path.c_str(), READ_WRITE, ALL_ACCESS);
        if (file == -1) {
            reportError(path);
            return 0;
        }
        memory = mapMemory(0, length, PROTECTION_READ_WRITE, SHARED, file, 0);
        if (memory == (void *)-1)
            memory = 0;
    }
    return createReader(memory, path, length);
}

CTmcSharedMemoryReader *CTmcSharedMemoryFactory::createReader(void *address, const CHBString &path, int length)
{
    CTmcSharedMemoryReader *reader = 0;
    CHBTrace trace(&traceFactory);
    if (!address) {
        trace.warning(s_mapFailed, path.c_str(), errorText(*__get_errno_ptr()));
    } else {
        trace.info(s_mapped, address);
        reader = new CTmcSharedMemoryReader;
        if (reader && reader->initialize(address, length)) {
            int major = 0;
            int minor = 0;
            if (reader->version(major, minor))
                trace.info(s_version, major, minor);
            else
                trace.warning(s_noVersion);
        } else {
            trace.warning(s_notInitialized);
        }
    }
    return reader;
}
