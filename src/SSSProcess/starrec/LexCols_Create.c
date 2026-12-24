/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

struct LexColsInfo {
    int nrules;
    struct PhoneRule *rules;
    int f8;
    short *codes;
    short *models;
    int f20;
    struct PhoneGroup *groups;
    short boundary;
    int nlanguages;
};

void *internStarRec_PAL_calloc(int count, int size);
struct LexCols *LexCols_Create(struct LexColsInfo *info) __asm__("FUN_08105564");

struct LexCols *LexCols_Create(struct LexColsInfo *info)
{
    struct LexCols *cols = internStarRec_PAL_calloc(1, sizeof(struct LexCols));
    struct PhoneGroup *group;
    struct PhoneRule *rule;
    const short *codes;
    int k;
    int ncode;
    int total;
    int len;
    int npre;
    int npost;
    int nmid;

    if (cols == 0)
        return 0;
    cols->marks = internStarRec_PAL_calloc(256, 1);
    if (cols->marks == 0 || (cols->size = 0, LexCols_Grow(cols, 512) != 18822)) {
        LexCols_Free(&cols);
        return 0;
    }
    cols->nrules = info->nrules;
    cols->rules = info->rules;
    cols->f20 = info->f8;
    cols->groups = info->groups;
    cols->codes = info->codes;
    cols->models = info->models;
    cols->f32 = info->f20;
    cols->boundary = info->boundary;
    cols->nlanguages = info->nlanguages;
    cols->firstRule = -1;
    ncode = 0;
    group = cols->groups;
    total = cols->nrules;
    k = 0;
    while (k < total) {
        if (group->code == 0) {
            if (group->nrules == 1) {
                ncode += group->ncodes;
                k++;
                group++;
                codes = cols->codes + ncode;
                rule = cols->rules + k;
                len = rule->len;
                npre = rule->context;
                npost = npre / 16;
                npre &= 15;
                nmid = len - (npre + npost) - 3;
                codes += nmid + 2;
                codes += npre;
                if (codes[npost] <= 255)
                    return cols;
                cols->firstRule = k;
                cols->firstCode = ncode;
                cols->altGroups = group;
            }
            return cols;
        }
        ncode += group->ncodes;
        k += group->nrules;
        group++;
    }
    return cols;
}
