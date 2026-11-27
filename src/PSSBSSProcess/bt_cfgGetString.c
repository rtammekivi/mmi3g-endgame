/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned i, const char **s, int *len) __asm__("FUN_08048070");
char *bt_strlcpy(char *dst, const char *src, int n) __asm__("FUN_08200e88");

extern const char str_Bluetooth[] __asm__("s_0838fa0c");

char *bt_cfgGetString(void *cfg, char *dst, unsigned int size, const char *key, const char *def) __asm__("FUN_08200ebc");

char *bt_cfgGetString(void *cfg, char *dst, unsigned int size, const char *key, const char *def)
{
    const char *s = 0;
    unsigned int len = 0;

    if (cfg == 0 || ConfigMgr_GetValueStringElem(cfg, str_Bluetooth, key, 0, &s, (int *)&len) != 0)
        return bt_strlcpy(dst, def, size);
    return bt_strlcpy(dst, s, ++len <= size ? len : size);
}
