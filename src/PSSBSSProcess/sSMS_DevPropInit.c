/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMSDevProp {
    int f00;
    int id;
    char name[64];
    char value[64];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");

void sSMS_DevPropInit(struct SMSDevProp *p, int id, const char *name) __asm__("FUN_08090fd0");

void sSMS_DevPropInit(struct SMSDevProp *p, int id, const char *name)
{
    StarRec_PAL_memset(p, 0, sizeof(*p));
    p->id = id;
    StarRec_PAL_strncpy(p->name, name, 63);
}
