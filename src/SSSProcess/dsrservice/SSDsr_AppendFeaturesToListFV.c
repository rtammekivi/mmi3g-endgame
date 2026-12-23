/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

struct DsrFeature {
    struct DsrFeature *next;
    struct DsrFeature *children;
    unsigned char *name;
    unsigned char **values;
    unsigned short attrib;
    unsigned int type;
    unsigned short count;
};

enum {
    DSR_FEATURE_IDENTS = 1,
    DSR_FEATURE_STRINGS,
    DSR_FEATURE_LIST
};

extern char s_0817169c[], s_081716f8[];

int GCFStruct_AppendIdentListFV(void *list, const char *value);
int GCFStruct_SetFV_Attrib(void *fv, int type, int attrib);
int SSDsr_AppendFeaturesToListFV(struct DsrFeature *feature, void *list, struct SSDsr *dsr) __asm__("FUN_080f1698");

static __inline__ int checkFeatureName(unsigned char *name, int *invalid)
{
    int i = 0;
    int ret = 0;

    if (name == 0) {
        ret = DSR_ERROR;
    } else {
        *invalid = ret == DSR_ERROR;
        while (*name != 0 && *invalid == 0) {
            if ((*name < 'A' || *name > 'Z') && (*name < 'a' || *name > 'z') && *name != '_' && (i == 0 || *name < '0' || *name > '9'))
                *invalid = 1;
            name++;
            i++;
        }
    }
    return ret;
}

static __inline__ int checkIdent(unsigned char *ident, int *invalid)
{
    int ret = 0;

    if (ident == 0) {
        ret = DSR_ERROR;
    } else {
        *invalid = ret == DSR_ERROR;
        while (*ident != 0 && *invalid == 0) {
            if ((*ident < '0' || *ident > '9') && (*ident < 'A' || *ident > 'Z') && (*ident < 'a' || *ident > 'z') && *ident != '_')
                *invalid = 1;
            ident++;
        }
    }
    return ret;
}

static __inline__ int replaceInFeatureName(struct SSDsr *dsr, unsigned char *name)
{
    int i = 0;
    unsigned char *p = name;
    int ret = 0;

    if (dsr == 0) {
        ret = DSR_ERROR;
    } else if (dsr->router == 0) {
        ret = DSR_ERROR;
    } else {
        while (*p != 0) {
            if ((*p < 'A' || *p > 'Z') && (*p < 'a' || *p > 'z') && *p != '_' && (i == 0 || *p < '0' || *p > '9')) {
                *p = '_';
                CDispatcher_SendError2Router(dsr->router, s_0817169c);
            }
            p++;
            i++;
        }
    }
    return ret;
}

static __inline__ int replaceInIdent(struct SSDsr *dsr, unsigned char *ident)
{
    int ret = 0;
    unsigned char *p = ident;

    if (dsr == 0) {
        ret = DSR_ERROR;
    } else if (dsr->router == 0) {
        ret = DSR_ERROR;
    } else {
        while (*p != 0) {
            if ((*p < '0' || *p > '9') && (*p < 'A' || *p > 'Z') && (*p < 'a' || *p > 'z') && *p != '_') {
                *p = '_';
                CDispatcher_SendError2Router(dsr->router, s_081716f8);
            }
            p++;
        }
    }
    return ret;
}

int SSDsr_AppendFeaturesToListFV(struct DsrFeature *feature, void *list, struct SSDsr *dsr)
{
    int ret = 0;
    int invalid;
    void *fv = 0;
    unsigned char *name = 0;
    unsigned char *ident = 0;
    unsigned char *nameCopy = 0;
    unsigned char *identCopy = 0;
    unsigned int i;
    unsigned char **values;

    invalid = 0;
    if (feature == 0) {
        ret = DSR_ERROR;
    } else if (list == 0) {
        ret = DSR_ERROR;
    } else if (dsr == 0) {
        ret = DSR_ERROR;
    } else {
        struct DsrFeature *item = feature;

        do {
            fv = 0;
            invalid = 0;
            if (checkFeatureName(item->name, &invalid) != 0) {
                ret = DSR_ERROR;
            } else {
                if (invalid) {
                    int len = StarRec_PAL_strlen(item->name);

                    if (len != 0) {
                        nameCopy = internStarRec_PAL_calloc(len + 1, 1);
                        if (nameCopy == 0)
                            ret = DSR_ERROR;
                        else if (StarRec_PAL_strcpy(nameCopy, item->name) == 0)
                            ret = DSR_ERROR;
                        else if (replaceInFeatureName(dsr, nameCopy) != 0)
                            ret = DSR_ERROR;
                        else
                            name = nameCopy;
                    }
                } else {
                    name = item->name;
                }
                if (ret == 0) {
                    if (GCFStruct_InitListFV(&fv, name) == 0 && GCFStruct_SetFV_Attrib(fv, 3, item->attrib) == 0) {
                        if (nameCopy != 0) {
                            internStarRec_PAL_free(nameCopy);
                            nameCopy = 0;
                        }
                        switch (item->type) {
                        case DSR_FEATURE_IDENTS:
                            values = item->values;
                            for (i = 0; i < item->count; i++) {
                                invalid = 0;
                                if (checkIdent(*values, &invalid) != 0) {
                                    ret = DSR_ERROR;
                                } else {
                                    if (invalid) {
                                        int len = StarRec_PAL_strlen(*values);

                                        if (len != 0) {
                                            identCopy = internStarRec_PAL_calloc(len + 1, 1);
                                            if (identCopy == 0) {
                                                ret = DSR_ERROR;
                                                i = item->count;
                                            } else if (StarRec_PAL_strcpy(identCopy, *values) == 0) {
                                                ret = DSR_ERROR;
                                                i = item->count;
                                            } else if (replaceInIdent(dsr, identCopy) != 0) {
                                                ret = DSR_ERROR;
                                                i = item->count;
                                            } else {
                                                ident = identCopy;
                                            }
                                        }
                                    } else {
                                        ident = *values;
                                    }
                                    if (ret == 0) {
                                        if (GCFStruct_AppendIdentListFV(fv, ident) != 0) {
                                            ret = DSR_ERROR;
                                            i = item->count;
                                        } else {
                                            values++;
                                        }
                                    }
                                    if (identCopy != 0) {
                                        internStarRec_PAL_free(identCopy);
                                        identCopy = 0;
                                    }
                                    ident = 0;
                                }
                            }
                            break;
                        case DSR_FEATURE_STRINGS:
                            values = item->values;
                            for (i = 0; i < item->count; i++) {
                                if (GCFStruct_AppendStringListFV(fv, *values) != 0) {
                                    ret = DSR_ERROR;
                                    i = item->count;
                                } else {
                                    values++;
                                }
                            }
                            break;
                        case DSR_FEATURE_LIST:
                            if (SSDsr_AppendFeaturesToListFV(item->children, fv, dsr) != 0)
                                ret = DSR_ERROR;
                            break;
                        default:
                            ret = DSR_ERROR;
                            break;
                        }
                    } else {
                        ret = DSR_ERROR;
                    }
                    if (ret == 0) {
                        if (GCFStruct_AppendListFV(list, fv) != 0)
                            ret = DSR_ERROR;
                    }
                }
                if (nameCopy != 0) {
                    internStarRec_PAL_free(nameCopy);
                    nameCopy = 0;
                }
                name = 0;
            }
            if (ret == 0)
                item = item->next;
        } while (item != 0 && ret == 0);
    }
    if (ret != 0 && fv != 0) {
        GCFStruct_FreeFV(fv);
        fv = 0;
    }
    return ret;
}
