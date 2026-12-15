/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
unsigned int StarRec_PAL_strlen(const char *s);

int GcfGdm_SplitPath(char *path, char **dir, char **file) __asm__("FUN_0804d8c0");

int GcfGdm_SplitPath(char *path, char **dir, char **file)
{
    int ret = 0;
    unsigned int i;

    if (path == 0 || dir == 0 || *dir != 0 || file == 0 || *file != 0) {
        ret = 1;
    } else {
        for (i = StarRec_PAL_strlen(path); i != 0 && (unsigned char)path[i] != '/' && (unsigned char)path[i] != '\\'; i--)
            *file = path + i;
        if (i != 0) {
            path[i] = 0;
            *dir = path;
        }
    }
    return ret;
}
