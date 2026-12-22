/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CSGTimeClockD1Ev=0x089c5e68 munmap=0x08049344 __get_errno_ptr=0x0804acc0 strerror=0x080491bc shm_unlink=0x0804bcb8 */
#include "CHBTrace.h"

extern "C" int munmap(void *address, unsigned size);
extern "C" int *__get_errno_ptr();
extern "C" char *strerror(int error);
extern "C" int shm_unlink(const char *name);

extern const CHBTraceInfo clockShmTrace __asm__("d_09d08c4c");
extern const char clockShmPath[] __asm__("s_0955b2f8");
extern const char unlinkFailed[] __asm__("s_0971cecc");

struct SGTimeClockShmData;

extern SGTimeClockShmData *clockShm __asm__("d_09d08c48");

class CSGTimeClock {
public:
    ~CSGTimeClock();
};

CSGTimeClock::~CSGTimeClock()
{
    CHBTrace trace(&clockShmTrace);
    if (clockShm) {
        int none = 0;
        if (munmap(clockShm, 4)) {
            int &error = *__get_errno_ptr();
            trace.error(unlinkFailed, error, strerror(error));
            error = none;
        }
        clockShm = (SGTimeClockShmData *)none;
        if (shm_unlink(clockShmPath)) {
            int &error = *__get_errno_ptr();
            trace.error(unlinkFailed, error, strerror(error));
        }
    }
}
