#include "sse.h"

typedef struct {
    char name[11];
    unsigned char filter;
    signed char gain;
    char pad;
    short limit;
    signed char floor;
    signed char recv_gain;
    short threshold;
} Phone;

typedef struct {
    char pad0[20];
    int phones;
    Phone **phone;
    int filters;
    unsigned char **filter;
} PhoneTable;

typedef struct {
    int magic;
    char pad4[0x40 - 4];
    int f40;
    char pad44[0x134 - 0x44];
    char msg[200];
    char name[20];
    char pad210[0x29c - 0x210];
    void *f29c;
    char pad2a0[0x2cc - 0x2a0];
    PhoneTable *table;
} SseHandle;

extern unsigned int StarRec_PAL_strlen(const char *s);
extern int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
extern int sseSetData(SseHandle *h, int id, int channel, int size, const void *buf);
extern const char g_no_bsd[] __asm__("d_000340d8") __attribute__((visibility("hidden")));

int set_phone(SseHandle *h, const char *id, unsigned int size)
{
    char buf[201];
    int ret = 0;
    const Phone *p;
    int err;
    int i;

    if (h->table != 0) {
        unsigned int n;

        p = 0;
        n = StarRec_PAL_strlen(id);
        if (n > size)
            n = size;
        if (n <= 200) {
            StarRec_PAL_strncpy(buf, id, n);
            buf[n] = 0;
            for (i = h->table->phones - 1; i >= 0; i--) {
                if (StarRec_PAL_strncmp(buf, h->table->phone[i]->name, 10) == 0) {
                    p = h->table->phone[i];
                    StarRec_PAL_strncpy(h->name, buf, 10);
                    h->name[10] = 0;
                    i = -1;
                }
            }
        }
        if (p == 0) {
            ret = 0x10f;
            StarRec_PAL_strncpy(h->msg, "Unknown phone id string", 200);
        } else {
            if (p->filter != 0) {
                const unsigned char *q = 0;

                for (i = h->table->filters - 1; i >= 0; i--) {
                    if (p->filter == h->table->filter[i][0]) {
                        q = h->table->filter[i];
                        i = -1;
                    }
                }
                if (q != 0) {
                    err = sseSetData(h, 0x1005, -1, 7, q + 1);
                    if (err != 0) {
                        ret = err;
                        StarRec_PAL_strncpy(h->msg, "Error setting SendEQFilter", 200);
                    }
                } else {
                    ret = 0x10f;
                    StarRec_PAL_strncpy(h->msg, "Unknown send equalizer filter id", 200);
                }
            }
            err = sseSetData(h, 0x1004, -1, 1, &p->gain);
            if (err != 0) {
                ret = err;
                StarRec_PAL_strncpy(h->msg, "Error setting SYNFixedGainDeltaDB", 200);
            }
            err = sseSetData(h, 0x1003, -1, 2, &p->limit);
            if (err != 0) {
                ret = err;
                StarRec_PAL_strncpy(h->msg, "Error setting SYNLimitThresh", 200);
            }
            if (h->f40 != 1) {
                err = sseSetData(h, 0x300b, -1, 1, &p->floor);
                if (err != 0) {
                    ret = err;
                    StarRec_PAL_strncpy(h->msg, "Error setting SpsSpectralFloorDelta", 200);
                }
            }
            if (h->f29c != 0) {
                err = sseSetData(h, 0x1402, -1, 1, &p->recv_gain);
                if (err != 0) {
                    ret = err;
                    StarRec_PAL_strncpy(h->msg, "Error setting RECVFixedGainDeltaDB", 200);
                }
                err = sseSetData(h, 0x1603, -1, 2, &p->threshold);
                if (err != 0) {
                    ret = err;
                    StarRec_PAL_strncpy(h->msg, "Error setting RECVThreshold", 200);
                }
            }
        }
    } else {
        ret = 0x102;
        StarRec_PAL_strncpy(h->msg, g_no_bsd, 200);
    }
    return ret;
}
