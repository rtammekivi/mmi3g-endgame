#include <stdarg.h>
#include "gcf.h"

static int freeValue(int *type, GCFValue *value);
static int copyString(char **dst, const char *src);

int GCFStruct_FreeGCFAddr(GCFAddr *addr)
{
    int ret = GCF_OK;

    if (addr == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        if (addr->sub != NULL)
            GCFStruct_FreeGCFAddr(addr->sub);
        if (addr->name != NULL) {
            internStarRec_PAL_free(addr->name);
            addr->name = NULL;
        }
        internStarRec_PAL_free(addr);
    }
    return ret;
}

int GCFStruct_FreeTypeDefinition(GCFTypeDef *def)
{
    int ret = GCF_OK;

    if (def == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        if (def->sequence != NULL) {
            if (GCFStruct_FreeFV(def->sequence) != GCF_OK)
                ret = GCF_ERR_INTERNAL;
            else
                def->sequence = NULL;
        }
        if (def->of != NULL) {
            if (GCFStruct_FreeTypeDefinition(def->of) != GCF_OK)
                ret = GCF_ERR_INTERNAL;
            else
                def->of = NULL;
        }
        if (ret == GCF_OK)
            internStarRec_PAL_free(def);
    }
    return ret;
}

int GCFStruct_FreeFV(GCFFV *fv)
{
    int ret = GCF_OK;

    if (fv == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        if (fv->next != NULL && GCFStruct_FreeFV(fv->next) == GCF_OK)
            fv->next = NULL;
        if (fv->name != NULL) {
            internStarRec_PAL_free(fv->name);
            fv->name = NULL;
        }
        ret = freeValue(&fv->attribType, &fv->attrib);
        if (ret == GCF_OK) {
            ret = freeValue(&fv->valueType, &fv->value);
            if (ret == GCF_OK) {
                if (fv->typeDef != NULL) {
                    if (GCFStruct_FreeTypeDefinition(fv->typeDef) != GCF_OK)
                        ret = GCF_ERR_INTERNAL;
                    else
                        fv->typeDef = NULL;
                }
                if (ret == GCF_OK)
                    internStarRec_PAL_free(fv);
            }
        }
    }
    return ret;
}

static int freeValue(int *type, GCFValue *value)
{
    int ret = GCF_OK;

    if (type == NULL || value == NULL) {
        ret = GCF_ERR_INTERNAL;
    } else {
        switch (*type) {
        case GCF_NONE:
        case GCF_SEQUENCE:
            break;
        case GCF_IDENTIFIER:
            if (value->text != NULL) {
                internStarRec_PAL_free(value->text);
                value->text = NULL;
            }
            *type = GCF_NONE;
            break;
        case GCF_STRING:
            if (value->text != NULL) {
                internStarRec_PAL_free(value->text);
                value->text = NULL;
            }
            *type = GCF_NONE;
            break;
        case GCF_INT:
        case GCF_HASHINT:
            value->number = 0;
            *type = GCF_NONE;
            break;
        case GCF_LIST:
            if (value->list != NULL) {
                if (GCFStruct_FreeFV(value->list) != GCF_OK) {
                    ret = GCF_ERR_INTERNAL;
                } else {
                    value->list = NULL;
                    *type = GCF_NONE;
                }
            } else {
                *type = GCF_NONE;
            }
            break;
        default:
            ret = GCF_ERR_INTERNAL;
        }
    }
    return ret;
}

int GCFStruct_FreeGCFStruct(GCFStruct *gcf)
{
    int ret = GCF_OK;

    if (gcf == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        if (gcf->dest != NULL && GCFStruct_FreeGCFAddr(gcf->dest) != GCF_OK)
            ret = GCF_ERR_INTERNAL;
        if (gcf->src != NULL && GCFStruct_FreeGCFAddr(gcf->src) != GCF_OK)
            ret = GCF_ERR_INTERNAL;
        if (gcf->name != NULL) {
            internStarRec_PAL_free(gcf->name);
            gcf->name = NULL;
        }
        if (gcf->params != NULL) {
            if (GCFStruct_FreeFV(gcf->params) != GCF_OK)
                ret = GCF_ERR_INTERNAL;
            else
                gcf->params = NULL;
        }
        internStarRec_PAL_free(gcf);
    }
    return ret;
}

