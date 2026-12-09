#include "scp.h"

char *StarRec_PAL_strrchr(const char *s, int c);
char *STRINGS_Store(const char *s);
char *STRINGS_Str2Upper(char *s);

int FileExtension_Check(const char *path, const char *ext);

int FileExtension_Check(const char *path, const char *ext)
{
    int ret = 0;
    char *dot;
    char *copy = NULL;

    if (path == NULL || ext == NULL) {
    } else {
        dot = StarRec_PAL_strrchr(path, '.');
        if (dot != NULL) {
            copy = STRINGS_Store(dot);
            if (copy != NULL) {
                if (STRINGS_Str2Upper(copy) != NULL) {
                    if (StarRec_PAL_strcmp(copy, ext) == 0) {
                        ret = 1;
                    }
                }
            }
        }
    }
    if (copy != NULL) {
        internStarRec_PAL_free(copy);
    }
    return ret;
}
