#include "scp.h"

int dynstring_init(char ***ds);
int dynstring_reset(char **ds);
int dynstring_deInit(char ***ds);
int dynstring_append(char **ds, const char *format, ...);
int sConfig_ParseLine(const char *text, char ***prefix, char ***key, char ***value) __asm__("FUN_0000db70");

extern const char stringFormat[] __attribute__((visibility("hidden")));

int sConfig_ParseLine(const char *text, char ***prefix, char ***key, char ***value)
{
    int ret = 0;
    char **tmp = NULL;
    int done = 0;
    unsigned int empty = 0;
    const unsigned char *p;

    if (text == NULL) {
        ret = 2;
    } else if (prefix == NULL) {
        ret = 2;
    } else if (key == NULL) {
        ret = 2;
    } else if (value == NULL) {
        ret = 2;
    } else {
        *prefix = NULL;
        *key = NULL;
        *value = NULL;
        p = (const unsigned char *)text;
        if ((*p != 0) & (*p != '#')) {
            if (dynstring_init(&tmp) != 0) {
                ret = 3;
            }
            while ((ret == 0) & (done != 1)) {
                switch (*p) {
                case '.':
                    if (tmp[1] == NULL || dynstring_init(prefix) != 0 ||
                        dynstring_append(*prefix, stringFormat, tmp[0]) != 0 || dynstring_reset(tmp) != 0) {
                        ret = 3;
                    }
                    break;
                case '=':
                    if (tmp[1] == NULL || dynstring_init(key) != 0 ||
                        dynstring_append(*key, stringFormat, tmp[0]) != 0 || dynstring_reset(tmp) != 0) {
                        ret = 3;
                    } else {
                        done = 1;
                    }
                    break;
                case 0:
                    if (*key != NULL || *prefix != NULL || dynstring_deInit(&tmp) != 0) {
                        ret = 3;
                    } else {
                        done = 1;
                        empty = 1;
                    }
                    break;
                case ' ':
                case '\t':
                    break;
                default:
                    if (dynstring_append(tmp, "%c", *p) != 0) {
                        ret = 3;
                    }
                    break;
                }
                if ((ret == 0) & (done != 1)) {
                    p++;
                }
            }
            if ((ret == 0) & !empty) {
                if (dynstring_init(value) != 0) {
                    ret = 3;
                } else {
                    if (*p == '=') {
                        p++;
                        while ((*p == ' ') | (*p == '\t')) {
                            p++;
                        }
                    }
                    while ((*p != 0) & (ret == 0)) {
                        if (*p == ',') {
                            if (dynstring_append(*value, "%c", ',') != 0 || dynstring_reset(tmp) != 0) {
                                ret = 3;
                            } else {
                                p++;
                                while ((*p == ' ') | (*p == '\t')) {
                                    p++;
                                }
                            }
                        } else if ((*p == ' ') | (*p == '\t')) {
                            if (dynstring_append(tmp, "%c", *p) != 0) {
                                ret = 3;
                            } else {
                                p++;
                            }
                        } else {
                            if (tmp[1] != NULL) {
                                if (dynstring_append(*value, stringFormat, tmp[0]) != 0 || dynstring_reset(tmp) != 0) {
                                    ret = 3;
                                }
                            }
                            if (ret == 0) {
                                if (dynstring_append(*value, "%c", *p) != 0) {
                                    ret = 3;
                                } else {
                                    p++;
                                }
                            }
                        }
                    }
                    if (ret == 0 && (*value)[1] == NULL) {
                        ret = 3;
                    }
                }
            }
        }
        if (tmp != NULL) {
            if (dynstring_deInit(&tmp) != 0) {
                ret = 3;
            }
        }
        if (ret != 0) {
            if (*prefix != NULL) {
                dynstring_deInit(prefix);
            }
            if (*key != NULL) {
                dynstring_deInit(key);
            }
            if (*value != NULL) {
                dynstring_deInit(value);
            }
        }
    }
    return ret;
}
