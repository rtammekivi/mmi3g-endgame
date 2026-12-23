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
extern int parse_name(const char *name, int *idx, int *channel);
extern void set_error(SseHandle *h, int code);
extern unsigned int table_lookup(int i);
extern int write_value(void *buf, int elem, unsigned int count, char *out, int *size, int channels) __asm__("FUN_00020100");
const char g_scratch_small[] __attribute__((visibility("hidden"))) = "scratch buffer size is too small";
static int get_param(SseHandle *h, int idx, int channel, unsigned int *size, void *buf);

int sseGetDataString(SseHandle *h, const char *name, char *out, int *out_size)
{
    int ret;
    int idx = -1;
    int channel;
    unsigned int size;

    if (h == 0 || name == 0 || out_size == 0)
        ret = 0x101;
    else if (h->magic != 0xe6702f && h->magic != 0xa96709)
        ret = 0x105;
    else {
        StarRec_PAL_strncpy(h->msg, g_empty, 200);
        ret = parse_name(name, &idx, &channel);
        if (ret == 0) {
            int type;

            size = h->scratch_size;
            type = g_params[idx].type;
            if (channel == -1 && type != 32 && type != 33)
                channel = 0;
            if (out == 0)
                ret = get_param(h, idx, channel, &size, out);
            else
                ret = get_param(h, idx, channel, &size, h->scratch);
            if (ret == 0 || ret == 0x119a) {
                int elem = g_params[idx].elem;
                unsigned int n = table_lookup(elem);

                if (elem == 15 && h->channels == 1)
                    n = 28;
                ret = 0x117;
                if (n != 0) {
                    unsigned int count = size / n;

                    ret = write_value(h->scratch, elem, count, out, out_size, h->channels);
                }
            } else if (ret == 0x10e)
                StarRec_PAL_strncpy(h->msg, g_scratch_small, 200);
        }
        if (StarRec_PAL_strlen(h->msg) == 0)
            set_error(h, ret);
    }
    return ret;
}
