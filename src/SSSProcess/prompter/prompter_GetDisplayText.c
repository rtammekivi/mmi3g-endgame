/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct ConceptParam {
    void *data;
    int count;
    int type;
};

void *internStarRec_PAL_realloc(void *p, unsigned int size);
extern unsigned short d_0817f634[];

int prompter_GetDisplayText(struct PromptInst *inst, int id, struct ConceptParam **params,
                            void **text) __asm__("FUN_080615f0");

int prompter_GetDisplayText(struct PromptInst *inst, int id, struct ConceptParam **params, void **text)
{
    unsigned int tag;
    const unsigned short *q;
    unsigned int value;
    int n;
    int left;
    int total;
    unsigned int *p;
    void *buf;
    const unsigned short *src;
    int len;
    unsigned int word;
    int pos = 0;
    int done = 0;
    int ret = 1;
    int stop = 0;
    unsigned short *dst;

    if (inst == 0) {
        ret = 6;
    } else if (inst->f172 == 0) {
        ret = 6;
    } else if (id < 0) {
        ret = 6;
    } else if (text == 0) {
        ret = 6;
    } else if (*text != 0) {
        ret = 6;
    } else {
        p = inst->f172;
        word = *p++;
        tag = (word >> 16) & 0xff;
        n = word & 0xffff;
        if (tag != 2) {
            ret = 9;
        } else if (n == 0) {
            ret = 9;
        } else {
            do {
                word = *p++;
                n--;
                tag = (word >> 16) & 0xff;
                value = word & 0xffff;
                if (tag != 19) {
                    ret = 9;
                    done = 1;
                } else if (value == id) {
                    done = 1;
                } else {
                    value = *p++;
                    if (value & 3) {
                        ret = 9;
                        done = 1;
                    } else {
                        p += value >> 2;
                    }
                }
            } while (n != 0 && done != 1);
            if (ret == 1) {
                if (done != 1) {
                    ret = 3;
                } else {
                    p++;
                    word = *p++;
                    tag = (word >> 16) & 0xff;
                    if (tag != 1) {
                        ret = 9;
                    } else {
                        p++;
                        word = *p++;
                        tag = (word >> 16) & 0xff;
                        value = word & 0xffff;
                        if (tag != 3) {
                            ret = 9;
                        } else if (value != 1) {
                            ret = 9;
                        } else {
                            value = *p++;
                            if (value & 3) {
                                ret = 9;
                            } else {
                                left = value >> 2;
                                word = *p++;
                                left--;
                                tag = (word >> 16) & 0xff;
                                value = word & 0xffff;
                                for (; !stop;) {
                                    src = 0;
                                    switch (tag) {
                                    case 4:
                                        if (inst->prompts144 != 0) {
                                            src = (const unsigned short *)inst->prompts144[value];
                                        } else {
                                            ret = 9;
                                            stop = 1;
                                        }
                                        break;
                                    case 5:
                                        if (params == 0) {
                                            ret = 9;
                                            stop = 1;
                                        } else if (params[value] == 0) {
                                            ret = 9;
                                            stop = 1;
                                        } else {
                                            switch (params[value]->type) {
                                            case 0:
                                                src = d_0817f634;
                                                break;
                                            case 2:
                                                src = params[value]->data;
                                                break;
                                            default:
                                                if (*text != 0) {
                                                    internStarRec_PAL_free(*text);
                                                    *text = 0;
                                                }
                                                ret = 9;
                                                stop = 1;
                                                break;
                                            }
                                        }
                                        break;
                                    case 0:
                                        if (*text != 0) {
                                            internStarRec_PAL_free(*text);
                                            *text = 0;
                                        }
                                        stop = 1;
                                        ret = 9;
                                        break;
                                    default:
                                        if (*text != 0) {
                                            internStarRec_PAL_free(*text);
                                            *text = 0;
                                        }
                                        ret = 9;
                                        stop = 1;
                                        break;
                                    }
                                    if (stop != 1) {
                                        if (src != 0) {
                                            len = 0;
                                            while (src[len] != 0)
                                                len++;
                                            total = pos + len;
                                            buf = internStarRec_PAL_realloc(*text, total * 2 + 2);
                                            if (buf == 0) {
                                                stop = 0;
                                                ret = 7;
                                                left = 0;
                                            } else {
                                                *text = buf;
                                                dst = (unsigned short *)*text + pos;
                                                pos = total + 1;
                                                for (q = src; *q != 0; q++)
                                                    *dst++ = *q;
                                                if (len > 0)
                                                    *dst = ' ';
                                                else
                                                    pos--;
                                            }
                                        }
                                        if (left == 0) {
                                            if (*text != 0) {
                                                if (pos == 0)
                                                    pos = 1;
                                                dst = (unsigned short *)*text + pos;
                                                *(dst - 1) = 0;
                                            }
                                            stop = 1;
                                        } else {
                                            word = *p++;
                                            left--;
                                            tag = (word >> 16) & 0xff;
                                            value = word & 0xffff;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
