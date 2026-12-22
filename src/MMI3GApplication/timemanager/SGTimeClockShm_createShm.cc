/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strcmp=0x0804bcd4 shm_open=0x080493d0 __get_errno_ptr=0x0804acc0 mmap=0x0804a240 close=0x0804d12c */
#include "CHBTrace.h"

extern "C" int strcmp(const char *a, const char *b);
extern "C" int shm_open(const char *name, int flags, unsigned mode);
extern "C" int *__get_errno_ptr();
extern "C" int shm_ctl_special(int fd, int flags, unsigned long long paddr, unsigned long long size) __asm__("FUN_0804b008");
extern "C" void *mmap(void *address, unsigned size, int protection, int flags, int fd, int offset);
extern "C" int close(int fd);

extern const CHBTraceInfo clockShmTrace __asm__("d_09d08c4c");
extern const char clockShmPath[] __asm__("s_0955b2f8");
extern const char emptyPath[] __asm__("d_0971cf24");
extern const char creationFailed[] __asm__("s_0971cf28");
extern const char alreadyExists[] __asm__("s_0971cf60");
extern const char mapFailed[] __asm__("s_0971cf94");
extern const char growFailed[] __asm__("s_0971cfd0");
extern const char connectFailed[] __asm__("s_0971d00c");
extern const char noPath[] __asm__("s_0971d048");
extern const unsigned short clockShmMinor __asm__("d_0955b2f4");
extern const unsigned short clockShmMajor __asm__("d_0955b2f6");

struct SGTimeClockShmData {
    unsigned short m_major;
    unsigned short m_minor;
    int m_4;
    int m_8;
    int m_c;
};

extern SGTimeClockShmData *clockShm __asm__("d_09d08c48");

static inline int isFailed(int result)
{
    return result == -1;
}

class SGTimeClockShm {
public:
    static int createShm() __asm__("FUN_089c6018");
};

int SGTimeClockShm::createShm()
{
    int result = 0;
    CHBTrace trace(&clockShmTrace);
    clockShm = 0;
    do {
        if (strcmp(clockShmPath, emptyPath) != 0) {
            int exists = 0;
            int fd = shm_open(clockShmPath, 0x502, 0666);
            if (fd == -1) {
                if (*__get_errno_ptr() == 17) {
                    trace.info(alreadyExists);
                    fd = shm_open(clockShmPath, 2, 0666);
                    exists = 1;
                } else
                    trace.error(creationFailed);
            }
            if (fd != -1) {
                if (!exists)
                    result = shm_ctl_special(fd, 1, 0, 16);
                if (!isFailed(result)) {
                    clockShm = static_cast<SGTimeClockShmData *>(mmap(0, 16, 0x300, 1, fd, 0));
                    if (clockShm == reinterpret_cast<SGTimeClockShmData *>(-1)) {
                        trace.error(mapFailed);
                        result = -1;
                        clockShm = 0;
                    }
                } else
                    trace.error(growFailed);
            } else {
                trace.error(connectFailed);
                result = -1;
                break;
            }
            close(fd);
            if (result != -1 && clockShm) {
                clockShm->m_major = clockShmMajor;
                clockShm->m_minor = clockShmMinor;
                clockShm->m_4 = 0;
                clockShm->m_8 = 0;
                clockShm->m_c = 0;
            }
        } else {
            trace.error(noPath);
            result = -1;
        }
    } while (0);
    return result;
}
