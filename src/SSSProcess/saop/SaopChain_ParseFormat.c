/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int strtoi(const char *s, unsigned int len, void *value);

extern char s_0815693c[], s_08156940[], s_08156944[], s_0815694c[];

int SaopChain_ParseFormat(struct SaopChain *chain, const char *str, int *type, unsigned int *count, int *layout,
                          unsigned int *frames, unsigned int *rate, unsigned int *size, int *mode,
                          unsigned int *buffers, unsigned int *latency)
{
    int ret = 0;
    unsigned int n = 0;
    const char *field;
    unsigned int len;
    unsigned int total;
    unsigned int i;

    field = 0;
    len = 0;
    if (chain == 0) {
        ret = 3;
    } else if (str == 0) {
        ret = 1;
    } else {
        total = StarRec_PAL_strlen(str);
        if (SaopFieldCount(str, total, &n) != 0) {
            ret = 7;
        } else if (n < 1 || n > 9) {
            ret = 7;
        } else {
            for (i = 0; i < n && ret == 0; i++) {
                field = 0;
                len = 0;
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
                        if (count != 0) {
                            if (strtoi(field, len, count) != 1) {
                                ret = 7;
                                *count = 0;
                            } else if (*count < 1 || *count > 100) {
                                ret = 7;
                                *count = 0;
                            }
                        }
                        break;
                    case 2:
                        if (layout != 0) {
                            if (StarRec_PAL_strncmp(field, s_08156944, len) == 0)
                                *layout = 1;
                            else if (StarRec_PAL_strncmp(field, s_0815694c, len) == 0)
                                *layout = 0;
                            else
                                *layout = 2;
                        }
                        break;
                    case 3:
                        if (frames != 0) {
                            if (strtoi(field, len, frames) != 1) {
                                ret = 7;
                                *frames = 0;
                            } else if (*frames < 1 || *frames > 96000) {
                                ret = 7;
                                *frames = 0;
                            }
                        }
                        break;
                    case 4:
                        if (rate != 0) {
                            if (strtoi(field, len, rate) != 1) {
                                ret = 7;
                                *rate = 0;
                            } else if (*rate < 8000 || *rate > 96000) {
                                ret = 7;
                                *rate = 0;
                            }
                        }
                        break;
                    case 5:
                        if (size != 0) {
                            if (strtoi(field, len, size) != 1) {
                                ret = 7;
                                *size = 0;
                            } else if (*size < 3 || *size > 1024) {
                                ret = 7;
                                *size = 0;
                            }
                        }
                        break;
                    case 6:
                        if (mode != 0) {
                            if (*(unsigned char *)field == '0')
                                *mode = 0;
                            else if (*(unsigned char *)field == '1')
                                *mode = 1;
                            else
                                *mode = 2;
                        }
                        break;
                    case 7:
                        if (buffers != 0) {
                            if (strtoi(field, len, buffers) != 1) {
                                ret = 7;
                                *buffers = 0;
                            } else if (*buffers < 2 || *buffers > 100) {
                                ret = 7;
                                *buffers = 0;
                            }
                        }
                        break;
                    case 8:
                        if (latency != 0) {
                            if (strtoi(field, len, latency) != 1) {
                                ret = 7;
                                *latency = 0;
                            } else if (*latency > 10000) {
                                ret = 7;
                                *latency = 0;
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
            }
        }
    }
    return ret;
}
