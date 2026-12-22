/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"
#include "concept.h"

int GCFStruct_GetNextFV4Name(void *fv, const char *name, struct GCFFv **out);
int StarRecUniConv_Init(void **conv, const char *charset, int a, int b, int c);
int StarRecUniConv_Deinit(void **conv);
int StarRecUniConv_UTF8ToX(void *conv, const char *in, void *out, unsigned int *len);
void *internStarRec_PAL_realloc(void *p, unsigned int size);

int prompterParsePromptParameter(struct GCFStruct *gcf, struct ConceptParam ***params,
                                 int *numParams) __asm__("FUN_08057034");

extern char s_08122094[], s_0812209c[];

int prompterParsePromptParameter(struct GCFStruct *gcf, struct ConceptParam ***params, int *numParams)
{
    struct ConceptParam **tmp;
    struct ConceptParam **list = 0;
    int n = 0;
    struct GCFFv *fv = 0;
    unsigned int len = 0;
    struct GCFFv *item;
    void *conv = 0;
    int ret = 1;
    struct ConceptWord **words;
    struct ConceptWord *word;

    if (gcf == 0) {
        ret = 6;
    } else if (params == 0) {
        ret = 6;
    } else if (numParams == 0) {
        ret = 6;
        *params = 0;
    } else if (GCFStruct_GetNextFV4Name(*(void **)(&gcf->name + 1), s_08122094, &fv) != 0) {
        *params = 0;
        *numParams = 0;
    } else if (fv->type != 5) {
        *params = 0;
        *numParams = 0;
        ret = 6;
    } else if (fv->value == 0) {
        *params = 0;
        *numParams = 0;
    } else {
        fv = (struct GCFFv *)fv->value;
        for (; fv != 0 && ret == 1;) {
            tmp = internStarRec_PAL_realloc(list, n * sizeof(*list) + sizeof(*list));
            if (tmp == 0) {
                if (list != 0 && *list != 0) {
                    internStarRec_PAL_free(*list);
                    *list = 0;
                    internStarRec_PAL_free(list);
                    list = 0;
                }
                ret = 7;
            } else {
                list = tmp;
                list[n] = internStarRec_PAL_calloc(1, sizeof(struct ConceptParam));
                if (list[n] == 0) {
                    internStarRec_PAL_free(*list);
                    *list = 0;
                    internStarRec_PAL_free(list);
                    list = 0;
                    ret = 7;
                } else {
                    switch (fv->type) {
                    case 1:
                        list[n]->type = 0;
                        break;
                    case 2:
                        list[n]->type = 2;
                        if (StarRecUniConv_Init(&conv, s_0812209c, 0, 0, 0) != 0) {
                            if (*list != 0) {
                                internStarRec_PAL_free(*list);
                                *list = 0;
                            }
                            internStarRec_PAL_free(list);
                            list = 0;
                            ret = 9;
                        } else if (StarRecUniConv_UTF8ToX(conv, fv->value, list[n], &len) != 0) {
                            if (list != 0) {
                                if (list[n]->data.text != 0) {
                                    internStarRec_PAL_free(list[n]->data.text);
                                    list[n]->data.text = 0;
                                }
                                if (*list != 0) {
                                    internStarRec_PAL_free(*list);
                                    *list = 0;
                                }
                                internStarRec_PAL_free(list);
                                list = 0;
                            }
                            ret = 9;
                        } else if (len == 0) {
                            if (list != 0) {
                                if (list[n]->data.text != 0) {
                                    internStarRec_PAL_free(list[n]->data.text);
                                    list[n]->data.text = 0;
                                }
                                if (*list != 0) {
                                    internStarRec_PAL_free(*list);
                                    *list = 0;
                                }
                                internStarRec_PAL_free(list);
                                list = 0;
                            }
                            ret = 9;
                        }
                        if (conv != 0 && StarRecUniConv_Deinit(&conv) != 0) {
                            if (list != 0) {
                                if (list[n]->data.text != 0) {
                                    internStarRec_PAL_free(list[n]->data.text);
                                    list[n]->data.text = 0;
                                }
                                if (*list != 0) {
                                    internStarRec_PAL_free(*list);
                                    *list = 0;
                                }
                                internStarRec_PAL_free(list);
                                list = 0;
                            }
                            ret = 9;
                        }
                        len = 0;
                        break;
                    case 3:
                        list[n]->type = 1;
                        list[n]->data.text = (unsigned short *)fv->value;
                        break;
                    case 5:
                        item = (struct GCFFv *)fv->value;
                        if (item->type == 2) {
                            words = 0;
                            list[n]->type = 4;
                            list[n]->data.words = words;
                            list[n]->count = 0;
                            while (item != 0 && ret == 1) {
                                len = 0;
                                list[n]->count++;
                                words = internStarRec_PAL_realloc(list[n]->data.text, list[n]->count * sizeof(*words));
                                if (words == 0) {
                                    internStarRec_PAL_free(*list);
                                    *list = 0;
                                    internStarRec_PAL_free(list);
                                    list = 0;
                                    ret = 7;
                                } else {
                                    list[n]->data.words = words;
                                    word = internStarRec_PAL_calloc(1, sizeof(*word));
                                    if (word == 0) {
                                        internStarRec_PAL_free(list[n]->data.text);
                                        list[n]->data.text = 0;
                                        internStarRec_PAL_free(*list);
                                        *list = 0;
                                        internStarRec_PAL_free(list);
                                        list = 0;
                                        ret = 7;
                                    } else {
                                        list[n]->data.words[list[n]->count - 1] = word;
                                        if (StarRecUniConv_Init(&conv, s_0812209c, 0, 0, 0) != 0) {
                                            if (list != 0) {
                                                if (list[n]->data.text != 0) {
                                                    internStarRec_PAL_free(list[n]->data.text);
                                                    list[n]->data.text = 0;
                                                }
                                                if (*list != 0) {
                                                    internStarRec_PAL_free(*list);
                                                    *list = 0;
                                                }
                                                internStarRec_PAL_free(list);
                                                list = 0;
                                            }
                                            if (word != 0) {
                                                internStarRec_PAL_free(word);
                                                word = 0;
                                            }
                                            ret = 9;
                                        } else if (StarRecUniConv_UTF8ToX(conv, item->value, word, &len) != 0) {
                                            if (list != 0) {
                                                if (list[n]->data.text != 0) {
                                                    internStarRec_PAL_free(list[n]->data.text);
                                                    list[n]->data.text = 0;
                                                }
                                                if (*list != 0) {
                                                    internStarRec_PAL_free(*list);
                                                    *list = 0;
                                                }
                                                internStarRec_PAL_free(list);
                                                list = 0;
                                            }
                                            if (word != 0) {
                                                if (word->text != 0) {
                                                    internStarRec_PAL_free(word->text);
                                                    word->text = 0;
                                                }
                                                internStarRec_PAL_free(word);
                                                word = 0;
                                            }
                                            ret = 9;
                                        } else if (len == 0) {
                                            if (list != 0) {
                                                if (list[n]->data.text != 0) {
                                                    internStarRec_PAL_free(list[n]->data.text);
                                                    list[n]->data.text = 0;
                                                }
                                                if (*list != 0) {
                                                    internStarRec_PAL_free(*list);
                                                    *list = 0;
                                                }
                                                internStarRec_PAL_free(list);
                                                list = 0;
                                            }
                                            if (word != 0) {
                                                if (word->text != 0) {
                                                    internStarRec_PAL_free(word->text);
                                                    word->text = 0;
                                                }
                                                internStarRec_PAL_free(word);
                                                word = 0;
                                            }
                                            ret = 9;
                                        } else {
                                            word->len = len - 1;
                                        }
                                        if (conv != 0 && StarRecUniConv_Deinit(&conv) != 0) {
                                            if (list != 0) {
                                                if (list[n]->data.text != 0) {
                                                    internStarRec_PAL_free(list[n]->data.text);
                                                    list[n]->data.text = 0;
                                                }
                                                if (*list != 0) {
                                                    internStarRec_PAL_free(*list);
                                                    *list = 0;
                                                }
                                                internStarRec_PAL_free(list);
                                                list = 0;
                                            }
                                            if (word != 0) {
                                                if (word->text != 0) {
                                                    internStarRec_PAL_free(word->text);
                                                    word->text = 0;
                                                }
                                                internStarRec_PAL_free(word);
                                            }
                                            ret = 9;
                                        }
                                    }
                                }
                                item = item->next;
                            }
                        } else {
                            internStarRec_PAL_free(*list);
                            *list = 0;
                            internStarRec_PAL_free(list);
                            list = 0;
                            ret = 9;
                        }
                        len = 0;
                        break;
                    case 4:
                        ret = 6;
                        break;
                    default:
                        ret = 6;
                        break;
                    }
                    n++;
                    fv = fv->next;
                }
            }
        }
        if (ret == 1) {
            *params = list;
            *numParams = n;
        } else {
            *params = 0;
            *numParams = 0;
        }
    }
    return ret;
}
