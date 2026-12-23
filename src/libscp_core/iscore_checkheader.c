#include "scp.h"

int StarRec_IoHeaderGet(void *io, const char **id, int *version, int *flags, const char **charset, int *extra);
int sISCore_CheckHeader(void *io) __asm__("FUN_0000da38");

const char configFileType[] __attribute__((visibility("hidden"), aligned(4))) = "CFG";
const char configFileEncoding[] __attribute__((visibility("hidden"), aligned(4))) = "UTF-8";

int sISCore_CheckHeader(void *io)
{
    int ret = 0;
    const char *id = NULL;
    const char *charset = NULL;
    int extra = 0;
    int version = 0;
    int flags = 0;

    if (io == NULL) {
        ret = 2;
    } else if (StarRec_IoHeaderGet(io, &id, &version, &flags, &charset, &extra) != 0) {
        ret = 3;
    } else if (StarRec_PAL_strcmp(id, configFileType) != 0) {
        ret = 3;
    } else if (version != 1) {
        ret = 3;
    } else if (flags != 0) {
        ret = 3;
    } else if (StarRec_PAL_strcmp(charset, configFileEncoding) != 0) {
        ret = 3;
    }
    return ret;
}
