/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "db.h"

struct dynbuf {
    char *data;
    unsigned len;
    unsigned cap;
};

extern const char *hist_file __asm__("d_083b6ea8");

int StarRec_PAL_SemaWait(void *s) __asm__("FUN_08047dd0");
void *StarRec_PAL_fopen(const char *path, const char *mode) __asm__("FUN_080491b8");
int StarRec_PAL_fclose(void *f) __asm__("FUN_0804767c");
int StarRec_PAL_remove(const char *path) __asm__("FUN_08048888");
int StarRec_PAL_rename(const char *from, const char *to) __asm__("FUN_08048d74");
int StarRec_PAL_fwrite(const void *p, int size, int n, void *f) __asm__("FUN_08047510");
void backup_name(const char *src, char *dst, int max) __asm__("FUN_081e11e4");

static inline void db_backup(const char *path)
{
    char bak[0x400];
    void *f;

    backup_name(path, bak, sizeof bak);
    f = StarRec_PAL_fopen(path, "r");
    if (f) {
        StarRec_PAL_fclose(f);
        StarRec_PAL_remove(bak);
        StarRec_PAL_rename(path, bak);
    }
}

int db_threadMain(void *arg)
{
    int ok = 1;
    struct dynbuf *buf = 0;
    int done = 0;
    void *f;

    do {
        if (StarRec_PAL_SemaWait(db_sema) != 0)
            ok = 0;
        if (StarRec_PAL_MutexWait(db_mutex) == 0) {
            buf = db_buf;
            db_buf = 0;
            StarRec_PAL_MutexSignal(db_mutex);
        }
        if (buf == 0)
            done = 1;
        else {
            db_backup(hist_file);
            f = StarRec_PAL_fopen(hist_file, "wb");
            if (f == 0)
                ok = 0;
            else {
                if (StarRec_PAL_fwrite(buf->data, buf->len, 1, f) != 1)
                    ok = 0;
                if (StarRec_PAL_fclose(f) != 0)
                    ok = 0;
            }
            dynbuf_free(buf);
            if (ok == 0)
                StarRec_PAL_remove(hist_file);
        }
    } while (done == 0);
    return 0;
}
