#include "scp.h"

int dynstring_init(char ***pds);
int dynstring_append(char **ds, const char *format, ...);
int dynstring_deInit(char ***pds);
int itostr(int value, char **text);
int ConfigMgr_SetValueString(void *c, const char *section, const char *key, const char *value);
extern const char stringFormat[] __attribute__((visibility("hidden")));
extern const char listSeparator[] __asm__("d_00040544") __attribute__((visibility("hidden")));

int ConfigMgr_SetValueIntegerList(void *c, const char *section, const char *key, int *values, unsigned int count)
{
    int ret = 0;
    char **ds = NULL;
    char *text = NULL;
    unsigned int i;
    int rc;

    if (c == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == 0) {
        ret = 2;
    } else if (values == NULL) {
        ret = 2;
    } else if (count == 0) {
        ret = 2;
    } else if (dynstring_init(&ds) != 0) {
        ret = 3;
    } else {
        for (i = 0; i < count && ret == 0; i++) {
            if (itostr(*values, &text) != 1) {
                ret = 3;
            } else if ((rc = dynstring_append(ds, stringFormat, text)) != 0) {
                ret = 3;
            } else {
                internStarRec_PAL_free(text);
                text = (char *)rc;
                if (i + 1 < count && dynstring_append(ds, listSeparator) != 0) {
                    ret = 3;
                }
                values++;
            }
        }
        if (ret == 0) {
            ret = ConfigMgr_SetValueString(c, section, key, *ds);
        }
        if (dynstring_deInit(&ds) != 0) {
            ret = 3;
        }
    }
    return ret;
}
