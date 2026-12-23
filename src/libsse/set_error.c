#include "sse.h"

typedef struct {
    int magic;
    char pad[0x130];
    char msg[200];
} SseHandle;

extern const char g_empty[] __attribute__((visibility("hidden")));
extern const char g_unknown[] __attribute__((visibility("hidden")));
extern const char g_bad_fft[] __attribute__((visibility("hidden")));
extern const char g_bad_filter[] __attribute__((visibility("hidden")));
extern const char g_unavailable[] __attribute__((visibility("hidden")));
extern const char g_diag_busy[] __attribute__((visibility("hidden")));
extern const char g_diag_none[] __attribute__((visibility("hidden")));

const char g_not_allowed[] __attribute__((visibility("hidden"))) = "parameter change is not allowed";
const char g_bad_data[] __attribute__((visibility("hidden"))) = "invalid parameter data";
const char g_bad_id[] __attribute__((visibility("hidden"))) = "invalid parameter ID";

void set_error(SSE *h, int code)
{
    switch (code) {
    case 0x108:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_not_allowed, 200);
        break;
    case 0x10f:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_bad_data, 200);
        break;
    case 0x10b:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_bad_id, 200);
        break;
    case 0x10e:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "buffer/string size does not match data type", 200);
        break;
    case 0x110:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "incorrect number of input parameters", 200);
        break;
    case 0x102:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "functionality not initialized", 200);
        break;
    case 0x10c:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "invalid channel", 200);
        break;
    case 1:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "invalid data structure version", 200);
        break;
    case 0x119a:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "data pointer was null, returned size is valid", 200);
        break;
    case 0x100:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "memory allocation failed", 200);
        break;
    case 0x118:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "functionality not implemented", 200);
        break;
    case 0x10d:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "not initialized for specified operating mode", 200);
        break;
    case 0x109:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "parameter cannot be set before Initialize() has been called", 200);
        break;
    case 0x10a:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "parameter cannot be set after Initialize() has been called", 200);
        break;
    case 0x11a:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "invalid endianess for set parameter call", 200);
        break;
    case 2:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "processed data is unavailable", 200);
        break;
    case 0x101:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "illegal null pointer argument", 200);
        break;
    case 0x111:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "invalid sample rate", 200);
        break;
    case 0x112:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "invalid frame shift", 200);
        break;
    case 0x113:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, "invalid number of input or output channels", 200);
        break;
    case 0x114:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_bad_fft, 200);
        break;
    case 0x115:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_bad_filter, 200);
        break;
    case 0x119:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_unavailable, 200);
        break;
    case 0x700:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_diag_busy, 200);
        break;
    case 0x701:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_diag_none, 200);
        break;
    case 0:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_empty, 200);
        break;
    default:
        StarRec_PAL_strncpy(((SseHandle *)h)->msg, g_unknown, 200);
        break;
    }
}
