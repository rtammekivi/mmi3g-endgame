/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "db.h"

struct hist_entry {
    char addr[18];
    char service[32];
};

extern struct hist_entry hist_entries[320] __asm__("d_083bcc74");
extern unsigned hist_entryCount __asm__("d_083b6e84");
extern const char db_magic[] __asm__("s_083866c0");
extern unsigned char hist_table[20][32] __asm__("d_083bc9f4");
extern unsigned hist_count __asm__("d_083b6e88");
extern const char *hist_file __asm__("d_083b6ea8");
extern const char db_modeRb[] __asm__("d_0838694c");

unsigned int StarRec_Crc32Calc(const void *p, unsigned int len) __asm__("FUN_08046ba8");
void *StarRec_PAL_fopen(const char *path, const char *mode) __asm__("FUN_080491b8");
int StarRec_PAL_fclose(void *f) __asm__("FUN_0804767c");
unsigned int StarRec_PAL_fread(void *p, unsigned int size, unsigned int n, void *fp) __asm__("FUN_08048188");
int StarRec_PAL_remove(const char *path) __asm__("FUN_08048888");
void *backup_name(const char *src, char *dst, int max) __asm__("FUN_081e11e4");
int db_init(void) __asm__("FUN_081e1e30");

int db_load(void) __asm__("FUN_081e1ef8");

static int hist_str_ok(const char *s, unsigned cap)
{
    unsigned i;

    for (i = 0; i < cap; i++)
        if (s[i] == 0)
            return i != 0;
    return 0;
}

