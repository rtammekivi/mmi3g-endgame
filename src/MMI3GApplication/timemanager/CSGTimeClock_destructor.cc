/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CSGTimeClockD1Ev=0x089c5e68 munmap=0x08049344 shm_unlink=0x0804bcb8 strerror=0x080491bc __get_errno_ptr=0x0804acc0 */
#include "CHBTrace.h"

extern "C" int munmap(void *address, unsigned size);
extern "C" int shm_unlink(const char *name);
extern "C" char *strerror(int error);
extern "C" int *__get_errno_ptr();

#define errno (*__get_errno_ptr())

struct SGTimeClockShmData {
    int m_offset;
};

extern SGTimeClockShmData *clockShm __asm__("d_09d08c48");
extern const CHBTraceInfo clockShmTrace __asm__("d_09d08c4c");
extern const char clockShmPath[] __asm__("s_0955b2f8");
extern const char textUnlinkError[] __asm__("s_0971cecc");

class CSGTimeClock {
public:
    ~CSGTimeClock();

private:
    int m_result;
};

CSGTimeClock::~CSGTimeClock()
{
    CHBTrace trace(&clockShmTrace);
    if (clockShm) {
        SGTimeClockShmData *none = 0;
        if (munmap(clockShm, sizeof *clockShm)) {
            int &error = errno;
            trace.error(textUnlinkError, error, strerror(error));
            error = 0;
        }
        clockShm = none;
        if (shm_unlink(clockShmPath)) {
            int &error = errno;
            trace.error(textUnlinkError, error, strerror(error));
        }
    }
}
