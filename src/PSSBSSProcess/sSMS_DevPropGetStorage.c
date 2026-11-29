/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMSDevProp {
    int f00;
    int id;
    char name[64];
    char value[64];
};

extern const char s_STORAGE[] __asm__("s_082a6558");

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void sSMS_DevPropInit(struct SMSDevProp *p, int id, const char *name) __asm__("FUN_08090fd0");
int ObjectAccessCore_DevProp_GetValueByName(void *db, struct SMSDevProp *p) __asm__("FUN_08075688");
int sSMS_StorageFromStr(const char *s, int *storage) __asm__("FUN_08097a64");

int sSMS_DevPropGetStorage(void *db, int id, int *storage) __asm__("FUN_080910ac");

int sSMS_DevPropGetStorage(void *db, int id, int *storage)
{
    char buf[64];
    struct SMSDevProp p;
    int r;
    int ret;

    sSMS_DevPropInit(&p, id, s_STORAGE);
    r = ObjectAccessCore_DevProp_GetValueByName(db, &p);
    StarRec_PAL_strncpy(buf, p.value, 63);
    ret = r;
    if (r == 1 && sSMS_StorageFromStr(buf, storage) != 0)
        ret = 7;
    return ret;
}
