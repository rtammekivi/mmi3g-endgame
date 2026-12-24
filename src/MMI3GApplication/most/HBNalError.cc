/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

enum {
    NSR_E_INIC_VERSION = 0x8200,
    NSR_E_REATTACH = 0x8300,
    NSR_E_NO_COMM = 0x8400,
    NSR_E_INIT_TIMEOUT = 0xc304,
    NSR_E_BIST_MEMORY = 0xc281,
    NSR_E_BIST_PCODE = 0xc283,
    NSR_E_BIST_SEGMENT = 0xc403,
    NSR_E_INVALID_SEG_MODE_CONFIG = 0xc401,
    NSR_E_SEG_MODE_CONFLICT = 0xc402,
    NSR_E_INVALID_REMOTE_ACCESS_CONFIG = 0xc101,
    NSR_E_INVALID_PRIORITY = 0xc001,
    NSR_E_INVALID_RETRY_CONFIG = 0xc002,
    NSR_EI_RESET = 0xc301,
    NSR_EI_SYNC_FAILED = 0xc302,
    NSR_EI_SYNC = 0xc303
};

struct CGNalCallbacks {
    void (*m_reserved[3])();
    void (*m_onStateChanged)(int state, int reason, int detail);
};

extern const CGNalCallbacks *nalCallbacks __asm__("d_09a5f9b8");
extern int isStarted __asm__("d_09d8c4a0");
extern const CHBTraceInfo traceOnError __asm__("d_09d8ea28");
extern const char textInicVersion[] __asm__("s_09a19f28");
extern const char textReattach[] __asm__("s_09a19f4c");
extern const char textNoComm[] __asm__("s_09a19f6c");
extern const char textInitTimeout[] __asm__("s_09a19f8c");
extern const char textBistMemory[] __asm__("s_09a19fb0");
extern const char textBistPcode[] __asm__("s_09a19fd4");
extern const char textInvalidSegModeConfig[] __asm__("s_09a19ff8");
extern const char textSegModeConflict[] __asm__("s_09a1a028");
extern const char textInvalidRemoteAccessConfig[] __asm__("s_09a1a054");
extern const char textInvalidPriority[] __asm__("s_09a1a088");
extern const char textInvalidRetryConfig[] __asm__("s_09a1a0b0");
extern const char textReset[] __asm__("s_09a1a0dc");
extern const char textSyncFailed[] __asm__("s_09a1a0fc");
extern const char textSync[] __asm__("s_09a1a120");
extern const char textUnknown[] __asm__("s_09a1a140");

void nalOnError(int error) __asm__("FUN_093733dc");

void nalOnError(int error)
{
    CHBTrace trace(&traceOnError);
    switch (error) {
    case NSR_E_INIC_VERSION:
        trace.error(textInicVersion);
        isStarted = 0;
        nalCallbacks->m_onStateChanged(1, 0, 0);
        break;
    case NSR_E_REATTACH:
        trace.error(textReattach);
        isStarted = 0;
        nalCallbacks->m_onStateChanged(1, 0, 0);
        break;
    case NSR_E_NO_COMM:
        trace.error(textNoComm);
        isStarted = 0;
        nalCallbacks->m_onStateChanged(1, 0, 0);
        break;
    case NSR_E_INIT_TIMEOUT:
        trace.error(textInitTimeout);
        break;
    case NSR_E_BIST_MEMORY:
        trace.error(textBistMemory);
        break;
    case NSR_E_BIST_PCODE:
        trace.error(textBistPcode);
        break;
    case NSR_E_BIST_SEGMENT:
        trace.error(textBistMemory);
        break;
    case NSR_E_INVALID_SEG_MODE_CONFIG:
        trace.error(textInvalidSegModeConfig);
        break;
    case NSR_E_SEG_MODE_CONFLICT:
        trace.error(textSegModeConflict);
        break;
    case NSR_E_INVALID_REMOTE_ACCESS_CONFIG:
        trace.error(textInvalidRemoteAccessConfig);
        break;
    case NSR_E_INVALID_PRIORITY:
        trace.error(textInvalidPriority);
        break;
    case NSR_E_INVALID_RETRY_CONFIG:
        trace.error(textInvalidRetryConfig);
        break;
    case NSR_EI_RESET:
        trace.error(textReset);
        break;
    case NSR_EI_SYNC_FAILED:
        trace.error(textSyncFailed);
        break;
    case NSR_EI_SYNC:
        trace.error(textSync);
        break;
    default:
        trace.error(textUnknown, error);
        break;
    }
}
