/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sPhone_Write_respDataDecompFunc(void *gcf, void *data) __asm__("FUN_08131578");

extern const char id_error[] __asm__("s_08324eb0");
extern const char res_none[] __asm__("s_08326da8");
extern const char res_timeout[] __asm__("s_083282f0");
extern const char res_phoneOff[] __asm__("s_08328160");
extern const char res_default[] __asm__("s_08324ecc");

int sPhone_Write_respDataDecompFunc(void *gcf, void *data)
{
    const char **result = data;
    int ret = 0;
    const char *err = 0;

    if (gcf == 0)
        ret = 2;
    else if (result == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &err) != 0)
        ret = 1;
    else if (StarRec_PAL_strcmp(err, res_none) == 0)
        *result = res_none;
    else if (StarRec_PAL_strcmp(err, res_timeout) == 0)
        *result = res_timeout;
    else if (StarRec_PAL_strcmp(err, res_phoneOff) == 0)
        *result = res_phoneOff;
    else if (StarRec_PAL_strcmp(err, res_default) == 0)
        *result = res_default;
    else
        *result = res_default;
    return ret;
}
