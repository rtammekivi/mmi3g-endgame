/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrEvent {
    unsigned short type;
    unsigned short count;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
};

struct DsrListInfo {
    int index;
    char skipped;
    char shortened;
};

struct DsrLists {
    int count;
    int max;
    int f8;
    int f12;
    int *lengths;
    int **words;
    int **ids;
    int **names;
    int **begins;
    int **ends;
    int **scores;
    int *values;
    short *weights;
    short **labels;
    short *phones;
    int f60;
    int f64;
    int f68;
    struct DsrListInfo *infos;
};

struct DsrNode {
    int f0[4];
};

struct SrecAlternatives {
    int count;
    int *lengths;
    int f8;
    int **words;
    int **ids;
    int **names;
    int **begins;
    int **ends;
    int **scores;
    int *costs;
    int *values;
    int labels[200];
    int phones[100];
    struct DsrNode nodes[200];
    int **links;
};

struct SrecResult {
    int state;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    struct SrecAlternatives *alternatives;
};

struct SrecData {
    int f0[1142];
    int allWords;
    int f4572[3];
    int maxResults;
};

struct SrecInput {
    int f0[62];
    struct SrecData *data;
    int f252[78];
    int stage;
};

struct DsrConfig {
    int f0[266];
    int vad;
    int f1068[207];
    int loopLimit;
    unsigned int loopSpeed;
};

struct DsrState {
    int state;
    char message[516];
    int f520;
    struct DsrConfig *config;
    struct SrecInput *srec;
    int f532[100];
    struct DsrEvent event;
    struct DsrLists *lists;
    int f964[15];
    int f1024;
    int f1028;
    int (*bestCall)(int a, int b, void *nodes, int count, int kind);
    int f1036;
    int f1040;
    int (*nextCall)(int a, int b, void *nodes, int count, int kind);
    int f1048;
    int f1052;
    int (*emptyCall)(int a, int b, void *nodes, int count, int kind);
};

extern struct DsrState *DSR_states[] __asm__("d_081806c8");
extern char s_08160118[], s_08160144[], s_08160178[], s_0816019c[];

void *StarRec_PAL_memset(void *p, int c, int size);
struct SrecResult *Srec_GetResult(struct SrecInput *srec) __asm__("FUN_080beca8");
unsigned int Srec_GetFrameStep(struct SrecInput *srec) __asm__("FUN_080c0f16");
int Srec_IsGarbage(struct SrecInput *srec, int word) __asm__("FUN_080bffd8");
int Srec_GetWordType(struct SrecInput *srec, int word) __asm__("FUN_080c0034");
int DsrLists_Free(struct DsrState *dsr, int all) __asm__("FUN_080abb38");
int DsrLists_Create(struct DsrState *dsr, int count, int max, int all) __asm__("FUN_080abcd4");
int IdNames_Get(struct DsrLists *lists, int id, int *name) __asm__("FUN_080ada44");
int DsrF_GetEvent(int handle, struct DsrEvent **event) __asm__("FUN_080adb3c");

static inline int DsrLists_Resize(struct DsrState *dsr, int count)
{
    struct DsrLists *lists;
    int ret = 5;

    if (dsr != 0 && (lists = dsr->lists) != 0) {
        ret = DsrLists_Free(dsr, 0);
        if (ret == 0)
            ret = DsrLists_Create(dsr, count, lists->max, 0);
        if (ret != 0)
            DsrLists_Free(dsr, 1);
    }
    return ret;
}

static inline void DsrLists_Reset(struct DsrState *dsr)
{
    struct DsrLists *lists = dsr->lists;
    int count = lists->count;
    int i;

    for (i = 0; i < count; i++)
        lists->lengths[i] = 0;
}

static inline int Srec_GetIdleState(struct SrecInput *srec)
{
    if (srec->stage == 0)
        return 14;
    if (srec->stage == 1)
        return 11;
    return 13;
}

