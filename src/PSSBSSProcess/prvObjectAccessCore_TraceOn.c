/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
    int state;
    void *mutex;
};

void *StarRec_PAL_fopen(const char *path, const char *mode) __asm__("FUN_080491b8");
unsigned int StarRec_PAL_getCurrentTime(void) __asm__("FUN_080490bc");
int StarRec_PAL_fprintf(void *fp, const char *fmt, ...) __asm__("FUN_08047158");
int StarRec_PAL_fclose(void *fp) __asm__("FUN_0804767c");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void ObjectAccessCore_SetError(struct OACore *db, const char *msg) __asm__("FUN_080794b0");
int Unidb_Trace(int id, void (*cb)(void *, const char *), void *arg) __asm__("FUN_080b4c3c");

extern const char s_append[] __asm__("d_08286774");
extern const char s_traceFmt[] __asm__("s_08286778");
extern const char s_traceMutexWaitFailed[] __asm__("s_08286724");

void prvObjectAccessCore_TraceCb(void *file, const char *sql) __asm__("FUN_0807979c");
int prvObjectAccessCore_TraceOn(struct OACore *db, void *file) __asm__("FUN_08079724");

int prvObjectAccessCore_TraceOn(struct OACore *db, void *file)
{
    int ret = 1;

    if (db == 0)
        ret = 4;
    else if (file == 0)
        ret = 4;
    else if (StarRec_PAL_MutexWait(db->mutex) != 0) {
        ObjectAccessCore_SetError(db, s_traceMutexWaitFailed);
        ret = 7;
    } else {
        if (Unidb_Trace(db->id, prvObjectAccessCore_TraceCb, file) != 0)
            ret = 7;
        if (StarRec_PAL_MutexSignal(db->mutex) != 0)
            ret = 7;
    }
    return ret;
}

void prvObjectAccessCore_TraceCb(void *file, const char *sql)
{
    void *fp = StarRec_PAL_fopen(file, s_append);

    if (fp != 0) {
        StarRec_PAL_fprintf(fp, s_traceFmt, StarRec_PAL_getCurrentTime(), sql);
        StarRec_PAL_fclose(fp);
    }
}
