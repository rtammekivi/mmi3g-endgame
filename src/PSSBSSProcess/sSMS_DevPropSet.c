/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMSDevProp {
    int f00;
    int id;
    char name[64];
    char value[64];
};

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void sSMS_DevPropInit(struct SMSDevProp *p, int id, const char *name) __asm__("FUN_08090fd0");
int ObjectAccessCore_DevProp_SetValueByName(void *db, struct SMSDevProp *p) __asm__("FUN_0807514c");

void sSMS_DevPropSet(void *db, int id, const char *name, const char *value) __asm__("FUN_08091010");

void sSMS_DevPropSet(void *db, int id, const char *name, const char *value)
{
    struct SMSDevProp p;

    sSMS_DevPropInit(&p, id, name);
    StarRec_PAL_strncpy(p.value, value, 63);
    ObjectAccessCore_DevProp_SetValueByName(db, &p);
}
