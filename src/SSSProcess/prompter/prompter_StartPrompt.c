/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int StarRec_PAL_rand(void);
int prompter_StartPrompt(struct PromptInst *inst, int id, int userlevel, int params) __asm__("FUN_08060ef4");

int prompter_StartPrompt(struct PromptInst *inst, int id, int userlevel, int params)
{
    unsigned int *p;
    unsigned int word;
    unsigned int tag;
    unsigned int value;
    int n;
    int skip = 0;
    int done = 0;
    int found = 0;
    int ret = 1;

    if (inst == 0) {
        ret = 6;
    } else if (inst->f168 == 0) {
        ret = 6;
    } else if (id < 0) {
        ret = 6;
    } else if (userlevel < 0) {
        ret = 6;
    } else {
        p = inst->f168;
        inst->f216[0] = 0;
        inst->f216[1] = 1;
        inst->f216[3] = 0;
        word = *p++;
        inst->f124 = params;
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
                    value = word & 0xffff;
                    if (tag == 12) {
                        inst->f216[0] = value;
                        word = *p++;
                        tag = (word >> 16) & 0xff;
                        value = word & 0xffff;
                    }
                    if (tag != 1) {
                        ret = 9;
                    } else {
                        while (!found) {
                            switch (tag) {
                            case 1:
                                if ((value & (1 << userlevel)) != 0) {
                                    value = *p++;
                                    found = 1;
                                } else {
                                    value = *p++;
                                    p += value >> 2;
                                }
                                break;
                            case 0:
                                ret = 2;
                                found = 1;
                                break;
                            default:
                                ret = 5;
                                found = 1;
                                break;
                            }
                            if (ret == 1) {
                                word = *p++;
                                tag = (word >> 16) & 0xff;
                                value = word & 0xffff;
                            }
                        }
                        if (ret == 1) {
                            if (tag != 3) {
                                ret = 9;
                            } else {
                                skip = StarRec_PAL_rand() % (int)value;
                                value = *p++;
                                while (skip != 0) {
                                    p += value >> 2;
                                    value = *p++;
                                    skip--;
                                }
                                if (value & 3) {
                                    ret = 9;
                                } else {
                                    inst->f216[2] = value >> 2;
                                    inst->f176 = (int)p;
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
