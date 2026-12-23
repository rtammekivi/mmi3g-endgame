/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[476];
    void (*notify)(int handle, int code, unsigned short *words, void *arg);
    int f1908;
    void *arg;
    unsigned int nwords;
};

struct Alternative {
    int word;
    int f4;
    int f8;
    unsigned int weight;
};

struct Parser {
    int ready;
    int count;
    struct Alternative *words;
};

struct DsrState {
    int f0[332];
    struct Parser parser;
};

struct DsrText {
    int alternative;
    unsigned int count;
    const char **words;
    unsigned short *weights;
};

struct DsrData {
    unsigned short size;
    void *data;
};

extern char s_0815f484[], s_08160a10[], s_08160a2c[], s_08160a40[], s_08160a80[], s_08160a94[], s_08160aac[], s_08160ac8[];

void *internStarRec_PAL_malloc(unsigned int size);
const char *Srec_GetError(void *srec) __asm__("FUN_080bffb8");
int Srec_FindWord(void *srec, const char *word) __asm__("FUN_080bf4ac");
int Srec_GetWordCount(void *srec) __asm__("FUN_080bf4e0");
int Srec_GetWordType(void *srec, int word) __asm__("FUN_080c0034");
int Srec_SetStage(void *srec, int stage, unsigned short size, void *data) __asm__("FUN_080c0790");
int Srec_ProcessFrame(void *srec, int type, int mode, int word) __asm__("FUN_080b7b50");
int DsrF_GetWords(int handle, unsigned short **words) __asm__("FUN_080adb3c");
int DsrF_PutData(int handle, unsigned int type, void *data) __asm__("FUN_080b03dc");

static inline int DsrF_SetText(struct Parser *parser, struct DsrText *text, void *srec, char *message)
{
    unsigned int i;
    char name[] = "prepareParserTest";
    int ret = 0;

    if (text->alternative != 0) {
        StarRec_PAL_strcpy(message, s_08160a40);
        ret = 21;
    }
    if (ret == 0) {
        void *words = internStarRec_PAL_malloc(text->count == 0 ? 16 : text->count * 16);

        if (words == 0) {
            StarRec_PAL_strcpy(message, s_08160a80);
            ret = 21;
        } else {
            parser->words = words;
        }
    }
    parser->count = 0;
    for (i = 0; i < text->count && ret == 0; i++) {
        const char *name = text->words[i];
        int word = Srec_FindWord(srec, name);
        int count = Srec_GetWordCount(srec);
        int wildcard = 0;
        int known = 1;

        if (word < 0 || word >= count) {
            ret = 21;
            StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcpy(message, s_0815f484), name), s_08160a94);
        } else {
            switch (Srec_GetWordType(srec, word)) {
            case 3:
            case 4:
            case 9:
            case 10:
                break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 11:
            case 12:
                ret = 21;
                StarRec_PAL_strcpy(message, s_08160aac);
                break;
            case 2:
                wildcard = 1;
                break;
            case 1:
                known = 0;
                break;
            default:
                ret = 21;
                StarRec_PAL_strcpy(message, s_08160ac8);
                break;
            }
        }
        if (known && ret == 0) {
            int n = parser->count;
            unsigned int weight = wildcard ? 1000 : text->weights != 0 ? text->weights[i] : 0;

            parser->words[n].weight = weight;
            parser->words[n].f4 = -1;
            parser->words[n].word = word;
            parser->words[n].f8 = 0;
            parser->count++;
        }
    }
    parser->ready = ret == 0;
    return ret;
}

static inline int DsrF_SetData(int handle, unsigned int type, struct DsrData *data)
{
    int ret;
    unsigned int state = DSR_handles[handle]->state;
    struct DsrConfig *config;
    unsigned short *words;
    unsigned int count;

    if (state != 5 && state != 10 && state != 12) {
        ret = 2;
        DsrF_ReportState(handle);
    } else {
        ret = 0;
        switch (type) {
        case 128:
            ret = DsrF_SetText(&((struct DsrState *)DSR_handles[handle])->parser, (struct DsrText *)data, DSR_handles[handle]->srec,
                               DSR_handles[handle]->message);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7: {
            int code = Srec_SetStage(DSR_handles[handle]->srec, type, data->size, data->data);

            if (code != 0) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, Srec_GetError(DSR_handles[handle]->srec));
                if (code == -64)
                    return 45;
                if (code == -65)
                    return 13;
                return 21;
            }
            Srec_ProcessFrame(DSR_handles[handle]->srec, type, 255, -1);
            break;
        }
        default:
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160a10);
            ret = 21;
            break;
        }
        config = DSR_handles[handle]->config;
        if (config->notify != 0) {
            ret = DsrF_GetWords(handle, &words);
            if (ret == 0) {
                count = *words;
                if (config->nwords != count && count != 0) {
                    config->notify(handle, 0, words, config->arg);
                    config->nwords = count;
                }
            }
        }
    }
    return ret;
}

int DsrF_PutData(int handle, unsigned int type, void *data)
{
    int ret = DsrF_CheckState(handle, DSR_ANY_STATE);

    if (ret == 0) {
        ret = DsrF_SetData(handle, type, data);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