int db_load(void)
{
    int ret = 0;
    char bak[0x400];
    char magic[16];
    unsigned stored;
    int triedBak;
    int cleared;
    int done;
    unsigned crc;
    const char *path;
    int ok;
    void *fp;
    unsigned i;

    if (db_open == 0) {
        hist_clear();
        db_init();
        db_open = 1;
        triedBak = 0;
        cleared = 0;
        done = 0;
        stored = ret;
        path = hist_file;
        do {
            crc = 0;
            ok = 1;
            fp = StarRec_PAL_fopen(path, db_modeRb);
            if (fp == 0) {
                ok = 0;
            } else {
                if (StarRec_PAL_fread(magic, StarRec_PAL_strlen(db_magic), 1, fp) != 1
                    || StarRec_PAL_strncmp(magic, db_magic, StarRec_PAL_strlen(db_magic)) != 0)
                    ok = 0;
                else
                    crc = StarRec_Crc32Calc(magic, StarRec_PAL_strlen(db_magic));
                if (ok) {
                    if (StarRec_PAL_fread(&hist_count, 4, 1, fp) != 1 || hist_count > 20) {
                        hist_count = 0;
                        ok = 0;
                    } else {
                        crc += StarRec_Crc32Calc(&hist_count, 4);
                        for (i = 0; i < hist_count && ok; i++) {
                            if (StarRec_PAL_fread(hist_table[i], 32, 1, fp) != 1) {
                                ok = 0;
                                hist_count = i;
                            } else
                                crc += StarRec_Crc32Calc(hist_table[i], 32);
                        }
                    }
                    if (ok) {
                        if (StarRec_PAL_fread(&bt_devCount, 4, 1, fp) != 1 || bt_devCount > 40) {
                            bt_devCount = 0;
                            ok = 0;
                        } else {
                            crc += StarRec_Crc32Calc(&bt_devCount, 4);
                            for (i = 0; i < bt_devCount && ok; i++) {
                                if (StarRec_PAL_fread(&bt_devs[i], sizeof bt_devs[i], 1, fp) != 1) {
                                    bt_devCount = i;
                                    ok = 0;
                                } else {
                                    crc += StarRec_Crc32Calc(&bt_devs[i], sizeof bt_devs[i]);
                                    bt_devs[i].state = 0;
                                    bt_devs[i].conns = 0;
                                    bt_devs[i].cod.major = 0;
                                    bt_devs[i].cod.minor = 0;
                                    bt_devs[i].cod.service = 0;
                                    bt_devs[i].f124 = 0;
                                    if (bt_devs[i].n1 != 0) {
                                        if (bt_devs[i].n1 > 1000)
                                            ok = 0;
                                        else {
                                            bt_devs[i].list1 = internStarRec_PAL_calloc(bt_devs[i].n1, 4);
                                            if (bt_devs[i].list1 == 0)
                                                bt_devs[i].n1 = 0;
                                            else if (StarRec_PAL_fread(bt_devs[i].list1, 4, bt_devs[i].n1, fp) == bt_devs[i].n1)
                                                crc += StarRec_Crc32Calc(bt_devs[i].list1, bt_devs[i].n1 * 4);
                                        }
                                    }
                                    if (bt_devs[i].n2 != 0) {
                                        if (bt_devs[i].n2 > 1000)
                                            ok = 0;
                                        else {
                                            bt_devs[i].list2 = internStarRec_PAL_calloc(bt_devs[i].n2, 2);
                                            if (bt_devs[i].list2 == 0)
                                                bt_devs[i].n2 = 0;
                                            else if (StarRec_PAL_fread(bt_devs[i].list2, 2, bt_devs[i].n2, fp) == bt_devs[i].n2)
                                                crc += StarRec_Crc32Calc(bt_devs[i].list2, bt_devs[i].n2 * 2);
                                        }
                                    }
                                }
                            }
                        }
                        if (ok) {
                            if (StarRec_PAL_fread(&hist_entryCount, 4, 1, fp) != 1 || hist_entryCount > 320) {
                                hist_entryCount = 0;
                                ok = 0;
                            } else {
                                crc += StarRec_Crc32Calc(&hist_entryCount, 4);
                                for (i = 0; i < hist_entryCount && ok; i++) {
                                    if (StarRec_PAL_fread(&hist_entries[i], sizeof hist_entries[i], 1, fp) != 1) {
                                        ok = 0;
                                        hist_entryCount = i;
                                    } else
                                        crc += StarRec_Crc32Calc(&hist_entries[i], sizeof hist_entries[i]);
                                }
                            }
                            if (ok) {
                                if (StarRec_PAL_fread(&stored, 4, 1, fp) != 1)
                                    ok = 0;
                                else if (crc != stored)
                                    ok = 0;
                            }
                        }
                    }
                }
                if (StarRec_PAL_fclose(fp) != 0)
                    ok = 0;
            }
            if (ok == 1)
                done = 1;
            else if (triedBak == 0) {
                StarRec_PAL_remove(path);
                {
                    register void *(*f)(const char *, char *, int) __asm__("r1") = backup_name;
                    f(path, bak, sizeof bak);
                }
                path = bak;
                triedBak = 1;
            } else {
                StarRec_PAL_remove(bak);
                bt_devClearAll();
                hist_clear();
                StarRec_PAL_memset(hist_entries, 0, sizeof hist_entries);
                hist_entryCount = 0;
                cleared = 1;
            }
        } while ((done | cleared) == 0);
        if (ok) {
            unsigned w = 0;

            for (i = 0; i < hist_entryCount; i++) {
                if (hist_str_ok(hist_entries[i].addr, sizeof hist_entries[i].addr)
                    && hist_str_ok(hist_entries[i].service, sizeof hist_entries[i].service)) {
                    if (w != i)
                        StarRec_PAL_memcpy(&hist_entries[w], &hist_entries[i], sizeof hist_entries[0]);
                    w++;
                }
            }
            if (w != hist_entryCount) {
                StarRec_PAL_memset(&hist_entries[w], 0, (hist_entryCount - w) * sizeof hist_entries[0]);
                hist_entryCount = w;
                db_save();
            }
        } else {
            ret = 1;
        }
    }
    return ret;
}
