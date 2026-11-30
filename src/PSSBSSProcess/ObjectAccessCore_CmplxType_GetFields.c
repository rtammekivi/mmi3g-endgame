/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int sObjectAccessCore_CmplxType_GetFields(struct ObjectAccessCore *core, int type, void *fields, void *count)
    __asm__("FUN_08073c3c");

int ObjectAccessCore_CmplxType_GetFields(struct ObjectAccessCore *core, int type, void *fields, void *count)
    __asm__("FUN_08073e2c");

int ObjectAccessCore_CmplxType_GetFields(struct ObjectAccessCore *core, int type, void *fields, void *count)
{
    int ret = 4;

    if (core == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        ret = sObjectAccessCore_CmplxType_GetFields(core, type, fields, count);
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
