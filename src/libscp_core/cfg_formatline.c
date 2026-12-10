#include "scp.h"

int dynstring_reset(void *ds);
int dynstring_appendString(void *ds, const char *text);
int sCfg_FormatLine(const char **prefix, const char **key, const char **value, void *ds) __asm__("FUN_0000de60");

int sCfg_FormatLine(const char **prefix, const char **key, const char **value, void *ds)
{
    int ret = 0;

    if (key == NULL) {
        ret = 2;
    } else if (value == NULL) {
        ret = 2;
    } else if (ds == NULL) {
        ret = 2;
    } else if (dynstring_reset(ds) != 0) {
        ret = 3;
    } else {
        if (prefix != NULL) {
            if (dynstring_appendString(ds, *prefix) != 0) {
                ret = 3;
            } else if (dynstring_appendString(ds, ".") != 0) {
                ret = 3;
            }
        }
        if (ret == 0) {
            if (dynstring_appendString(ds, *key) != 0) {
                ret = 3;
            } else if (dynstring_appendString(ds, " = ") != 0) {
                ret = 3;
            } else if (dynstring_appendString(ds, *value) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