int DsrF_GetEvent(int handle, struct DsrEvent **event)
{
    int nodes[100];
    struct SrecResult *result;
    struct DsrEvent *ev;
    struct DsrLists *lists;
    int allWords;
    int i;
    int n;
    int count;
    int pos;
    unsigned int step;
    int loopLimit;
    int last;
    int prev;
    int max;
    int j;
    unsigned int m;
    int ret;

    if ((unsigned int)handle > 63 || DSR_states[handle] == 0) {
        if (event != 0)
            *event = 0;
        return 1;
    }
    if (event == 0) {
        StarRec_PAL_strcpy(DSR_states[handle]->message, s_08160118);
        return 21;
    }
    *event = 0;
    if (DSR_states[handle]->state == 1 || DSR_states[handle]->state == 2 || DSR_states[handle]->state == 3) {
        DsrF_ReportState(handle);
        return 2;
    }
    if (DSR_states[handle]->config->loopLimit >= 0 && DSR_states[handle]->config->loopSpeed > 12285) {
        StarRec_PAL_strcpy(DSR_states[handle]->message, s_08160144);
        return 21;
    }
    result = Srec_GetResult(DSR_states[handle]->srec);
    ev = &DSR_states[handle]->event;
    lists = DSR_states[handle]->lists;
    switch (result->state) {
    case 3:
        ev->type = 8;
        if (DSR_states[handle]->state == 5) {
            DSR_states[handle]->state = 4;
        } else {
            DSR_states[handle]->state = Srec_GetIdleState(DSR_states[handle]->srec);
        }
        break;
    case 0:
        ev->type = 0;
        break;
    case 5:
        if (DSR_states[handle]->config->vad != 0) {
            ev->type = 11;
            break;
        }
    case 1:
        ev->type = 1;
        break;
    case 2:
    case 4:
        StarRec_PAL_memset(ev, 0, sizeof(*ev));
        max = DSR_states[handle]->srec->data->maxResults;
        if (max == 0 || lists->count == max) {
            if (max == 0 && lists->count < result->alternatives->count)
                max = result->alternatives->count;
            else
                max = 0;
        }
        if (max != 0) {
            ret = DsrLists_Resize(DSR_states[handle], max);
            if (ret != 0) {
                StarRec_PAL_strcpy(DSR_states[handle]->message, s_08160178);
                return ret;
            }
        }
        max = lists->count;
        DsrLists_Reset(DSR_states[handle]);
        for (i = 0; i < max; i++) {
            lists->weights[i] = -1;
            lists->values[i] = 0xffff;
            for (m = 0; m < 100; m++)
                lists->labels[i][m] = -1;
        }
        for (m = 0; m < 100; m++)
            lists->phones[m] = -1;
        count = 0;
        allWords = DSR_states[handle]->srec->data->allWords;
        step = Srec_GetFrameStep(DSR_states[handle]->srec);
        loopLimit = DSR_states[handle]->config->loopLimit;
        prev = 0;
        last = 0;
        for (i = 0; i < result->alternatives->count; i++) {
            if (result->alternatives->costs[i] <= 28293)
                lists->weights[count] = 900 - result->alternatives->costs[i] * 31809 / 1000000;
            else
                lists->weights[count] = -1;
            lists->values[count] = result->alternatives->values[i];
            pos = result->alternatives->lengths[i] - 1;
            n = 0;
            lists->infos[count].index = i;
            lists->infos[count].skipped = 0;
            lists->infos[count].shortened = 0;
            for (j = 0; j < result->alternatives->lengths[i]; j++, pos--) {
                int word;
                int name;
                int id;
                int link;
                int err;

                word = result->alternatives->words[i][pos];
                name = result->alternatives->names[i][pos];
                id = result->alternatives->ids[i][pos];
                link = result->alternatives->links[i][pos];
                if (link > last)
                    last = link;
                if (!Srec_IsGarbage(DSR_states[handle]->srec, word) || !allWords) {
                    lists->words[count][n] = id;
                    lists->ids[count][n] = word;
                    err = IdNames_Get(lists, name, &lists->names[count][n]);
                    if (err != 0)
                        return err;
                    lists->begins[count][n] = result->alternatives->begins[i][pos] * step;
                    lists->ends[count][n] = result->alternatives->ends[i][pos] * step;
                    lists->scores[count][n] = result->alternatives->scores[i][pos];
                    if (i == 0) {
                        lists->labels[count][n] = result->alternatives->labels[pos];
                        lists->phones[n] = result->alternatives->phones[pos];
                        nodes[n] = pos;
                    } else {
                        if (link > prev)
                            nodes[n] = link;
                        else
                            nodes[n] = -1;
                        lists->labels[count][n] = result->alternatives->labels[link];
                    }
                    n++;
                    if (n >= 100)
                        break;
                } else if (Srec_GetWordType(DSR_states[handle]->srec, word) == 2) {
                    lists->infos[count].skipped = 1;
                }
            }
            if (loopLimit >= 0) {
                struct SrecInput *srec = DSR_states[handle]->srec;
                int speed = DSR_states[handle]->config->loopSpeed;
                int k;
                int p;
                int loops;
                int type;
                int start;

                for (k = n - 1; k >= 0; k--) {
                    if (Srec_GetWordType(srec, lists->words[count][k]) == 3)
                        break;
                }
                loops = 0;
                for (; k >= 0; k--) {
                    type = Srec_GetWordType(srec, lists->words[count][k]);
                    if (type == 1)
                        continue;
                    if (type != 3)
                        break;
                    loops++;
                    if (loops > loopLimit) {
                        if ((lists->scores[count][k] << 12)
                                / (int)((lists->ends[count][k] - lists->begins[count][k]) * 30 / step) > speed)
                            break;
                    }
                }
                if (loops >= loopLimit) {
                    p = k;
                    k++;
                    start = k;
                    for (; p >= 0; p--) {
                        type = Srec_GetWordType(srec, lists->words[count][p]);
                        if (type == 3)
                            start = p;
                        else if (type != 1)
                            break;
                    }
                    if (start < k) {
                        lists->infos[count].shortened = 1;
                        for (; k < n; k++, start++) {
                            lists->words[count][start] = lists->words[count][k];
                            lists->begins[count][start] = lists->begins[count][k];
                            lists->ends[count][start] = lists->ends[count][k];
                            lists->scores[count][start] = lists->scores[count][k];
                            nodes[start] = nodes[k];
                            lists->labels[count][start] = lists->labels[count][k];
                            if (count == 0)
                                lists->phones[start] = lists->phones[k];
                        }
                        n = start;
                    }
                }
            }
            lists->lengths[count] = n;
            if (i == 0 && DSR_states[handle]->bestCall != 0) {
                for (j = 0; j < n; j++)
                    DSR_states[handle]->bestCall(DSR_states[handle]->f1024, DSR_states[handle]->f1028,
                        &result->alternatives->nodes[nodes[j]], 1, 11);
            }
            if (count == 0 || n > 0) {
                int same;
                int k;
                int differ;

                count++;
                same = 0;
                for (j = 0; j < count - 1; j++) {
                    if (lists->lengths[j] == lists->lengths[count - 1]) {
                        differ = 0;
                        for (k = 0; k < n; k++) {
                            if (lists->words[j][k] != lists->words[count - 1][k]) {
                                differ = 1;
                                break;
                            }
                        }
                        if (!differ) {
                            same = 1;
                            count--;
                            break;
                        }
                    }
                }
                if (count > 1 && !same) {
                    for (j = 0; j < n; j++) {
                        if (nodes[j] == -1) {
                            if (DSR_states[handle]->emptyCall != 0)
                                DSR_states[handle]->emptyCall(DSR_states[handle]->f1048, count - 2, nodes, 1, 11);
                        } else {
                            if (DSR_states[handle]->nextCall != 0)
                                DSR_states[handle]->nextCall(DSR_states[handle]->f1036, count - 2,
                                    &result->alternatives->nodes[nodes[j]], 1, 11);
                        }
                    }
                }
            }
            prev = last;
            if (count >= max)
                break;
        }
        if (count == 1 && lists->lengths[0] == 0)
            count = 0;
        ev->count = count;
        ev->f4 = result->f4;
        ev->f8 = result->f8;
        ev->f12 = result->f16;
        ev->f16 = result->f20;
        ev->f20 = result->f12;
        ev->f24 = 174;
        if (DSR_states[handle]->state == 5) {
            ev->type = 2;
            DSR_states[handle]->state = 4;
        } else if (DSR_states[handle]->state == 10 || DSR_states[handle]->state == 12) {
            ev->type = 7;
            DSR_states[handle]->state = DSR_states[handle]->srec->stage == 1 ? 11 : 13;
        }
        if (result->state == 4)
            ev->type = 9;
        break;
    default:
        StarRec_PAL_strcpy(DSR_states[handle]->message, s_0816019c);
        return 21;
    }
    *event = &DSR_states[handle]->event;
    return 0;
}