static int findFV(GCFFV *fv, const char *name, void *out, int type)
{
    int ret = GCF_ERR_EOF;

    if (fv == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (name == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (out == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (StarRec_PAL_strlen(name) == 0) {
        ret = GCF_ERR_PARAM;
    } else if (type == GCF_NONE) {
        ret = GCF_ERR_PARAM;
    } else {
        do {
            if ((unsigned int)(fv->valueType - GCF_LIST) <= 1 && fv->value.list != NULL) {
                ret = findFV(fv->value.list, name, out, type);
            } else if (fv->name != NULL && StarRec_PAL_strcmp(fv->name, name) == 0 && fv->valueType == type) {
                switch (type) {
                case GCF_INT:
                case GCF_HASHINT:
                    *(int **)out = &fv->value.number;
                    break;
                case GCF_IDENTIFIER:
                case GCF_STRING:
                    *(char **)out = fv->value.text;
                    break;
                }
                return GCF_OK;
            }
            fv = fv->next;
        } while (fv != NULL && ret != GCF_OK);
    }
    return ret;
}

int GCFStruct_GetFVIdentifier(GCFFV *fv, const char *name, char **value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL)
        if (name != NULL)
            if (value != NULL)
                ret = findFV(fv, name, value, GCF_IDENTIFIER);
    return ret;
}

int GCFStruct_GetFVString(GCFFV *fv, const char *name, char **value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL)
        if (name != NULL)
            if (value != NULL)
                ret = findFV(fv, name, value, GCF_STRING);
    return ret;
}

int GCFStruct_GetFVHashInt(GCFFV *fv, const char *name, int **value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL)
        if (name != NULL)
            if (value != NULL)
                ret = findFV(fv, name, value, GCF_HASHINT);
    return ret;
}

int GCFStruct_GetFVInteger(GCFFV *fv, const char *name, int **value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL)
        if (name != NULL)
            if (value != NULL)
                ret = findFV(fv, name, value, GCF_INT);
    return ret;
}

int GCFStruct_GetIdentifier(GCFStruct *gcf, const char *name, char **value)
{
    int ret = GCF_ERR_PARAM;

    if (gcf != NULL)
        if (name != NULL)
            if (value != NULL) {
                ret = GCF_ERR_EOF;
                if (gcf->params != NULL)
                    ret = findFV(gcf->params, name, value, GCF_IDENTIFIER);
            }
    return ret;
}

int GCFStruct_GetString(GCFStruct *gcf, const char *name, char **value)
{
    int ret = GCF_ERR_PARAM;

    if (gcf != NULL)
        if (name != NULL)
            if (value != NULL) {
                ret = GCF_ERR_EOF;
                if (gcf->params != NULL)
                    ret = findFV(gcf->params, name, value, GCF_STRING);
            }
    return ret;
}

int GCFStruct_GetHashInt(GCFStruct *gcf, const char *name, int **value)
{
    int ret = GCF_ERR_PARAM;

    if (gcf != NULL)
        if (name != NULL)
            if (value != NULL) {
                ret = GCF_ERR_EOF;
                if (gcf->params != NULL)
                    ret = findFV(gcf->params, name, value, GCF_HASHINT);
            }
    return ret;
}

int GCFStruct_GetInteger(GCFStruct *gcf, const char *name, int **value)
{
    int ret = GCF_ERR_PARAM;

    if (gcf != NULL)
        if (name != NULL)
            if (value != NULL) {
                ret = GCF_ERR_EOF;
                if (gcf->params != NULL)
                    ret = findFV(gcf->params, name, value, GCF_INT);
            }
    return ret;
}

