/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int dynstring_init(char ***str);
int dynstring_append(char **str, const char *fmt, ...);
int dynstring_deInit(char ***str);
int StarRec_IoSeek(void *file, int offset, int whence);
int StarRec_IoTell(void *file, int *pos);
int SPMMatch_TracerAddElem(struct SPMMatcher *matcher, const char *group, const char *name,
                           int value) __asm__("FUN_0807bad8");
int SPMMatch_TracerDeleteElem(struct SPMMatcher *matcher, const char *group, const char *name) __asm__("FUN_0807c874");
int SPMMatch_TraceSMLSize(struct SPMMatcher *matcher, void *file, const char *name) __asm__("FUN_0807c904");

extern char s_081498c8[], s_081498d0[];

int SPMMatch_TraceSMLSize(struct SPMMatcher *matcher, void *file, const char *name)
{
    char **str = 0;
    int size = 0;
    int ret = 1;
    int r;

    if (matcher == 0 || file == 0 || name == 0) {
        ret = 6;
    } else if (matcher->tracing == 1) {
        if (dynstring_init(&str) != 0)
            ret = 6;
        else if (dynstring_append(str, s_081498c8, name) != 0)
            ret = 6;
        if (ret == 1 && str != 0) {
            if (StarRec_IoSeek(file, 0, 2) != 0)
                ret = 6;
            else if (StarRec_IoTell(file, &size) != 0)
                ret = 6;
            if (ret == 1) {
                SPMMatch_TracerDeleteElem(matcher, s_081498d0, *str);
                r = SPMMatch_TracerAddElem(matcher, s_081498d0, *str, size);
                if (r != 0) {
                    if (r == 4 || r == 5)
                        ret = 5;
                    else
                        ret = 6;
                }
            }
        }
        if (str != 0 && dynstring_deInit(&str) != 0)
            ret = 6;
    }
    return ret;
}
