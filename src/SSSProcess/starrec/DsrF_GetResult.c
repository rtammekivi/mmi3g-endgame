/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[481];
    char parserTest[260];
    int parserMode;
    int f2188;
};

struct DsrRules {
    int f0[6];
    int count;
    int f28;
    char *text;
    int *offsets;
};

struct DsrLexicon {
    int f0[10];
    struct DsrRules *rules;
};

struct DsrNames {
    int f0[10];
    int *offsets;
    int *names;
    int count;
};

struct DsrLattice {
    int f0;
    int *lengths;
    int f8;
    int **words;
    int **offsets;
    int **spans;
    int f24[5];
    int confidences[200];
    int scores[900];
    int **positions;
};

struct DsrSrec {
    int f0;
    struct DsrNames *names;
    int f8[60];
    struct DsrLexicon *lexicon;
    int f252[113];
    struct DsrLattice *lattice;
};

struct DsrHyp {
    int path;
    unsigned char valid;
    unsigned char confirmed;
};

struct DsrTiming {
    int nresults;
    int f4[3];
    int *lengths;
    int **words;
    int **names;
    int **spans;
    int f32[3];
    int *scores;
    int f48;
    unsigned short **confidences;
    unsigned short *wordScores;
    unsigned short step;
    int last;
    char *text;
    struct DsrHyp *hyps;
};

struct DsrNet {
    int f0[6];
    int count;
};

struct DsrInfo {
    int f0[23];
    int invoked;
    int f96[4];
    int mode;
};

struct DsrSearch {
    int f0[2];
    struct DsrInfo *info;
    struct DsrNet *net;
};

struct DsrTestWord {
    int word;
    int span;
    int name;
    int confidence;
};

struct DsrState {
    int f0[233];
    unsigned short f932;
    unsigned short nhyps;
    int f936[6];
    struct DsrTiming *timing;
    int f964[91];
    int testMode;
    int ntestWords;
    struct DsrTestWord *testWords;
};

struct ResultNode {
    struct ResultNode *next;
    struct ResultNode *child;
    const char *text;
    struct ResultNode *values;
};

#define STATE(handle) ((struct DsrState *)DSR_handles[handle])

extern char s_08160af8[], s_08160b30[], s_08160178[], s_081604c0[], s_08160b68[], s_08160b80[], s_08160b5c[], s_08160b64[];

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
int StarRec_PAL_sprintf(char *dest, const char *format, ...);
int atoi(const char *s);
int Srec_GetWordKind(void *srec, int word) __asm__("FUN_080c0034");
int Srec_GetWordCount(void *srec) __asm__("FUN_080bf4e0");
int Srec_FindWord(void *srec, const char *text) __asm__("FUN_080bf4ac");
int DsrTiming_ResolveSpan(struct DsrTiming *timing, int span, int *value) __asm__("FUN_080ada44");
int DsrResult_Build(void *search, unsigned int count, int *names, int *words, int *spans, int *confidences,
                    struct ResultNode **nodes, unsigned int index) __asm__("FUN_080b239c");
int DsrF_ResolveResult(int handle, struct ResultNode *node, unsigned short last) __asm__("FUN_080b0728");
int DsrF_GetResult(unsigned int handle, unsigned short index, struct ResultNode **result) __asm__("FUN_080b09b4");

static inline int DsrF_ResolveResults(int handle, struct ResultNode *node, unsigned short index)
{
    int ret;

    while (node != 0) {
        ret = DsrF_ResolveResult(handle, node->values, index);
        if (ret != 0)
            return ret;
        node = node->next;
    }
    return 0;
}