int GCFStruct_GetNextFV4Name(GCFFV *fv, const char *name, GCFFV **found)
{
    int ret = GCF_ERR_EOF;

    if (name == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (found == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (StarRec_PAL_strlen(name) == 0) {
        ret = GCF_ERR_PARAM;
    } else {
        *found = fv;
        while (*found != NULL && ret != GCF_OK) {
            if ((*found)->name != NULL && StarRec_PAL_strcmp((*found)->name, name) == 0)
                ret = GCF_OK;
            else
                *found = (*found)->next;
        }
    }
    return ret;
}

int GCFStruct_CountListElements(GCFFV *list, int *count)
{
    int ret = GCF_OK;
    GCFFV *fv;
    int n;

    if (list == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (count == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (list->valueType != GCF_LIST) {
        ret = GCF_ERR_PARAM;
    } else {
        *count = 0;
        fv = list->value.list;
        if (fv != NULL) {
            n = 0;
            do {
                fv = fv->next;
                n++;
            } while (fv != NULL);
            *count = n;
        }
    }
    return ret;
}

int GCFStruct_Init(void **gcf)
{
    int ret = GCF_OK;

    if (gcf == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        *gcf = internStarRec_PAL_calloc(1, sizeof(GCFStruct));
        if (*gcf == NULL) {
            ret = GCF_ERR_MEMORY;
        } else {
            ((GCFStruct *)*gcf)->type = 0;
            ((GCFStruct *)*gcf)->ctrl = 0;
            ((GCFStruct *)*gcf)->id = 0;
            ((GCFStruct *)*gcf)->dest = NULL;
            ((GCFStruct *)*gcf)->src = NULL;
            ((GCFStruct *)*gcf)->name = NULL;
            ((GCFStruct *)*gcf)->params = NULL;
        }
    }
    return ret;
}

int GCFStruct_AddGCFSubAddr(GCFAddr **addr, GCFAddr *from)
{
    int ret = GCF_OK;
    int len;

    if (addr == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (from == NULL) {
        ret = GCF_ERR_PARAM;
    } else if ((len = StarRec_PAL_strlen(from->name)) == 0) {
        ret = GCF_ERR_PARAM;
    } else {
        *addr = internStarRec_PAL_calloc(1, sizeof(GCFAddr));
        if (*addr == NULL) {
            ret = GCF_ERR_MEMORY;
        } else {
            (*addr)->name = internStarRec_PAL_calloc(len + 1, 1);
            if ((*addr)->name == NULL) {
                internStarRec_PAL_free(*addr);
                *addr = NULL;
                ret = GCF_ERR_MEMORY;
            } else {
                StarRec_PAL_strcpy((*addr)->name, from->name);
                if (from->sub == NULL) {
                    (*addr)->sub = NULL;
                } else {
                    ret = GCFStruct_AddGCFSubAddr(&(*addr)->sub, from->sub);
                    if (ret != GCF_OK) {
                        GCFStruct_FreeGCFAddr(*addr);
                        *addr = NULL;
                    }
                }
            }
        }
    }
    return ret;
}

int GCFStruct_CreateRespHeader(GCFStruct *call, GCFStruct **resp)
{
    int ret = GCF_OK;

    if (call == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (resp == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_Init((void **)resp) != GCF_OK) {
        ret = GCF_ERR_MEMORY;
    } else if (GCFStruct_AddGCFSubAddr(&(*resp)->src, call->dest) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeGCFStruct(*resp);
    } else if (GCFStruct_AddGCFSubAddr(&(*resp)->dest, call->src) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeGCFStruct(*resp);
    } else {
        (*resp)->id = call->id;
        (*resp)->type = 2;
    }
    return ret;
}

int GCFStruct_AddGCFAddr(GCFAddr **addr, const char *name)
{
    int ret = GCF_OK;
    int len;

    if (addr == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (name == NULL) {
        ret = GCF_ERR_PARAM;
    } else if ((len = StarRec_PAL_strlen(name)) == 0) {
        ret = GCF_ERR_PARAM;
    } else {
        *addr = internStarRec_PAL_calloc(1, sizeof(GCFAddr));
        if (*addr == NULL) {
            ret = GCF_ERR_MEMORY;
        } else {
            (*addr)->name = internStarRec_PAL_calloc(len + 1, 1);
            if ((*addr)->name == NULL) {
                internStarRec_PAL_free(*addr);
                *addr = NULL;
                ret = GCF_ERR_MEMORY;
            } else {
                StarRec_PAL_strcpy((*addr)->name, name);
                (*addr)->sub = NULL;
            }
        }
    }
    return ret;
}

int GCFStruct_CreateEvnt(const char *src, const char *name, GCFStruct **evnt)
{
    int ret = GCF_OK;
    char *copy;

    if (src == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (name == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (evnt == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_Init((void **)evnt) != GCF_OK) {
        ret = GCF_ERR_MEMORY;
    } else if (GCFStruct_AddGCFAddr(&(*evnt)->src, src) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeGCFStruct(*evnt);
    } else {
        copy = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
        if (copy == NULL) {
            ret = GCF_ERR_MEMORY;
            GCFStruct_FreeGCFStruct(*evnt);
        } else {
            StarRec_PAL_strcpy(copy, name);
            (*evnt)->name = copy;
            (*evnt)->type = 4;
        }
    }
    return ret;
}

int GCFStruct_InitFV(GCFFV **fv, const char *name)
{
    int ret = GCF_OK;
    int len;

    if (fv == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        *fv = internStarRec_PAL_calloc(1, sizeof(GCFFV));
        if (*fv == NULL) {
            ret = GCF_ERR_MEMORY;
        } else if (name != NULL) {
            len = StarRec_PAL_strlen(name);
            (*fv)->name = internStarRec_PAL_calloc(len + 1, 1);
            if ((*fv)->name == NULL) {
                internStarRec_PAL_free(*fv);
                *fv = NULL;
                ret = GCF_ERR_MEMORY;
            } else {
                StarRec_PAL_strcpy((*fv)->name, name);
            }
        }
    }
    return ret;
}

int GCFStruct_AppendFV(GCFStruct *gcf, GCFFV *fv)
{
    int ret = GCF_OK;
    GCFFV *last;

    if (gcf == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (fv == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (fv->next != NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        if (gcf->params == NULL) {
            gcf->params = fv;
        } else {
            last = gcf->params;
            while (last->next != NULL)
                last = last->next;
            if (last != fv)
                last->next = fv;
            else
                ret = GCF_ERR_PARAM;
        }
    }
    return ret;
}

int GCFStruct_InitListFV(GCFFV **fv, const char *name)
{
    int ret = GCF_OK;

    if (fv == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_InitFV(fv, name) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
    } else {
        (*fv)->valueType = GCF_LIST;
    }
    return ret;
}

int GCFStruct_AppendListFV(GCFFV *list, GCFFV *fv)
{
    int ret = GCF_OK;
    GCFFV *last;

    if (list == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (fv == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (list->valueType != GCF_LIST) {
        ret = GCF_ERR_PARAM;
    } else if (fv->next != NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        if (list->value.list == NULL) {
            list->value.list = fv;
        } else {
            last = list->value.list;
            while (last->next != NULL)
                last = last->next;
            if (last != fv)
                last->next = fv;
            else
                ret = GCF_ERR_PARAM;
        }
    }
    return ret;
}

static int copyString(char **dst, const char *src)
{
    int ret = GCF_OK;

    if (dst == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (src == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        *dst = internStarRec_PAL_calloc(StarRec_PAL_strlen(src) + 1, 1);
        if (*dst == NULL)
            ret = GCF_ERR_MEMORY;
        else
            StarRec_PAL_strcpy(*dst, src);
    }
    return ret;
}

int GCFStruct_setFVValueIdentifier(GCFFV *fv, const char *value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL)
        if (value != NULL) {
            ret = freeValue(&fv->valueType, &fv->value);
            if (ret == GCF_OK) {
                ret = copyString(&fv->value.text, value);
                if (ret == GCF_OK)
                    fv->valueType = GCF_IDENTIFIER;
            }
        }
    return ret;
}

int GCFStruct_setFVValueString(GCFFV *fv, const char *value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL)
        if (value != NULL) {
            ret = freeValue(&fv->valueType, &fv->value);
            if (ret == GCF_OK) {
                ret = copyString(&fv->value.text, value);
                if (ret == GCF_OK)
                    fv->valueType = GCF_STRING;
            }
        }
    return ret;
}

int GCFStruct_setFVValueInteger(GCFFV *fv, int value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL) {
        ret = freeValue(&fv->valueType, &fv->value);
        if (ret == GCF_OK) {
            fv->value.number = value;
            fv->valueType = GCF_INT;
        }
    }
    return ret;
}

int GCFStruct_SetFV_Value(GCFFV *fv, int type, ...)
{
    int ret = GCF_ERR_PARAM;
    va_list ap;
    char *text;

    if (fv != NULL) {
        ret = freeValue(&fv->valueType, &fv->value);
        if (ret == GCF_OK) {
            va_start(ap, type);
            switch (type) {
            case GCF_IDENTIFIER:
            case GCF_STRING:
                text = va_arg(ap, char *);
                ret = GCF_ERR_PARAM;
                if (text != NULL)
                    ret = copyString(&fv->value.text, text);
                break;
            case GCF_INT:
            case GCF_HASHINT:
                fv->value.number = va_arg(ap, int);
                break;
            default:
                ret = GCF_ERR_PARAM;
            }
            va_end(ap);
            if (ret == GCF_OK)
                fv->valueType = type;
            else
                fv->valueType = GCF_NONE;
        }
    }
    return ret;
}

int GCFStruct_AppendStringListFV(GCFFV *list, const char *value)
{
    int ret = GCF_OK;
    GCFFV *fv = NULL;

    if (list == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (value == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (list->valueType != GCF_LIST) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_InitFV(&fv, NULL) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
    } else if (GCFStruct_SetFV_Value(fv, GCF_STRING, value) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    } else if (GCFStruct_AppendListFV(list, fv) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    }
    return ret;
}

int GCFStruct_AppendIntListFV(GCFFV *list, int value)
{
    int ret = GCF_OK;
    GCFFV *fv = NULL;

    if (list == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (list->valueType != GCF_LIST) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_InitFV(&fv, NULL) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
    } else if (GCFStruct_SetFV_Value(fv, GCF_INT, value) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    } else if (GCFStruct_AppendListFV(list, fv) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    }
    return ret;
}

int GCFStruct_AppendIdentListFV(GCFFV *list, const char *value)
{
    int ret = GCF_OK;
    GCFFV *fv = NULL;

    if (list == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (value == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (list->valueType != GCF_LIST) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_InitFV(&fv, NULL) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
    } else if (GCFStruct_SetFV_Value(fv, GCF_IDENTIFIER, value) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    } else if (GCFStruct_AppendListFV(list, fv) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    }
    return ret;
}

int GCFStruct_AppendStringFV(GCFStruct *gcf, const char *name, const char *value)
{
    int ret = GCF_OK;
    GCFFV *fv = NULL;

    if (gcf == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (name == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (value == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_InitFV(&fv, name) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
    } else if (GCFStruct_SetFV_Value(fv, GCF_STRING, value) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    } else if (GCFStruct_AppendFV(gcf, fv) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    }
    return ret;
}

int GCFStruct_AppendIntFV(GCFStruct *gcf, const char *name, int value)
{
    int ret = GCF_OK;
    GCFFV *fv = NULL;

    if (gcf == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (name == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_InitFV(&fv, name) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
    } else if (GCFStruct_SetFV_Value(fv, GCF_INT, value) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    } else if (GCFStruct_AppendFV(gcf, fv) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    }
    return ret;
}

int GCFStruct_AppendIdentFV(GCFStruct *gcf, const char *name, const char *value)
{
    int ret = GCF_OK;
    GCFFV *fv = NULL;

    if (gcf == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (name == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (value == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (GCFStruct_InitFV(&fv, name) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
    } else if (GCFStruct_SetFV_Value(fv, GCF_IDENTIFIER, value) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    } else if (GCFStruct_AppendFV(gcf, fv) != GCF_OK) {
        ret = GCF_ERR_INTERNAL;
        GCFStruct_FreeFV(fv);
    }
    return ret;
}

int GCFStruct_setFVAttribIdentifier(GCFFV *fv, const char *value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL)
        if (value != NULL) {
            ret = freeValue(&fv->attribType, &fv->attrib);
            if (ret == GCF_OK) {
                ret = copyString(&fv->attrib.text, value);
                if (ret == GCF_OK)
                    fv->attribType = GCF_IDENTIFIER;
            }
        }
    return ret;
}

int GCFStruct_setFVAttribString(GCFFV *fv, const char *value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL)
        if (value != NULL) {
            ret = freeValue(&fv->attribType, &fv->attrib);
            if (ret == GCF_OK) {
                ret = copyString(&fv->attrib.text, value);
                if (ret == GCF_OK)
                    fv->attribType = GCF_STRING;
            }
        }
    return ret;
}

int GCFStruct_setFVAttribInteger(GCFFV *fv, int value)
{
    int ret = GCF_ERR_PARAM;

    if (fv != NULL) {
        ret = freeValue(&fv->attribType, &fv->attrib);
        if (ret == GCF_OK) {
            fv->attrib.number = value;
            fv->attribType = GCF_INT;
        }
    }
    return ret;
}

int GCFStruct_SetFV_Attrib(GCFFV *fv, int type, ...)
{
    int ret = GCF_ERR_PARAM;
    va_list ap;
    char *text;

    if (fv != NULL && fv->name != NULL) {
        ret = freeValue(&fv->attribType, &fv->attrib);
        if (ret == GCF_OK) {
            va_start(ap, type);
            switch (type) {
            case GCF_IDENTIFIER:
            case GCF_STRING:
                text = va_arg(ap, char *);
                ret = GCF_ERR_PARAM;
                if (text != NULL)
                    ret = copyString(&fv->attrib.text, text);
                break;
            case GCF_INT:
            case GCF_HASHINT:
                fv->attrib.number = va_arg(ap, int);
                break;
            default:
                ret = GCF_ERR_PARAM;
            }
            va_end(ap);
            if (ret == GCF_OK)
                fv->attribType = type;
            else
                fv->attribType = GCF_NONE;
        }
    }
    return ret;
}

int GCFStruct_getFVAttribIdentifier(GCFFV *fv, char **value)
{
    int ret = GCF_OK;

    if (fv == NULL)
        ret = GCF_ERR_PARAM;
    else if (value == NULL)
        ret = GCF_ERR_PARAM;
    else if (*value != NULL)
        ret = GCF_ERR_PARAM;
    else
        *value = fv->attrib.text;
    return ret;
}

int GCFStruct_getFVAttribString(GCFFV *fv, char **value)
{
    int ret = GCF_OK;

    if (fv == NULL)
        ret = GCF_ERR_PARAM;
    else if (value == NULL)
        ret = GCF_ERR_PARAM;
    else if (*value != NULL)
        ret = GCF_ERR_PARAM;
    else
        *value = fv->attrib.text;
    return ret;
}

int GCFStruct_getFVAttribInteger(GCFFV *fv, int *value)
{
    int ret = GCF_OK;

    if (fv == NULL)
        ret = GCF_ERR_PARAM;
    else if (value == NULL)
        ret = GCF_ERR_PARAM;
    else
        *value = fv->attrib.number;
    return ret;
}
