/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsFlagObj {
    char pad0[8];
    unsigned int fI : 1;
    unsigned int fO : 1;
    unsigned int fStar : 1;
    unsigned int fN : 1;
    unsigned int fA : 1;
    unsigned int fF : 1;
    char pad0c[0x2c44 - 0x0c];
    int active;
};

extern char sms_flagString[] __asm__("d_083b7075+3363");
extern const char str_fmtPtr[] __asm__("s_08350d0c");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

char *Sms_FlagString(struct SmsFlagObj *obj) __asm__("FUN_0815ab24");

char *Sms_FlagString(struct SmsFlagObj *obj)
{
    char *p = sms_flagString + 7;

    StarRec_PAL_sprintf(sms_flagString, str_fmtPtr, obj);
    *p++ = obj->fI ? 'I' : '-';
    *p++ = obj->fO ? 'O' : '-';
    *p++ = obj->fStar ? '*' : '-';
    *p++ = obj->active ? 'a' : '-';
    *p++ = obj->fA ? 'A' : '-';
    *p++ = obj->fF ? 'F' : '-';
    *p++ = obj->fN ? 'N' : '-';
    *p++ = ' ';
    *p = 0;
    return sms_flagString;
}
