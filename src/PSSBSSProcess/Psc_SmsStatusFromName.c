/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char s_08357910[];
extern const char s_0835791c[];
extern const char s_08357928[];
extern const char s_08357934[];

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int Psc_SmsStatusFromName(const char *name, unsigned int *status) __asm__("FUN_0818093c");

int Psc_SmsStatusFromName(const char *name, unsigned int *status)
{
    int ret = 0;

    if (StarRec_PAL_strcmp(s_08357910, name) == 0)
        *status = 1;
    else if (StarRec_PAL_strcmp(s_0835791c, name) == 0)
        *status = 0;
    else if (StarRec_PAL_strcmp(s_08357928, name) == 0)
        *status = 3;
    else if (StarRec_PAL_strcmp(s_08357934, name) == 0)
        *status = 2;
    else {
        *status = 5;
        ret = -1;
    }
    return ret;
}
