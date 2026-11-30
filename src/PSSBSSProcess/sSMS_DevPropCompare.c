/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMSDevProp {
    int f00;
    int id;
    char name[64];
    char value[64];
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void sSMS_DevPropInit(struct SMSDevProp *p, int id, const char *name) __asm__("FUN_08090fd0");
int ObjectAccessCore_DevProp_GetValueByName(void *db, struct SMSDevProp *p) __asm__("FUN_08075688");

int sSMS_DevPropCompare(void *db, int id, const char *name, const char *value) __asm__("FUN_08091058");

int sSMS_DevPropCompare(void *db, int id, const char *name, const char *value)
{
    struct SMSDevProp p;
    int ret;

    sSMS_DevPropInit(&p, id, name);
    ret = ObjectAccessCore_DevProp_GetValueByName(db, &p);
    if (ret == 1 && StarRec_PAL_strcmp(p.value, value) != 0)
        ret = 7;
    return ret;
}
