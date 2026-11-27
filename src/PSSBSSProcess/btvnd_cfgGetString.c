/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned i, const char **s, int *len) __asm__("FUN_08048070");
char *btvnd_strlcpy(char *dst, const char *src, int n) __asm__("FUN_08213940");

extern void *bt_config __asm__("d_083b67b0");
extern const char str_Bluetooth2[] __asm__("s_08390494");

char *btvnd_cfgGetString(char *dst, unsigned int size, const char *key, const char *def) __asm__("FUN_08213974");

char *btvnd_cfgGetString(char *dst, unsigned int size, const char *key, const char *def)
{
    const char *s = 0;
    unsigned int len = 0;

    if (bt_config == 0 || ConfigMgr_GetValueStringElem(bt_config, str_Bluetooth2, key, 0, &s, (int *)&len) != 0)
        return btvnd_strlcpy(dst, def, size);
    return btvnd_strlcpy(dst, s, ++len <= size ? len : size);
}