int DsrF_GetResult(unsigned int handle, unsigned short index, struct ResultNode **result)
{
    struct DsrTiming *timing;
    unsigned int count = 0;
    struct ResultNode *nodes = 0;
    unsigned int n;
    int *words;
    int *names;
    int *spans;
    int *wordConfidences;
    int *wordScores;
    int *wordNames;
    int *wordIds;
    int *wordSpans;
    struct DsrSrec *srec;
    struct DsrHyp *hyp = 0;
    struct DsrLattice *lattice = 0;
    int useLattice = 0;
    int recognized;
    int ret;
    unsigned int i;
    char *p;
    char *q;

    if (handle > 63 || DSR_handles[handle] == 0)
        return 1;
    DsrParam_MutexWait(DSR_handles[handle]->mutex);
    timing = STATE(handle)->timing;
    srec = DSR_handles[handle]->srec;
    if (result == 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160af8);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 21;
    }
    *result = 0;
    if (DSR_handles[handle]->state != 4 && DSR_handles[handle]->state != 11 && DSR_handles[handle]->state != 14 &&
        DSR_handles[handle]->state != 13) {
        DsrF_ReportState(handle);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 2;
    }
    if (index >= (unsigned short)STATE(handle)->timing->nresults || (index != 0 && STATE(handle)->testMode != 0)) {
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 0;
    }
    recognized = 0;
    if (DSR_handles[handle]->config->parserMode == 0 && STATE(handle)->testMode == 0)
        recognized = 1;
    if (recognized) {
        if (index < STATE(handle)->nhyps) {
            if (STATE(handle)->timing->hyps[index].valid) {
                hyp = &STATE(handle)->timing->hyps[index];
                lattice = srec->lattice;
                n = lattice->lengths[hyp->path];
                useLattice = 1;
            } else {
                n = timing->lengths[index];
            }
        } else {
            n = 0;
        }
    } else if (STATE(handle)->testMode != 0) {
        n = count = STATE(handle)->ntestWords;
        if (DSR_handles[handle]->config->parserMode != 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160b30);
            DsrParam_MutexSignal(DSR_handles[handle]->mutex);
            return 21;
        }
    } else {
        char text[260];

        p = StarRec_PAL_strcpy(text, DSR_handles[handle]->config->parserTest);
        n = 0;
        while (*p != 0) {
            while (*p == ' ')
                p++;
            q = p;
            while (*q != 0 && *q != ' ')
                q++;
            n++;
            p = q;
        }
        count = n;
    }
    if (srec->names->count == 0 || n == 0) {
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 0;
    }
    wordNames = internStarRec_PAL_calloc(n, 4);
    wordIds = internStarRec_PAL_calloc(n, 4);
    wordSpans = internStarRec_PAL_calloc(n, 4);
    wordConfidences = internStarRec_PAL_calloc(n, 4);
    wordScores = internStarRec_PAL_calloc(n, 4);
    if (wordNames == 0 || wordIds == 0 || wordSpans == 0 || wordConfidences == 0 || wordScores == 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160178);
        internStarRec_PAL_free(wordNames);
        internStarRec_PAL_free(wordIds);
        internStarRec_PAL_free(wordSpans);
        internStarRec_PAL_free(wordConfidences);
        internStarRec_PAL_free(wordScores);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 9;
    }
    if (recognized) {
        if (useLattice) {
            int *word;
            int *offset;
            int *span;
            int *confidences;
            int *scores;
            int path;
            int confirmed;
            int id;
            int start;
            int kind;
            int spanId;
            int pos;

            confirmed = hyp->confirmed;
            path = hyp->path;
            word = lattice->words[path] + n - 1;
            offset = lattice->offsets[path] + n - 1;
            span = lattice->spans[path] + n - 1;
            words = timing->words[index];
            confidences = lattice->confidences;
            scores = lattice->scores;
            count = 0;
            for (i = 0; i < n; i++) {
                pos = n - i - 1;
                id = *word--;
                start = *offset--;
                spanId = *span--;
                if (path > 0)
                    pos = lattice->positions[path][pos];
                if (confirmed) {
                    if (id != *words && Srec_GetWordKind(srec, id) == 3)
                        continue;
                    if (id == *words)
                        words++;
                }
                kind = Srec_GetWordKind(srec, id);
                if (kind != 1) {
                    int err;

                    wordNames[count] = srec->names->names[id];
                    wordIds[count] = srec->names->offsets[0] + start;
                    err = DsrTiming_ResolveSpan(timing, spanId, &wordSpans[count]);
                    if (err != 0)
                        return err;
                    if (kind == 2) {
                        wordConfidences[count] = 1000;
                        if (index == 0)
                            wordScores[count] = 1000;
                    } else {
                        wordConfidences[count] = confidences[pos];
                        if (index == 0)
                            wordScores[count] = scores[pos];
                        else
                            wordScores[count] = 9876;
                    }
                    count++;
                }
            }
        } else {
            unsigned short *confidences;
            unsigned short *scores;
            int kind;

            words = timing->words[index];
            names = timing->names[index];
            spans = timing->spans[index];
            confidences = timing->confidences[index];
            scores = timing->wordScores;
            count = 0;
            for (i = 0; i < n; i++) {
                kind = Srec_GetWordKind(srec, words[i]);
                if (kind != 1) {
                    wordNames[count] = srec->names->names[names[i]];
                    wordIds[count] = words[i] + srec->names->offsets[0];
                    wordSpans[count] = spans[i];
                    if (kind == 2) {
                        wordConfidences[count] = 1000;
                        if (index == 0)
                            wordScores[count] = 1000;
                    } else {
                        wordConfidences[count] = confidences[i];
                        if (index == 0)
                            wordScores[count] = scores[i];
                    }
                    count++;
                }
            }
        }
    } else if (STATE(handle)->testMode != 0) {
        unsigned int i;

        for (i = 0; i < count; i++) {
            struct DsrTestWord *test = &STATE(handle)->testWords[i];

            wordConfidences[i] = test->confidence;
            wordSpans[i] = test->span;
            if (test->span == -1) {
                wordNames[i] = srec->names->names[test->word];
                wordIds[i] = wordNames[i];
            } else {
                wordNames[i] = srec->names->names[test->name];
                wordIds[i] = test->word;
            }
        }
    } else {
        char text[260];
        int nwords;
        int word;
        int reserved;

        p = StarRec_PAL_strcpy(text, DSR_handles[handle]->config->parserTest);
        i = 0;
        while (*p != 0) {
            unsigned char c;

            nwords = Srec_GetWordCount(srec);
            while (*p == ' ')
                p++;
            q = p;
            while (*q != 0 && *q != ' ' && *q != '{')
                q++;
            c = *q;
            *q = 0;
            word = Srec_FindWord(srec, p);
            if (word == -1 || word >= nwords) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081604c0);
                StarRec_PAL_strcat(DSR_handles[handle]->message, p);
                StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160b68);
                internStarRec_PAL_free(wordNames);
                internStarRec_PAL_free(wordIds);
                internStarRec_PAL_free(wordSpans);
                internStarRec_PAL_free(wordConfidences);
                internStarRec_PAL_free(wordScores);
                DsrParam_MutexSignal(DSR_handles[handle]->mutex);
                return 21;
            }
            wordNames[i] = srec->names->names[word];
            reserved = *p == '%';
            wordConfidences[i] = 1000;
            *q = c;
            p = q;
            if (c == '{') {
                char end;

                p++;
                q = p;
                while (*p != 0 && *p != '}' && *p >= '0' && *p <= '9')
                    p++;
                end = *p;
                if (end != '}') {
                    StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081604c0);
                    StarRec_PAL_strcat(DSR_handles[handle]->message, s_08160b80);
                    internStarRec_PAL_free(wordNames);
                    internStarRec_PAL_free(wordConfidences);
                    internStarRec_PAL_free(wordScores);
                    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
                    return 21;
                }
                *p = 0;
                if (!reserved)
                    wordConfidences[i] = atoi(q);
                *p = end;
                p++;
            }
            i++;
        }
    }
    {
        int score = timing->scores[index];
        struct DsrSearch *search = DSR_handles[handle]->search;

        search->info->invoked = 0;
        ret = 0;
        if (count != 0) {
            struct DsrRules *rules = ((struct DsrSrec *)DSR_handles[handle]->srec)->lexicon->rules;
            int n = search->net->count;
            int total = rules->count;

            if (n > 1 && StarRec_PAL_strcmp(rules->text + rules->offsets[total - n + 2], s_08160b5c) == 0)
                ((struct DsrSearch *)DSR_handles[handle]->search)->info->invoked = 1;
            ((struct DsrSearch *)DSR_handles[handle]->search)->info->mode = DSR_handles[handle]->config->f2188;
            ret = DsrResult_Build(DSR_handles[handle]->search, count, wordNames, wordIds, wordSpans, wordConfidences,
                                  &nodes, index);
        }
        StarRec_PAL_sprintf(timing->text, s_08160b64, score);
    }
    if (index == 0) {
        for (i = 0; i < count; i++)
            StarRec_PAL_sprintf(timing->text + timing->step * (i + 2) + 8, s_08160b64, wordScores[i]);
    }
    internStarRec_PAL_free(wordNames);
    internStarRec_PAL_free(wordSpans);
    internStarRec_PAL_free(wordIds);
    internStarRec_PAL_free(wordConfidences);
    internStarRec_PAL_free(wordScores);
    if (ret != 0) {
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        if (ret == 0xc610)
            return 9;
        return 21;
    }
    if (count != 0) {
        int err = DsrF_ResolveResults(handle, nodes, index);

        if (err != 0) {
            DsrParam_MutexSignal(DSR_handles[handle]->mutex);
            return err;
        }
    }
    *result = nodes;
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return 0;
}
