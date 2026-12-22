/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int strtoi(const char *s, unsigned int len, void *value);

extern char s_0815693c[], s_08156940[];

int SaopChain_ParseDevice(struct SaopChain *chain, const char *str, int *type, char **name, unsigned int *channels,
                           unsigned int *frames, unsigned int *latency, void **output)
{
    int ret = 0;
    unsigned int n = 0;
    unsigned int len;
    const char *field;
    int index;
    unsigned int total;
    unsigned int i;
    int k;
    unsigned found;

    field = 0;
    len = 0;
    index = 0;
    k = 0;
    found = 0;

    if (chain == 0) {
        ret = 3;
    } else if (str == 0) {
        ret = 1;
    } else {
        total = StarRec_PAL_strlen(str);
        if (SaopFieldCount(str, total, &n) != 0 || n != 6) {
            ret = 7;
        } else {
            for (i = 0; i < n && ret == 0; i++) {
                if (SaopFieldGet(str, total, i, &field, &len) == 0) {
                    switch (i) {
                    case 0:
                        if (type != 0) {
                            if (StarRec_PAL_strncmp(field, s_0815693c, len) == 0)
                                *type = 0;
                            else if (StarRec_PAL_strncmp(field, s_08156940, len) == 0)
                                *type = 1;
                            else
                                *type = 2;
                        }
                        break;
                    case 1:
                        if (name != 0) {
                            *name = internStarRec_PAL_calloc(len + 1, 1);
                            if (*name == 0) {
                                ret = 2;
                            } else {
                                StarRec_PAL_memcpy(*name, field, len);
                                (*name)[len] = 0;
                            }
                        }
                        break;
                    case 2:
                        if (channels != 0) {
                            if (strtoi(field, len, channels) != 1) {
                                ret = 7;
                                *channels = 0;
                            } else if (*channels < 1 || *channels > 100) {
                                ret = 7;
                                *channels = 0;
                            }
                        }
                        break;
                    case 3:
                        if (frames != 0) {
                            if (strtoi(field, len, frames) != 1) {
                                ret = 7;
                                *frames = 0;
                            } else if (*frames < 512 || *frames > 65536) {
                                ret = 7;
                                *frames = 0;
                            }
                        }
                        break;
                    case 4:
                        if (latency != 0) {
                            if (strtoi(field, len, latency) != 1) {
                                ret = 7;
                                *latency = 0;
                            } else if (*latency > 1024) {
                                ret = 7;
                                *latency = 0;
                            }
                        }
                        break;
                    case 5:
                        if (output != 0) {
                            if (strtoi(field, len, &index) != 1) {
                                ret = 7;
                                *output = 0;
                            } else {
                                while ((!found) && (ret == 0)) {
                                    if (chain->outputs[k] != 0) {
                                        if (k == index) {
                                            found = 1;
                                            *output = chain->outputs[k];
                                        } else {
                                            k++;
                                        }
                                    } else {
                                        ret = 7;
                                    }
                                }
                            }
                        }
                        break;
                    default:
                        ret = 7;
                        break;
                    }
                } else {
                    ret = 7;
                }
                field = 0;
                len = 0;
            }
        }
    }
    return ret;
}
