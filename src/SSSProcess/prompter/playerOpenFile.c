/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int StarRec_IoFileCRCInit(void **file, const char *name, int a, int b);
void *internStarRec_PAL_malloc(unsigned int size);

int playerOpenFile(const char *path, const char *ext, void **file) __asm__("FUN_08061b24");

extern char s_08131c6c[];

int playerOpenFile(const char *path, const char *ext, void **file)
{
    int ret = 0;
    char *name = 0;
    unsigned int len;
    unsigned int extLen;

    if (path == 0) {
        ret = 1;
    } else if (ext == 0) {
        ret = 1;
    } else if (file == 0) {
        ret = 1;
    } else if (*file != 0) {
        ret = 1;
    } else if ((len = StarRec_PAL_strlen(path)) == 0) {
        ret = 1;
    } else if ((extLen = StarRec_PAL_strlen(ext)) == 0) {
        ret = 1;
    } else {
        name = internStarRec_PAL_malloc(len + extLen + 2);
        if (name == 0) {
            ret = 2;
        } else if (StarRec_PAL_strcpy(name, path) == 0) {
            ret = 4;
        } else if (StarRec_PAL_strcat(name, s_08131c6c) == 0) {
            ret = 4;
        } else if (StarRec_PAL_strcat(name, ext) == 0) {
            ret = 4;
        } else if (StarRec_IoFileCRCInit(file, name, 0, 2) != 0) {
            ret = 3;
        }
    }
    if (name != 0)
        internStarRec_PAL_free(name);
    return ret;
}
