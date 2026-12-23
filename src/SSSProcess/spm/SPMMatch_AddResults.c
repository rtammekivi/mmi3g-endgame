/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"
#include "result.h"
#include "response.h"

extern char s_08149904[], s_08149908[], s_08149910[], s_0814991c[], s_0814997c[], s_0814998c[];

void *internStarRec_PAL_calloc(unsigned count, unsigned size);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned size);
int StarRec_PAL_strcmp(const char *a, const char *b);
int SPMMatch_JoinStrings(const char **strings, unsigned count, char **str, unsigned *size, unsigned *length)
    __asm__("FUN_080796b4");
int SPMSortStrings(char **strings, unsigned count) __asm__("FUN_0807a7bc");
int SPMResult_GetEntry(struct SPMResult *result, unsigned index, char **str, int *value) __asm__("FUN_0808210c");
int SPMResult_GetStrings(struct SPMResult *result, struct SPMResultItem *item, unsigned column, const char ***strings,
    unsigned *count) __asm__("FUN_08082768");
int SPMResultItem_IsMarked(struct SPMResultItem *item, int *marked) __asm__("FUN_08082710");
int SPMResultItem_GetString(struct SPMResultItem *item, unsigned column, char **str) __asm__("FUN_0808273a");
int SPMMatch_AddResults(struct SPMMatcher *matcher, struct SPMResultItem **items, unsigned limit, unsigned column,
    unsigned count, struct GCFMessage *resp) __asm__("FUN_0807d378");

int SPMMatch_AddResults(struct SPMMatcher *matcher, struct SPMResultItem **items, unsigned limit, unsigned column,
    unsigned count, struct GCFMessage *resp)
{
    struct GCFFV *list;
    int marked;
    char *str;
    unsigned nparts;
    const char **parts;
    unsigned length;
    unsigned size;
    struct GCFFV *item;
    struct GCFFV *confidence;
    struct GCFFV *error;
    unsigned k;
    struct GCFFV *last;
    char **strs;
    unsigned n;
    int found;
    int phonetic;
    unsigned max;
    unsigned i;
    int ret;

    k = 0;
    str = 0;
    list = 0;
    error = 0;
    confidence = 0;
    item = 0;
    last = 0;
    strs = 0;
    n = 0;
    found = 0;
    marked = 0;
    parts = 0;
    nparts = 0;
    size = 0;
    length = 0;
    phonetic = 0;
    max = 0;
    ret = 1;
    i = 0;
    if (matcher != 0 && items != 0 && resp != 0) {
        if (GCFStruct_InitFV(&list, s_0814997c) != 0) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        } else {
            list->type = 5;
            list->value.list = 0;
            last = 0;
        }
        if (ret == 1) {
            if (limit > 20)
                max = 20;
            else
                max = limit;
            if (max != 0) {
                strs = internStarRec_PAL_calloc(max, sizeof(*strs));
                if (strs == 0) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                } else {
                    while (i < count && ret == 1 && found == 0) {
                        if (SPMResultItem_IsMarked(items[i], &marked) == 0) {
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        } else if (marked == 1) {
                            found = marked;
                        } else {
                            i++;
                        }
                    }
                    if (ret == 1) {
                        if (SPMResult_GetEntry(matcher->result, column, &str, &marked) != 1) {
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        } else if (StarRec_PAL_strcmp(str, s_08149904) == 0) {
                            phonetic = 1;
                        } else if (StarRec_PAL_strcmp(str, s_08149908) == 0) {
                            phonetic = 1;
                        }
                    }
                    while (n < max && ret == 1 && i < count) {
                        struct SPMResultItem *entry = items[i];

                        size = 0;
                        if (phonetic == 1) {
                            if (SPMResult_GetStrings(matcher->result, entry, column, &parts, &nparts) != 1) {
                                matcher->state = 4;
                                matcher->error = 6;
                                ret = 0;
                            } else if (SPMMatch_JoinStrings(parts, nparts, &strs[n], &size, &length) != 1) {
                                matcher->state = 4;
                                matcher->error = 6;
                                ret = 0;
                            } else {
                                i++;
                                n++;
                            }
                        } else if (SPMResultItem_GetString(entry, column, &str) != 1) {
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        } else {
                            length = StarRec_PAL_strlen(str);
                            strs[n] = internStarRec_PAL_calloc(length + 1, 1);
                            if (strs[n] == 0) {
                                matcher->state = 4;
                                matcher->error = 6;
                                ret = 0;
                            } else {
                                StarRec_PAL_memcpy(strs[n], str, length);
                                i++;
                                n++;
                            }
                        }
                    }
                }
                if (n > 0 && ret == 1) {
                    if (matcher->f32[2] == 1) {
                        if (SPMSortStrings(strs, n) != 1) {
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        }
                    }
                    while (k < n && ret == 1 && strs != 0 && list != 0) {
                        str = strs[k];
                        if (GCFStruct_InitFV(&item, 0) != 0) {
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        } else if (GCFStruct_SetFV_Value(item, 2, str) != 0) {
                            GCFStruct_FreeFV(item);
                            matcher->state = 4;
                            matcher->error = 6;
                            ret = 0;
                        } else {
                            if (k == 0) {
                                list->value.list = item;
                                last = item;
                            } else if (last != 0) {
                                last->next = item;
                                last = item;
                            }
                            item = 0;
                        }
                        k++;
                    }
                }
            }
            if (ret == 1) {
                if (GCFStruct_AppendFV(&resp->gcf, list) != 0) {
                    GCFStruct_FreeFV(list);
                    matcher->state = 4;
                    matcher->error = 6;
                    list = 0;
                    ret = 0;
                }
            } else if (list != 0) {
                GCFStruct_FreeFV(list);
                list = 0;
            }
            if (ret == 1) {
                if (GCFStruct_InitFV(&confidence, s_0814998c) != 0) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                } else if (GCFStruct_SetFV_Value(confidence, 3, 0) != 0) {
                    GCFStruct_FreeFV(confidence);
                    matcher->state = 4;
                    matcher->error = 6;
                    confidence = 0;
                    ret = 0;
                } else if (GCFStruct_AppendFV(&resp->gcf, confidence) != 0) {
                    GCFStruct_FreeFV(confidence);
                    matcher->state = 4;
                    matcher->error = 6;
                    confidence = 0;
                    ret = 0;
                } else if (GCFStruct_InitFV(&error, s_08149910) != 0) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 0;
                } else if (GCFStruct_SetFV_Value(error, 1, s_0814991c) != 0) {
                    GCFStruct_FreeFV(error);
                    matcher->state = 4;
                    matcher->error = 6;
                    error = 0;
                    ret = 0;
                } else if (GCFStruct_AppendFV(&resp->gcf, error) != 0) {
                    GCFStruct_FreeFV(error);
                    matcher->state = 4;
                    matcher->error = 6;
                    error = 0;
                    ret = 0;
                }
            }
        }
    } else {
        ret = 0;
    }
    if (strs != 0) {
        for (i = 0; i < max; i++) {
            if (strs[i] != 0) {
                internStarRec_PAL_free(strs[i]);
                strs[i] = 0;
            }
        }
        internStarRec_PAL_free(strs);
    }
    if (ret != 1 && matcher != 0 && resp != 0 && resp->values != 0) {
        GCFStruct_FreeFV(resp->values);
        resp->values = 0;
    }
    return ret;
}
