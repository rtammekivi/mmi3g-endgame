/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GcfStruct {
    int type;
    int f4;
    int id;
    void *from;
    void *to;
};

struct GdmParam {
    void *value;
    int count;
    int type;
};

struct GdmPromptArgs {
    int concept;
    int nparams;
    int outputtype;
    struct GdmParam **params;
};

struct GdmRecogArgs {
    int from;
    int to;
    int init_timeout;
    int fin_timeout;
    int max_timeout;
    int f20;
    int max_results;
    int grammar;
    int nrules;
    int *rules;
};

struct GdmRecogExArgs {
    void **from;
    void **to;
    int init_timeout;
    int fin_timeout;
    int max_timeout;
    int max_results;
    void **grammar;
    void **rules;
};

int GCFStruct_Init(struct GcfStruct **gs);
int GCFStruct_FreeGCFStruct(struct GcfStruct *gs);
int GCFStruct_AddGCFAddr(void **addr, const char *name);
int GCFStruct_AppendStringFV(void *gs, const char *name, const char *value);
int GCFStruct_AppendIntFV(void *gs, const char *name, int value);
int GCFStruct_AppendIdentFV(void *gs, const char *name, const char *value);
int GCFStruct_AppendFV(void *gs, void *fv);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_AppendIntListFV(void *fv, int value);
int GCFStruct_AppendStringListFV(void *fv, const char *value);
int GCFStruct_setFVValueIdentifier(void *fv, const char *value);
int GCFStruct_setFVValueInteger(void *fv, int value);
int GCFStruct_setFVValueString(void *fv, const char *value);
int GCFCreator_Create(struct GcfStruct *gs, char **msg);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
void internStarRec_PAL_free(void *p);
int dynstring_init(dynstring_t **ds);
int dynstring_deInit(dynstring_t **ds);
const char *GdmDb_GetCommandName(void *db, int id) __asm__("FUN_080535d0");
int GdmDb_GetFieldCount(void *db, int id) __asm__("FUN_08053694");
int GdmDb_GetFieldEntry(void *db, int id, int i) __asm__("FUN_08053700");
const char *GdmDb_GetFieldName(void *db, int id, int i) __asm__("FUN_0805375a");
const char *GdmDb_GetGrammarName(void *db, int grammar) __asm__("FUN_08053b46");
const char *GdmDb_GetRuleName(void *db, int grammar, int rule) __asm__("FUN_08053b7e");
int GdmDict_Find(void *db, const char *name) __asm__("FUN_08053aa4");
const char *GdmDict_GetEnumName(void *dict, int entry, int value) __asm__("FUN_080538f4");
const char *GdmDb_GetSpeechConcept(void *db, int concept) __asm__("FUN_08053a0e");
const char *GdmDb_GetTextConcept(void *db, int concept) __asm__("FUN_0805397a");
const char *GdmDb_GetSpeechParam(void *db, int concept, int i) __asm__("FUN_08053a46");
const char *GdmDb_GetTextParam(void *db, int concept, int i) __asm__("FUN_080539b2");
int GDM_ToUtf8(char **out, const void *in) __asm__("FUN_08051464");
int GDM_AppendField(void *resp, void *dict, int entry, int *val, const char *name) __asm__("FUN_08051d98");

extern const char str_prompt[] __asm__("s_0811c2fc");
extern const char str_outputtype[] __asm__("s_0811c304");
extern const char str_OUT_SPEECH[] __asm__("s_0811c310");
extern const char str_OUT_TEXT[] __asm__("s_0811c31c");
extern const char str_concept[] __asm__("s_0811c328");
extern const char str_params[] __asm__("s_0811c330");
extern const char str_EMPTY[] __asm__("s_0811c338");
extern const char str_recog[] __asm__("s_0811c340");
extern const char str_grammar[] __asm__("s_0811c348");
extern const char str_bar[] __asm__("s_0811c350");
extern const char str_rules[] __asm__("s_0811c354");
extern const char str_init_timeout[] __asm__("s_0811c35c");
extern const char str_fin_timeout[] __asm__("s_0811c36c");
extern const char str_max_timeout[] __asm__("s_0811c378");
extern const char str_from_file_id[] __asm__("s_0811c384");
extern const char str_to_file_id[] __asm__("s_0811c394");
extern const char str_max_results[] __asm__("s_0811c3a0");
extern const char str_words[] __asm__("s_0811c3ac");
extern const char str_recog_ex[] __asm__("s_0811c3b4");

