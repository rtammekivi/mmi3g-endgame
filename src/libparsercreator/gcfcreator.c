#include "gcf.h"

static int printFVList(GCFString *buf, GCFFV *fv, int depth);
static int printTypeDef(GCFString *buf, GCFTypeDef *def, int depth);

static int printAddr(GCFString *buf, GCFAddr *addr)
{
    int ret = 1;

    if (buf != NULL && addr != NULL) {
        ret = GCFString_Appendf(buf, "%s", addr->name);
        if (ret == 0 && addr->sub != NULL) {
            ret = GCFString_Appendf(buf, ".");
            if (ret == 0)
                ret = printAddr(buf, addr->sub);
        }
    }
    return ret;
}

static __inline int printString(GCFString *buf, const char *text)
{
    int ret = 1;

    if (buf != NULL && text != NULL) {
        ret = GCFString_Appendf(buf, "'");
        if (ret == 0 && GCFString_AppendQuoted(text, buf) == 0)
            ret = GCFString_Appendf(buf, "'");
    }
    return ret;
}

static int printValue(GCFString *buf, int type, void *value, int depth)
{
    int ret = 0;

    if (buf == NULL) {
        ret = 1;
    } else {
        switch (type) {
        case GCF_NONE:
            break;
        case GCF_IDENTIFIER:
            ret = GCFString_Appendf(buf, "%s", value != NULL ? value : "<empty>");
            break;
        case GCF_STRING:
            if (value == NULL)
                value = "";
            ret = printString(buf, value);
            break;
        case GCF_HASHINT:
            ret = GCFString_Appendf(buf, "#");
        case GCF_INT:
            if (ret == 0)
                ret = GCFString_Appendf(buf, "%d", value);
            break;
        case GCF_LIST:
            ret = GCFString_Appendf(buf, "{ ");
            if (ret == 0) {
                ret = printFVList(buf, value, depth + 1);
                if (ret == 0)
                    ret = GCFString_Appendf(buf, " }");
            }
            break;
        default:
            ret = 1;
        }
    }
    return ret;
}

static int printFVList(GCFString *buf, GCFFV *fv, int depth)
{
    int ret = 0;

    if (buf == NULL) {
        ret = 1;
    } else {
        while (ret == 0 && fv != NULL) {
            if (fv->name != NULL) {
                ret = GCFString_Appendf(buf, "%s", fv->name);
                if (ret == 0 && fv->typeDef != NULL) {
                    ret = GCFString_Appendf(buf, ":");
                    if (ret == 0)
                        ret = printTypeDef(buf, fv->typeDef, depth);
                }
                if (ret == 0 && fv->attribType != GCF_NONE) {
                    ret = GCFString_Appendf(buf, "(");
                    if (ret == 0) {
                        ret = printValue(buf, fv->attribType, fv->attrib.list, depth);
                        if (ret == 0)
                            ret = GCFString_Appendf(buf, ")");
                    }
                }
                if (ret == 0 && fv->valueType != GCF_NONE)
                    ret = GCFString_Appendf(buf, "=");
            }
            if (ret == 0) {
                ret = printValue(buf, fv->valueType, fv->value.list, depth);
                if (ret == 0) {
                    fv = fv->next;
                    if (fv != NULL) {
                        if (depth == 0)
                            ret = GCFString_Appendf(buf, " ");
                        else
                            ret = GCFString_Appendf(buf, ", ");
                    }
                }
            }
        }
    }
    return ret;
}

static int printTypeDef(GCFString *buf, GCFTypeDef *def, int depth)
{
    int ret = 1;

    if (buf != NULL && def != NULL) {
        switch (def->type) {
        case GCF_IDENTIFIER:
            if (def->sequence == NULL) {
                ret = GCFString_Appendf(buf, "IDENTIFIER");
            } else {
                ret = GCFString_Appendf(buf, "[");
                if (ret == 0) {
                    ret = printFVList(buf, def->sequence, depth + 1);
                    if (ret == 0)
                        ret = GCFString_Appendf(buf, "]");
                }
            }
            break;
        case GCF_STRING:
            ret = GCFString_Appendf(buf, "STRING");
            break;
        case GCF_INT:
            ret = GCFString_Appendf(buf, "INT");
            break;
        case GCF_HASHINT:
            break;
        case GCF_LIST:
            ret = GCFString_Appendf(buf, "LIST (%d) OF ", def->count);
            if (ret == 0)
                ret = printTypeDef(buf, def->of, depth);
            break;
        case GCF_SEQUENCE:
            if (def->sequence == NULL) {
                ret = GCFString_Appendf(buf, "SEQUENCE");
            } else {
                ret = GCFString_Appendf(buf, "{");
                if (ret == 0) {
                    ret = printFVList(buf, def->sequence, depth + 1);
                    if (ret == 0)
                        ret = GCFString_Appendf(buf, "}");
                }
            }
            break;
        }
    }
    return ret;
}

static __inline int printCall(GCFString *buf, GCFStruct *gcf)
{
    int ret = 1;

    if (buf != NULL && gcf != NULL) {
        ret = GCFString_Appendf(buf, "CALL ");
        if (ret == 0) {
            ret = printAddr(buf, gcf->dest);
            if (ret == 0) {
                ret = GCFString_Appendf(buf, ":%d ", gcf->id);
                if (ret == 0)
                    ret = printAddr(buf, gcf->src);
            }
        }
    }
    return ret;
}

