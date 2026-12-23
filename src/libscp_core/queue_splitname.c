#include "scp.h"

int sField_Copy(const char *text, unsigned int index, char **out) __asm__("FUN_000391d8");
int sDecimal_Parse(const char *text, unsigned int *out) __asm__("FUN_000392fc");
int sQueue_SplitName(char *name, char *arg, char **out, unsigned int *major, unsigned int *minor, int mode)
    __asm__("FUN_000393c8");

int sQueue_SplitName(char *name, char *arg, char **out, unsigned int *major, unsigned int *minor, int mode)
{
    int ret = 0;
    char *base;
    char *min;
    char *maj;

    if (name == NULL || out == NULL) {
        ret = 4;
    } else if (mode == 1) {
        if (minor == NULL || major == NULL) {
            ret = 4;
        } else {
            min = NULL;
            maj = NULL;
            base = NULL;
            if (arg != NULL) {
                ret = sField_Copy(arg, 0, &base);
                if (ret == 0) {
                    if (base == NULL) {
                        ret = sField_Copy(name, 0, &base);
                        if (ret == 0 && base == NULL) {
                            ret = 4;
                        }
                    }
                    if (ret == 0) {
                        *out = base;
                        ret = sField_Copy(arg, 2, &min);
                        if (ret == 0) {
                            ret = sField_Copy(arg, 1, &maj);
                            if (ret == 0) {
                                if (min == NULL) {
                                    ret = sField_Copy(name, 2, &min);
                                }
                                if (ret == 0 && maj == NULL) {
                                    char **pm = &base;

                                    __asm__ ("" : "+r" (pm));
                                    sField_Copy(name, 1, pm + 2);
                                }
                            }
                        }
                    }
                }
            } else {
                ret = sField_Copy(name, 0, &base);
                if (ret == 0) {
                    ret = sField_Copy(name, 2, &min);
                    if (ret == 0) {
                        char **pm = &base;

                        __asm__ ("" : "+r" (pm));
                        sField_Copy(name, 1, pm + 2);
                    }
                }
            }
            *out = base;
            if (maj == NULL || min == NULL || base == NULL) {
                ret = 4;
            } else {
                ret = sDecimal_Parse(maj, major);
                if (ret == 0) {
                    ret = sDecimal_Parse(min, minor);
                }
            }
            if (min != NULL) {
                internStarRec_PAL_free(min);
            }
            if (maj != NULL) {
                internStarRec_PAL_free(maj);
            }
        }
    } else if (mode == 2) {
        if (arg != NULL) {
            *out = arg;
        } else {
            *out = name;
        }
    } else {
        ret = 4;
    }
    return ret;
}