static int GDM_SetHeader(struct GcfStruct *gs, const char *to, void *from, int id)
{
    int ret = 0;

    if (gs == 0 || id < 1 || to == 0 || from == 0)
        ret = 2;
    else if (GCFStruct_AddGCFAddr(&gs->to, to) != 0 || GCFStruct_AddGCFAddr(&gs->from, from) != 0)
        ret = 4;
    else {
        gs->type = 1;
        gs->id = id;
    }
    return ret;
}

static int GDM_AppendPromptParams(void *list, void *db, struct GdmPromptArgs *a, int text)
{
    int ret = 0;
    char *str = 0;
    void *fv = 0;
    int i, j;
    const char *name;
    int ok;

    if (list == 0 || db == 0 || a == 0) {
        ret = 2;
    } else {
        for (i = 0; i < a->nparams && ret == 0;) {
            if (text == 0)
                name = GdmDb_GetSpeechParam(db, a->concept, i);
            else
                name = GdmDb_GetTextParam(db, a->concept, i);
            if (name == 0) {
                ret = 5;
            } else {
                if (a->params[i] == 0) {
                    if (GCFStruct_InitFV(&fv, name) != 0 || GCFStruct_setFVValueIdentifier(fv, str_EMPTY) != 0)
                        ret = 4;
                } else {
                    switch (a->params[i]->type) {
                    case 0:
                        if (GCFStruct_InitFV(&fv, name) != 0 || GCFStruct_setFVValueIdentifier(fv, str_EMPTY) != 0)
                            ret = 4;
                        break;
                    case 1:
                        if (GCFStruct_InitFV(&fv, name) != 0
                            || GCFStruct_setFVValueInteger(fv, (int)a->params[i]->value) != 0)
                            ret = 4;
                        break;
                    case 2:
                        if (GDM_ToUtf8(&str, a->params[i]->value) != 0) {
                            ret = 3;
                        } else if (GCFStruct_InitFV(&fv, name) != 0 || GCFStruct_setFVValueString(fv, str) != 0) {
                            ret = 4;
                        }
                        if (str != 0) {
                            internStarRec_PAL_free(str);
                            str = 0;
                        }
                        break;
                    case 3:
                        if (GCFStruct_InitListFV(&fv, name) != 0) {
                            ret = 4;
                        } else {
                            for (j = 0; j < a->params[i]->count && ret == 0; j++)
                                if (GCFStruct_AppendIntListFV(fv, ((int *)a->params[i]->value)[j]) != 0)
                                    ret = 4;
                        }
                        break;
                    case 4:
                        if (GCFStruct_InitListFV(&fv, name) != 0) {
                            ret = 4;
                        } else {
                            for (j = 0; j < a->params[i]->count && ret == 0; j++) {
                                if (GDM_ToUtf8(&str, *((void ***)a->params[i]->value)[j]) != 0)
                                    ret = 3;
                                else if (GCFStruct_AppendStringListFV(fv, str) != 0)
                                    ret = 4;
                                if (str != 0) {
                                    internStarRec_PAL_free(str);
                                    str = 0;
                                }
                            }
                        }
                        break;
                    default:
                        ret = 6;
                        break;
                    }
                }
                if (ret == 0) {
                    if (GCFStruct_AppendListFV(list, fv) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 4;
                    }
                } else if (fv != 0) {
                    GCFStruct_FreeFV(fv);
                }
                i++;
                fv = 0;
            }
        }
    }
    return ret;
}

