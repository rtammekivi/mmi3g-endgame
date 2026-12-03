/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "db.h"

struct dynbuf {
    char *data;
    unsigned len;
    unsigned cap;
};

struct hist_entry {
    char addr[18];
    char service[32];
};

extern struct hist_entry hist_entries[320] __asm__("d_083bcc74");
extern unsigned hist_entryCount __asm__("d_083b6e84");

extern const char db_magic[] __asm__("s_083866c0");
extern unsigned char hist_table[20][32] __asm__("d_083bc9f4");
extern unsigned hist_count __asm__("d_083b6e88");

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
unsigned int StarRec_Crc32Calc(const void *p, unsigned int len) __asm__("FUN_08046ba8");
unsigned dynbuf_append(struct dynbuf *b, const void *src, unsigned n) __asm__("FUN_081e12f8");

int db_save(void)
{
    int ok = 1;
    struct dynbuf *b = 0;
    unsigned crc = 0;
    struct bt_device_entry dev;
    struct hist_entry rec;
    unsigned *list1;
    unsigned short *list2;
    unsigned i;

    b = internStarRec_PAL_calloc(1, 12);
    if (b == 0)
        ok = 0;
    else {
        if (dynbuf_append(b, db_magic, StarRec_PAL_strlen(db_magic)) == 0)
            ok = 0;
        else {
            crc += StarRec_Crc32Calc(db_magic, StarRec_PAL_strlen(db_magic));
            if (dynbuf_append(b, &hist_count, 4) == 0)
                ok = 0;
            else {
                crc += StarRec_Crc32Calc(&hist_count, 4);
                for (i = 0; i < hist_count && ok; i++) {
                    if (dynbuf_append(b, hist_table[i], 32) == 0)
                        ok = 0;
                    else
                        crc += StarRec_Crc32Calc(hist_table[i], 32);
                }
            }
            if (ok) {
                if (dynbuf_append(b, &bt_devCount, 4) == 0)
                    ok = 0;
                else {
                    crc += StarRec_Crc32Calc(&bt_devCount, 4);
                    for (i = 0; i < bt_devCount && ok; i++) {
                        memcpy(&dev, &bt_devs[i], sizeof dev);
                        list1 = dev.list1;
                        list2 = dev.list2;
                        dev.list1 = 0;
                        dev.list2 = 0;
                        if (dynbuf_append(b, &dev, sizeof dev) == 0)
                            ok = 0;
                        else {
                            crc += StarRec_Crc32Calc(&dev, sizeof dev);
                            if (dev.n1 != 0) {
                                if (dynbuf_append(b, list1, dev.n1 * 4) == 0)
                                    ok = 0;
                                else
                                    crc += StarRec_Crc32Calc(list1, dev.n1 * 4);
                            }
                            if (dev.n2 != 0) {
                                if (dynbuf_append(b, list2, dev.n2 * 2) == 0)
                                    ok = 0;
                                else
                                    crc += StarRec_Crc32Calc(list2, dev.n2 * 2);
                            }
                        }
                    }
                }
            }
            if (ok) {
                if (dynbuf_append(b, &hist_entryCount, 4) == 0)
                    ok = 0;
                else {
                    crc += StarRec_Crc32Calc(&hist_entryCount, 4);
                    for (i = 0; i < hist_entryCount && ok; i++) {
                        memcpy(&rec, &hist_entries[i], sizeof rec);
                        if (dynbuf_append(b, &rec, sizeof rec) == 0)
                            ok = 0;
                        else
                            crc += StarRec_Crc32Calc(&rec, sizeof rec);
                    }
                }
            }
        }
        if (ok) {
            if (dynbuf_append(b, &crc, 4) == 0)
                ok = 0;
            if (ok) {
                if (StarRec_PAL_MutexWait(db_mutex) != 0)
                    ok = 0;
                else {
                    if (db_buf == 0) {
                        db_buf = b;
                        if (StarRec_PAL_SemaSignal(db_sema) != 0)
                            ok = 0;
                    } else {
                        dynbuf_free(db_buf);
                        db_buf = b;
                    }
                    if (StarRec_PAL_MutexSignal(db_mutex) != 0)
                        ok = 0;
                }
            }
        }
        if (!ok) {
            db_buf = 0;
            dynbuf_free(b);
        }
    }
    return ok;
}
