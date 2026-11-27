/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneLoaderFlags {
    unsigned int fI : 1;
    unsigned int fR : 1;
    unsigned int fE : 1;
};

extern char loader_flagString[] __asm__("d_083b7075+3391");
extern const char str_fmt06X[] __asm__("s_08351f58");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

char *GPhoneLoader_FlagString(struct GPhoneLoaderFlags *l) __asm__("FUN_08162874");

char *GPhoneLoader_FlagString(struct GPhoneLoaderFlags *l)
{
    char *p = loader_flagString + 7;

    StarRec_PAL_sprintf(loader_flagString, str_fmt06X, l);
    *p++ = l->fI ? 'I' : '-';
    *p++ = l->fR ? 'R' : '-';
    *p++ = l->fE ? 'E' : '-';
    *p++ = '\t';
    *p = 0;
    return loader_flagString;
}
