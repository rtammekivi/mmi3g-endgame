/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int StarRec_IoFileCRCInit(void **file, const char *path, int mode, int type);
int StarRec_IoFileClose(void **file);
int StarRecSML_OpenEx(void **sml, void *file, int flags, int mode);
int StarRecSML_CheckNextLine(void *sml);
int SPMMatch_OpenSML(const char *path, void **sml, void **file) __asm__("FUN_08079990");

int SPMMatch_OpenSML(const char *path, void **sml, void **file)
{
    int ret = 1;

    if (path == 0 || sml == 0 || file == 0) {
        ret = 0;
    } else if (StarRec_IoFileCRCInit(file, path, 1, 2) != 0) {
        ret = 0;
    } else if (StarRecSML_OpenEx(sml, *file, 0, 1) != 0) {
        StarRec_IoFileClose(file);
        *file = 0;
        ret = 0;
    } else if (StarRecSML_CheckNextLine(*sml) != 0) {
        StarRec_IoFileClose(file);
        *file = 0;
        ret = 0;
    }
    return ret;
}
