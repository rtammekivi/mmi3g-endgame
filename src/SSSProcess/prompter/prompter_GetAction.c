/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct ConceptWord {
    unsigned short *text;
    int len;
};

struct ConceptParam {
    union {
        int number;
        unsigned short *text;
        struct ConceptWord **words;
    } data;
    int count;
    unsigned int type;
};

union ActionParam {
    int number;
    unsigned short *text;
};

struct PromptAction {
    union ActionParam value;
    union ActionParam count;
    union ActionParam marker;
};

int prompter_GetAction(struct PromptInst *inst, struct PromptAction *action) __asm__("FUN_08061094");

#define PARAMS ((struct ConceptParam **)inst->f124)

int prompter_GetAction(struct PromptInst *inst, struct PromptAction *action)
{
    int ret = 11;
    int done = 0;
    unsigned int word;
    unsigned int tag;
    unsigned int value;
    unsigned short *s;
    int len;
    int i;
    int pos;

    if (inst == 0) {
    } else if (action == 0) {
    } else if (inst->f216[2] == 0) {
        ret = 10;
        action->value.number = inst->f216[3];
    } else if (inst->f216[0] > 0 && inst->f216[1] == 0) {
        inst->f216[1] = 1;
        action->value.number = inst->f216[0];
        ret = 6;
    } else if (inst->f176 != 0) {
        word = *(*(unsigned int **)&inst->f176)++;
        tag = (word >> 16) & 0xff;
        value = word & 0xffff;
        inst->f216[2]--;
        while (!done) {
            switch (tag) {
            case 4:
                action->value.number = value;
                ret = 1;
                done = 1;
                continue;
            case 6:
                action->value.number = value;
                word = *(*(unsigned int **)&inst->f176)++;
                tag = (word >> 16) & 0xff;
                value = word & 0xffff;
                inst->f216[2]--;
                if (PARAMS != 0 && PARAMS[value] != 0) {
                    switch (PARAMS[value]->type) {
                    case 0:
                        action->value.number = 0;
                        ret = 0;
                        break;
                    case 1:
                        ret = 5;
                        action->count.number = PARAMS[value]->data.number;
                        break;
                    case 2:
                        action->value.number = PARAMS[value]->data.number;
                        ret = 0;
                        break;
                    case 3:
                        action->value.number = 0;
                        ret = 0;
                        break;
                    case 4:
                        action->value.number = 0;
                        ret = 0;
                        break;
                    }
                }
                break;
            case 8:
                action->value.number = value;
                ret = 6;
                break;
            case 9:
            case 10:
            case 11:
                action->marker.text = 0;
                if (tag == 10) {
                    action->value.number = value;
                    word = *(*(unsigned int **)&inst->f176)++;
                    tag = (word >> 16) & 0xff;
                    value = word & 0xffff;
                    inst->f216[2]--;
                } else {
                    action->value.number = 1;
                }
                if (tag != 11 && tag != 9) {
                    done = 1;
                } else {
                    if (tag == 11) {
                        action->count.number = value;
                        word = *(*(unsigned int **)&inst->f176)++;
                        tag = (word >> 16) & 0xff;
                        value = word & 0xffff;
                        inst->f216[2]--;
                    } else {
                        action->count.number = inst->f216[0];
                    }
                    if (tag == 9 && PARAMS != 0 && PARAMS[value] != 0) {
                        switch (PARAMS[value]->type) {
                        case 0:
                            action->marker.text = 0;
                            ret = 7;
                            break;
                        case 2:
                            s = PARAMS[value]->data.text;
                            if (s != 0) {
                                len = 0;
                                while (*s != 0) {
                                    len++;
                                    s++;
                                }
                                if (len != 0) {
                                    action->marker.text = internStarRec_PAL_calloc(len + 1, 2);
                                    if (action->marker.text != 0) {
                                        for (len = 0; PARAMS[value]->data.text[len] != 0; len++)
                                            action->marker.text[len] = PARAMS[value]->data.text[len];
                                        action->marker.text[len] = 0;
                                        ret = 7;
                                    }
                                }
                            }
                            break;
                        case 4:
                            len = 0;
                            if (PARAMS[value]->count > 0) {
                                for (i = 0; i < PARAMS[value]->count; i++) {
                                    if (PARAMS[value]->data.words[i] != 0) {
                                        len += PARAMS[value]->data.words[i]->len;
                                        if (i < PARAMS[value]->count - 1)
                                            len++;
                                    }
                                }
                                if (len != 0) {
                                    action->marker.text = internStarRec_PAL_calloc(len + 1, 2);
                                    if (action->marker.text != 0) {
                                        pos = 0;
                                        for (i = 0; i < PARAMS[value]->count; i++) {
                                            len = 0;
                                            if (PARAMS[value]->data.words[i] != 0 &&
                                                PARAMS[value]->data.words[i]->text != 0) {
                                                while (PARAMS[value]->data.words[i]->text[len] != 0)
                                                    action->marker.text[pos++] =
                                                        PARAMS[value]->data.words[i]->text[len++];
                                                if (i < PARAMS[value]->count - 1)
                                                    action->marker.text[pos++] = ' ';
                                            }
                                        }
                                        action->marker.text[pos] = 0;
                                        ret = 7;
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
                break;
            case 5:
                if (PARAMS != 0 && PARAMS[value] != 0) {
                    switch (PARAMS[value]->type) {
                    case 0:
                        action->value.number = 0;
                        ret = 0;
                        break;
                    case 2:
                        action->value.number = PARAMS[value]->data.number;
                        ret = 0;
                        break;
                    case 1:
                        action->value.number = PARAMS[value]->data.number;
                        ret = 8;
                        break;
                    }
                }
                break;
            case 14:
                ret = 12;
                break;
            case 15:
                ret = 13;
                break;
            case 16:
                action->value.number = value;
                ret = 3;
                break;
            case 17:
                if (PARAMS != 0 && PARAMS[value] != 0) {
                    switch (PARAMS[value]->type) {
                    case 0:
                        action->value.number = 0;
                        ret = 2;
                        break;
                    case 2:
                        s = PARAMS[value]->data.text;
                        if (s != 0) {
                            len = 0;
                            while (*s != 0) {
                                len++;
                                s++;
                            }
                            if (len != 0) {
                                action->value.text = internStarRec_PAL_calloc(len + 1, 2);
                                if (action->value.text != 0) {
                                    for (len = 0; PARAMS[value]->data.text[len] != 0; len++)
                                        action->value.text[len] =
                                            PARAMS[value]->data.text[len];
                                    action->value.text[len] = 0;
                                    ret = 2;
                                }
                            }
                        }
                        break;
                    case 1:
                        ret = 4;
                        action->value.number = PARAMS[value]->data.number;
                        break;
                    case 3:
                        break;
                    case 4:
                        len = 0;
                        if (PARAMS[value]->count > 0) {
                            for (i = 0; i < PARAMS[value]->count; i++) {
                                if (PARAMS[value]->data.words[i] != 0) {
                                    len += PARAMS[value]->data.words[i]->len;
                                    if (i < PARAMS[value]->count - 1)
                                        len++;
                                }
                            }
                            if (len != 0) {
                                action->value.text = internStarRec_PAL_calloc(len + 1, 2);
                                if (action->value.text != 0) {
                                    pos = 0;
                                    for (i = 0; i < PARAMS[value]->count; i++) {
                                        len = 0;
                                        if (PARAMS[value]->data.words[i] != 0 &&
                                            PARAMS[value]->data.words[i]->text != 0) {
                                            while (PARAMS[value]->data.words[i]->text[len] != 0)
                                                action->value.text[pos++] =
                                                    PARAMS[value]->data.words[i]->text[len++];
                                            if (i < PARAMS[value]->count - 1)
                                                action->value.text[pos++] = ' ';
                                        }
                                    }
                                    action->value.text[pos] = 0;
                                    ret = 2;
                                }
                            }
                        }
                        break;
                    }
                }
                break;
            case 20:
                action->value.number = value;
                ret = 9;
                break;
            default:
                break;
            }
            done = 1;
        }
    }
    return ret;
}
