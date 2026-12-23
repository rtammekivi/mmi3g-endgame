#include "scp.h"

typedef struct PvString {
    char *text;
    int len;
} PvString;

int dynstring_init(PvString **pds);
int dynstring_append(PvString *ds, const char *format, ...);
int dynstring_reset(PvString *ds);
int dynstring_deInit(PvString **pds);
int strtoi(const char *text, int len, int *value);
int sISCore_ParseVerStr(void *c, const char *ver, unsigned char *major, unsigned char *minor, unsigned char *patch)
    __asm__("FUN_0002ca98");

int sISCore_ParseVerStr(void *c, const char *ver, unsigned char *major, unsigned char *minor, unsigned char *patch)
{
    int ret = 0;
    PvString *ds = NULL;
    int value = 0;
    int gotMajor = 0;
    int gotMinor = 0;
    int more = 1;
    int gotPatch = 0;
    unsigned char ch;

    if (c == NULL) {
        ret = 1;
    } else if (ver == NULL) {
        ret = 1;
    } else if (*ver == 0) {
        ret = 1;
    } else if (major == NULL) {
        ret = 1;
    } else if (minor == NULL) {
        ret = 1;
    } else if (patch == NULL) {
        ret = 1;
    } else if (dynstring_init(&ds) != 0) {
        ret = 1;
    } else {
        do {
            ch = *ver;
            if (ch == '.' || ch == 0) {
                if (ds->len == 0) {
                    ret = 3;
                } else if (strtoi(ds->text, ds->len, &value) != 1) {
                    ret = 7;
                } else if (gotMajor == 0) {
                    *major = value;
                    gotMajor = 1;
                } else if (gotMinor == 0) {
                    *minor = value;
                    gotMinor = 1;
                } else if (gotPatch == 0) {
                    *patch = value;
                    gotPatch = 1;
                } else {
                    ret = 3;
                }
                if (ret == 0) {
                    if (*ver == 0) {
                        more = 0;
                    }
                    if (dynstring_reset(ds) != 0) {
                        ret = 7;
                    }
                }
            } else if ((unsigned char)(*ver - '0') <= 9) {
                if (dynstring_append(ds, "%c", ch) != 0) {
                    ret = 7;
                }
            } else {
                ret = 3;
            }
            ver++;
        } while (more == 1 && ret == 0);
        if (dynstring_deInit(&ds) != 0) {
            ret = 1;
        }
        if (ret == 0) {
            if (gotMajor == 0 || gotMinor == 0 || gotPatch == 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