static __inline int printResp(GCFString *buf, GCFStruct *gcf)
{
    int ret = 1;

    if (buf != NULL && gcf != NULL) {
        ret = GCFString_Appendf(buf, "RESP ");
        if (ret == 0) {
            ret = printAddr(buf, gcf->src);
            if (ret == 0) {
                ret = GCFString_Appendf(buf, ":%d ", gcf->id);
                if (ret == 0)
                    ret = printAddr(buf, gcf->dest);
            }
        }
    }
    return ret;
}

static __inline int printAbrt(GCFString *buf, GCFStruct *gcf)
{
    int ret = 1;

    if (buf != NULL && gcf != NULL) {
        ret = GCFString_Appendf(buf, "ABRT ");
        if (ret == 0) {
            ret = printAddr(buf, gcf->dest);
            if (ret == 0) {
                ret = GCFString_Appendf(buf, ":%d ", gcf->id);
                if (ret == 0)
                    ret = printAddr(buf, gcf->src);
            }
        }
    }
    return ret;
}

static __inline int printEvnt(GCFString *buf, GCFStruct *gcf)
{
    int ret = 1;

    if (buf != NULL && gcf != NULL) {
        ret = GCFString_Appendf(buf, "EVNT ");
        if (ret == 0) {
            ret = printAddr(buf, gcf->src);
            if (ret == 0)
                ret = GCFString_Appendf(buf, " NAME=%s", gcf->name);
        }
    }
    return ret;
}

static __inline int printCtrl(GCFString *buf, GCFStruct *gcf)
{
    int ret = 1;
    const char *name = NULL;

    if (buf != NULL && gcf != NULL) {
        ret = GCFString_Appendf(buf, "CTRL");
        switch (gcf->ctrl) {
        case 1:
            name = "REGS";
            break;
        case 2:
            name = "URGS";
            break;
        case 3:
            name = "REGC";
            break;
        case 4:
            name = "URGC";
            break;
        case 5:
            name = "REGA";
            break;
        case 6:
            name = "URGA";
            break;
        case 7:
            name = "REGF";
            break;
        case 8:
            name = "CNFG";
            break;
        case 9:
            name = "SAVE";
            break;
        case 10:
            name = "SHUT";
            break;
        case 11:
            name = "STRT";
            break;
        case 12:
            name = "RSET";
            break;
        case 13:
            name = "RACK";
            break;
        case 14:
            name = "SETC";
            break;
        case 15:
            name = "ERRO";
            break;
        case 16:
            name = "INFO";
            break;
        }
        if (name != NULL) {
            ret = GCFString_Appendf(buf, " %s", name);
            if (ret == 0)
                ret = GCFString_Appendf(buf, " %s", gcf->name);
        }
    }
    return ret;
}

static __inline int printHeader(GCFString *buf, GCFStruct *gcf)
{
    int ret = 1;

    if (buf != NULL && gcf != NULL) {
        switch (gcf->type) {
        case 1:
            ret = printCall(buf, gcf);
            break;
        case 2:
            ret = printResp(buf, gcf);
            break;
        case 3:
            ret = printAbrt(buf, gcf);
            break;
        case 4:
            ret = printEvnt(buf, gcf);
            break;
        case 5:
            ret = printCtrl(buf, gcf);
            break;
        }
    }
    return ret;
}

int GCFCreator_Create(GCFStruct *gcf, char **result)
{
    int ret = 0;
    GCFString *buf = NULL;
    int err;

    if (gcf == NULL) {
        ret = 3;
    } else if (result == NULL) {
        ret = 2;
    } else {
        err = GCFString_Create(&buf);
        if (err == 0) {
            err = printHeader(buf, gcf);
            if (err == 0) {
                err = GCFString_Appendf(buf, " ");
                if (err == 0) {
                    if (gcf->params != NULL)
                        err = printFVList(buf, gcf->params, 0);
                    if (err == 0) {
                        err = GCFString_Appendf(buf, ";");
                        if (err == 0) {
                            *result = internStarRec_PAL_calloc(GCFString_Length(buf) + 1, 1);
                            if (*result == NULL)
                                ret = 1;
                            else
                                err = GCFString_Copy(buf, *result);
                        }
                    }
                }
            }
        }
        GCFString_Destroy(&buf);
        if (ret == 0) {
            if (err != 0)
                ret = err == 2 ? 1 : 2;
        }
    }
    return ret;
}

int GCFCreator_CreateFV(GCFFV *fv, char **result)
{
    int ret = 0;
    GCFString *buf = NULL;
    int err;

    if (fv == NULL) {
        ret = 3;
    } else if (result == NULL) {
        ret = 2;
    } else {
        err = GCFString_Create(&buf);
        if (err == 0) {
            err = printFVList(buf, fv, 0);
            if (err == 0) {
                err = GCFString_Appendf(buf, ";");
                if (err == 0) {
                    *result = internStarRec_PAL_calloc(GCFString_Length(buf) + 1, 1);
                    if (*result == NULL)
                        ret = 1;
                    else
                        err = GCFString_Copy(buf, *result);
                }
            }
        }
        GCFString_Destroy(&buf);
        if (ret == 0) {
            if (err != 0)
                ret = err == 2 ? 1 : 2;
        }
    }
    return ret;
}

int GCFCreator_FreeGCFMsg(char *msg)
{
    if (msg != NULL)
        internStarRec_PAL_free(msg);
    return 0;
}
