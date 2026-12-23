/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 pread64=0x0804b040 strerror=0x080491bc */
#include "cdmFiles.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

extern const char readText[] __asm__("s_0987ae20");
extern const char oKText[] __asm__("s_0987ae3c");
extern const char dumpCdmRead64Text[] __asm__("s_0987ae40");
extern const char dumpText[] __asm__("s_0987ae54");
void traceMemory(const CNavTraceChannel &channel, const void *data, int size) __asm__("FUN_09388980");

int readCdmFile(int file, void *buffer, unsigned int length, long long offset)
{
    int lastError = 0;
    int *error = __get_errno_ptr();
    *error = lastError;
    lockReader();
    int result = pread64(file, buffer, length, offset);
    unlockReader();
    lastError = *error;
    if (result < 0) {
        CDM_TRACE(cdmError, readText, file, buffer, length, result, strerror(lastError));
    } else {
        CDM_TRACE(cdmDebug, readText, file, buffer, length, result, oKText);
        if (result > 0) {
            CDM_TRACE(cdmDebug, dumpCdmRead64Text);
            traceMemory(cdmDebug, buffer, result > 64 ? 64 : result);
            CDM_TRACE(cdmDebug, dumpText);
        }
    }
    return result;
}
