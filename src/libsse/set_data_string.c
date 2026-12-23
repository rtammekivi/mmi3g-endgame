#include "sse.h"

typedef struct {
    char name[32];
    int type;
    int elem;
    short count;
    char mode;
    signed char group;
} ParamEntry;

typedef struct {
    int magic;
    char pad4[0x11c - 4];
    unsigned short channels;
    char pad11e[0x134 - 0x11e];
    char msg[200];
    char pad1fc[0x24c - 0x1fc];
    void *scratch;
    unsigned int scratch_size;
} SseHandle;

extern const ParamEntry g_params[] __asm__("d_0003b2a0");
extern const char g_empty[] __attribute__((visibility("hidden")));
extern unsigned int StarRec_PAL_strlen(const char *s);
extern int parse_name(const char *name, int *idx, int *channel) __asm__("FUN_0001fecc");
extern void set_error(SseHandle *h, int code);
extern int read_value(const char *text, int elem, void *buf, unsigned int *size, int flag) __asm__("FUN_00020d0c");
extern int set_param(SseHandle *h, int idx, int channel, unsigned int size, void *buf);
extern const char g_scratch_small[] __asm__("d_00034150") __attribute__((visibility("hidden")));

int sseSetDataString(SseHandle *h, const char *name, const char *text)
{
    int ret;
    int idx;
    int channel;
    unsigned int size;

    if (h == 0 || name == 0 || text == 0)
        ret = 0x101;
    else if (h->magic != 0xe6702f && h->magic != 0xa96709)
        ret = 0x105;
    else {
        StarRec_PAL_strncpy(h->msg, g_empty, 200);
        ret = parse_name(name, &idx, &channel);
        if (ret == 0) {
            int mode = g_params[idx].group;

            if (mode == 0)
                ret = 0x108;
            else if ((mode == 2 || mode == 4) && h->magic != 0xe6702f)
                ret = 0x109;
            else if (mode == 1 && h->magic != 0xa96709)
                ret = 0x10a;
            if (ret == 0) {
                int elem;

                size = h->scratch_size;
                elem = g_params[idx].elem;
                ret = read_value(text, elem, h->scratch, &size, 0);
                if (ret == 0)
                    ret = set_param(h, idx, channel, size, h->scratch);
                else if (ret == 0x10e)
                    StarRec_PAL_strncpy(h->msg, g_scratch_small, 200);
            }
        }
        if (StarRec_PAL_strlen(h->msg) == 0)
            set_error(h, ret);
    }
    return ret;
}