static int GDM_BuildPrompt(void *gs, void *db, struct GdmPromptArgs *a)
{
    int ret = 0;
    void *list = 0;
    int text = 1;
    int idx;
    const char *type;
    const char *concept;

    if (gs == 0 || db == 0 || a == 0) {
        ret = 2;
    } else if ((idx = GdmDict_Find(db, str_outputtype)) < 0) {
        ret = 5;
    } else if ((type = GdmDict_GetEnumName(db, idx, a->outputtype)) == 0) {
        ret = 5;
    } else {
        if (StarRec_PAL_strncmp(str_OUT_SPEECH, type, 10) == 0) {
            text = 0;
            concept = GdmDb_GetSpeechConcept(db, a->concept);
        } else if (StarRec_PAL_strncmp(str_OUT_TEXT, type, 8) == 0) {
            concept = GdmDb_GetTextConcept(db, a->concept);
        } else {
            concept = 0;
        }
        if (concept == 0) {
            ret = 5;
        } else {
            if (GCFStruct_AppendIdentFV(gs, str_concept, concept) != 0)
                ret = 4;
            if (GCFStruct_AppendIdentFV(gs, str_outputtype, type) != 0)
                ret = 4;
            if (GCFStruct_InitListFV(&list, str_params) != 0) {
                ret = 4;
            } else {
                if (GDM_AppendPromptParams(list, db, a, text) != 0)
                    ret = 4;
                if (GCFStruct_AppendFV(gs, list) != 0) {
                    GCFStruct_FreeFV(list);
                    ret = 4;
                }
            }
        }
    }
    return ret;
}

static int GDM_BuildRecog(void *gs, void *db, struct GdmRecogArgs *a)
{
    int ret = 0;
    void *words = 0;
    dynstring_t *ds = 0;
    int i = 0;
    const char *s;

    if (gs == 0 || db == 0 || a == 0) {
        ret = 2;
    } else if ((s = GdmDb_GetGrammarName(db, a->grammar)) == 0) {
        ret = 5;
    } else {
        if (GCFStruct_AppendStringFV(gs, str_grammar, s) != 0)
            ret = 4;
        if (a->rules == 0 || a->nrules < 1) {
            ret = 5;
        } else if (dynstring_init(&ds) != 0) {
            ret = 4;
        } else {
            while (i < a->nrules && ret == 0) {
                if (i > 0 && dynstring_append(ds, str_bar) != 0)
                    ret = 1;
                if (ret == 0) {
                    s = GdmDb_GetRuleName(db, a->grammar, a->rules[i]);
                    if (s == 0)
                        ret = 5;
                    else if (dynstring_append(ds, s) != 0)
                        ret = 1;
                    i++;
                }
            }
            if (ret == 0 && GCFStruct_AppendStringFV(gs, str_rules, ds->str) != 0)
                ret = 4;
            if (dynstring_deInit(&ds) != 0)
                ret = 4;
        }
        if (GCFStruct_AppendIntFV(gs, str_init_timeout, a->init_timeout) != 0)
            ret = 4;
        if (GCFStruct_AppendIntFV(gs, str_fin_timeout, a->fin_timeout) != 0)
            ret = 4;
        if (GCFStruct_AppendIntFV(gs, str_max_timeout, a->max_timeout) != 0)
            ret = 4;
        if (GCFStruct_AppendIntFV(gs, str_from_file_id, a->from) != 0)
            ret = 4;
        if (GCFStruct_AppendIntFV(gs, str_to_file_id, a->to) != 0)
            ret = 4;
        if (GCFStruct_AppendIntFV(gs, str_max_results, a->max_results) != 0)
            ret = 4;
        if (GCFStruct_InitListFV(&words, str_words) != 0) {
            ret = 4;
        } else {
            if (GCFStruct_AppendFV(gs, words) != 0) {
                ret = 4;
                GCFStruct_FreeFV(words);
            }
            words = 0;
        }
    }
    return ret;
}

static int GDM_BuildFields(void *gs, void *db, const int id, int *vals)
{
    int ret = 0;
    int n, i, e;
    const char *name;

    if (gs == 0 || db == 0 || vals == 0) {
        ret = 2;
    } else if ((n = GdmDb_GetFieldCount(db, id)) < 0) {
        ret = 5;
    } else {
        for (i = 0; i < n && ret == 0; i++) {
            e = GdmDb_GetFieldEntry(db, id, i);
            if (e < 0)
                ret = 5;
            else if ((name = GdmDb_GetFieldName(db, id, i)) == 0)
                ret = 5;
            else if (GDM_AppendField(gs, db, e, vals, name) != 0)
                ret = 4;
            else
                vals++;
        }
    }
    return ret;
}

