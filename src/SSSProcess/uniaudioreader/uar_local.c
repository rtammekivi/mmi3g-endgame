/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

#define UAR_FILE "sss/SW/uniaudioreader/uar_local.c"

int uarLocalGetFilenamePath(struct uar *uar, const char *file, char **filename) __asm__("FUN_080f9a2c");
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
char *StarRec_PAL_strcat(char *d, const char *s);

int uarLocalGetFilenamePath(struct uar *uar, const char *file, char **filename)
{
    int ret = 0;
    unsigned int size;

    if (uar == 0)
        uarError(0, 1, "uarLocalGetFilenamePath(), invalid parameter \"uar\"", UAR_FILE, 945);
    else if (file == 0)
        uarError(uar->cdispatcher, 1, "uarLocalGetFilenamePath(), invalid parameter \"file\"", UAR_FILE, 950);
    else if (filename == 0)
        uarError(uar->cdispatcher, 1, "uarLocalGetFilenamePath(), invalid parameter \"filename\"", UAR_FILE, 955);
    else {
        size = StarRec_PAL_strlen(uar->path) + StarRec_PAL_strlen(file) + 2;
        *filename = uarMalloc(uar, size);
        if (*filename == 0)
            uarError(uar->cdispatcher, 1, "uarLocalGetFilenamePath(), function call uarMalloc() failed", UAR_FILE, 971);
        else {
            **filename = 0;
            StarRec_PAL_strcpy(*filename, uar->path);
            StarRec_PAL_strcat(*filename, "\\");
            StarRec_PAL_strcat(*filename, file);
            ret = 1;
        }
    }
    return ret;
}
