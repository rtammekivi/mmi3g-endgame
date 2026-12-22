/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CASWDLFileCopy.h"
#include "CHBTrace.h"

extern "C" {
void *mapMemory(void *address, unsigned size, int protection, int flags, int file, int offset) __asm__("FUN_086e96dc");
int memoryOffset(const void *address, int file, unsigned size, long long *offset, unsigned *contiguous) __asm__("FUN_086e9824");
int unmapMemory(void *address, unsigned size) __asm__("FUN_086e9968");
int deviceControl(int file, int command, void *data, unsigned size, int *result) __asm__("FUN_086e8bdc");
int *errorNumber() __asm__("FUN_0804acc0");
}

extern const char sPregrowFailedLength[] __asm__("s_095b1afc");
extern const char sMmapFailed[] __asm__("s_095b1b1c");
extern const char sMemOffset64Failed[] __asm__("s_095b1b30");
extern const char sCheckingWRITE[] __asm__("s_095b1b4c");
extern const char sCheckingREAD[] __asm__("s_095b1b5c");
extern const char sSupportsDioMapFailedFor[] __asm__("s_095b1b7c");
extern const char sTarget[] __asm__("s_095b1b6c");
extern const char sSource[] __asm__("s_095b1b74");
extern const char sSupportsDioMemOffsetFailedFor[] __asm__("s_095b1ba4");
extern const char sSupportsDioFailedFor[] __asm__("s_095b1bd0");
extern const CHBTraceInfo copyTrace __asm__("d_09ce3660");

int CASWDLFileCopy::pregrow(int file, long long length)
{
    CHBTrace trace(&copyTrace);
    long long size = length;
    int result = deviceControl(file, 0x8008020e, &size, 8, 0);
    if (result) {
        trace.warning(sPregrowFailedLength, result, length);
        *errorNumber() = result;
        return -1;
    }
    return 0;
}

int CASWDLFileCopy::mapBuffer(CSwdlDirectIoBuffer &buffer)
{
    CHBTrace trace(&copyTrace);
    if (buffer.m_isMapped)
        return 1;
    buffer.m_address = mapMemory(0, 0x10000, 0xb00, 0xb0002, -1, 0);
    if (buffer.m_address == (void *)-1) {
        trace.error(sMmapFailed, *errorNumber());
        return 0;
    }
    if (memoryOffset(buffer.m_address, -1, 0x10000, &buffer.m_physicalAddress, 0) == -1) {
        trace.error(sMemOffset64Failed, *errorNumber());
        unmapMemory(buffer.m_address, 0x10000);
        return 0;
    }
    buffer.m_isMapped = 1;
    return 1;
}

int supportsDirectIo(int file, int isWrite, unsigned size) __asm__("FUN_0864ce68");
int supportsDirectIo(int file, int isWrite, unsigned size)
{
    CHBTrace trace(&copyTrace);
    trace.info(isWrite ? sCheckingWRITE : sCheckingREAD);
    void *address = mapMemory(0, size, isWrite ? 0xb00 : 0x900, 0xb0000, -1, 0);
    if (address == (void *)-1) {
        trace.info(sSupportsDioMapFailedFor, *errorNumber(), isWrite ? sTarget : sSource);
        return 0;
    }
    CSwdlDirectIoRequest request;
    if (memoryOffset(address, -1, 1, (long long *)&request.m_physicalAddress, 0) == -1) {
        trace.info(sSupportsDioMemOffsetFailedFor, *errorNumber(), isWrite ? sTarget : sSource);
        unmapMemory(address, size);
        return 0;
    }
    request.m_flags = 1;
    request.m_position = 0;
    request.m_address = address;
    request.m_size = size;
    int result = deviceControl(file, 0x8018020f, &request, 24, 0);
    if (result) {
        trace.info(sSupportsDioFailedFor, result, *errorNumber(), isWrite ? sTarget : sSource);
        *errorNumber() = result;
        unmapMemory(address, size);
        return 0;
    }
    unmapMemory(address, size);
    return 1;
}