static int GDM_BuildRecogEx(void *gs, struct GdmRecogExArgs *a)
{
    int ret = 0;
    char *str = 0;
    void *words = 0;

    if (gs == 0 || a == 0) {
        ret = 2;
    } else if (*a->grammar == 0) {
        ret = 5;
    } else {
        if (GDM_ToUtf8(&str, *a->grammar) != 0)
            ret = 3;
        else if (GCFStruct_AppendStringFV(gs, str_grammar, str) != 0)
            ret = 4;
        if (str != 0) {
            internStarRec_PAL_free(str);
            str = 0;
        }
        if (GDM_ToUtf8(&str, *a->rules) != 0)
            ret = 3;
        else if (GCFStruct_AppendStringFV(gs, str_rules, str) != 0)
            ret = 4;
        if (str != 0) {
            internStarRec_PAL_free(str);
            str = 0;
        }
        if (GCFStruct_AppendIntFV(gs, str_init_timeout, a->init_timeout) != 0)
            ret = 4;
        if (GCFStruct_AppendIntFV(gs, str_fin_timeout, a->fin_timeout) != 0)
            ret = 4;
        if (GCFStruct_AppendIntFV(gs, str_max_timeout, a->max_timeout) != 0)
            ret = 4;
        if (GDM_ToUtf8(&str, *a->from) != 0)
            ret = 3;
        else if (GCFStruct_AppendStringFV(gs, str_from_file_id, str) != 0)
            ret = 4;
        if (str != 0) {
            internStarRec_PAL_free(str);
            str = 0;
        }
        if (GDM_ToUtf8(&str, *a->to) != 0)
            ret = 3;
        else if (GCFStruct_AppendStringFV(gs, str_to_file_id, str) != 0)
            ret = 4;
        if (str != 0) {
            internStarRec_PAL_free(str);
            str = 0;
        }
        if (GCFStruct_AppendIntFV(gs, str_max_results, a->max_results) != 0)
            ret = 4;
        if (GCFStruct_InitListFV(&words, str_words) != 0) {
            ret = 4;
        } else {
            if (GCFStruct_AppendFV(gs, words) != 0) {
                ret = 4;
                GCFStruct_FreeFV(words);
            }
            words = 0;
        }
    }
    return ret;
}

int GDM_BuildEvent(char **out, void *db, int id, int slot, void *from, void *target) __asm__("FUN_08052048");

int GDM_BuildEvent(char **out, void *db, const int id, int slot, void *from, void *target)
{
    int ret = 0;
    struct GcfStruct *gs = 0;
    char *msg = 0;
    const char *name;
    int r;

    if (out == 0 || *out != 0 || db == 0 || from == 0 || target == 0) {
        ret = 2;
    } else if (GCFStruct_Init(&gs) != 0) {
        ret = 4;
    } else if ((name = GdmDb_GetCommandName(db, id)) == 0) {
        ret = 5;
    } else {
        r = GDM_SetHeader(gs, name, from, slot);
        if (r != 0)
            ret = r;
        else if (StarRec_PAL_strcmp(str_prompt, name) == 0)
            ret = GDM_BuildPrompt(gs, db, target);
        else if (StarRec_PAL_strcmp(str_recog, name) == 0)
            ret = GDM_BuildRecog(gs, db, target);
        else if (StarRec_PAL_strcmp(str_recog_ex, name) == 0)
            ret = GDM_BuildRecogEx(gs, target);
        else
            ret = GDM_BuildFields(gs, db, id, target);
        if (ret == 0) {
            if (GCFCreator_Create(gs, &msg) != 0)
                ret = 4;
            else
                *out = msg;
        }
        if (GCFStruct_FreeGCFStruct(gs) != 0)
            ret = 4;
    }
    return ret;
}
