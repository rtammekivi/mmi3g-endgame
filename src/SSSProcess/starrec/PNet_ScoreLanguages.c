/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct LangName {
    char name[40];
};

struct Trigram {
    short count;
    unsigned char *chars;
    int *scores;
};

struct LangModel {
    unsigned short count;
    unsigned short *chars;
    int f8[4];
    struct Trigram *trigrams;
};

struct LangSet {
    int f0;
    struct LangName *names;
    int f8;
    int count;
    int f16[3];
    struct LangModel *models;
    int f32[2];
    int disabled;
};

struct PNetPhase {
    int next;
    int begin;
    int end;
    int f12[3];
    int kind;
    int udp;
    int f32;
    int best;
    int f40;
    double scores[10];
    short mask;
    int convert;
    int nested;
    int child;
};

struct CodeBuf {
    unsigned short *data;
    int size;
    int count;
};

struct PNetText {
    struct LangSet *langs;
    int nlangs;
    int f8[10];
    struct PNetPhase *phases;
    int f52[5];
    unsigned short *text;
    int f76[7];
    struct CodeBuf codes;
};

extern int Lex_debug __asm__("d_08180bd0");
extern int Lang_debug __asm__("d_08180be0");
extern char PNet_utf8[] __asm__("d_08180be8");
extern char s_0817a3d4[];
extern char s_0817a414[];
extern char s_0817a5cc[];
extern char s_0817a5e8[];
extern char s_0817a5f4[];

int StarRec_PAL_printf(const char *format, ...);
int DynBuf_SetCount(void *data, int *size, int *count, int itemSize, int n, int spare, const char *caller)
    __asm__("FUN_081079c8");
void Lex_Trace(const char *format, ...) __asm__("FUN_081078ac");
int PNet_ToUtf8(const unsigned short *text, int begin, int end) __asm__("FUN_0810947c");
int PNet_ScoreLanguages(struct PNetText *net, int first, int end) __asm__("FUN_081094d0");

static inline short findChar(struct LangModel *model, unsigned short code)
{
    short low = 0;
    short high = model->count - 1;

    while (low != high) {
        short mid = (low + high) / 2;

        if (model->chars[mid] < code)
            low = mid + 1;
        else
            high = mid;
    }
    if (model->chars[low] != code)
        low = -1;
    return low;
}

static inline short findNext(struct Trigram *trigram, short code)
{
    short low = 0;
    short high = trigram->count - 1;

    while (low != high) {
        short mid = (low + high) / 2;

        if (code > trigram->chars[mid])
            low = mid + 1;
        else
            high = mid;
    }
    if (code != trigram->chars[low])
        low = -1;
    return low;
}

static inline void copyChars(struct LangModel *model, const short *codes, int count, char *out)
{
    int i;

    for (i = 0; i < count; i++)
        out[i] = model->chars[codes[i]];
    out[count] = 0;
}

static inline double scoreTrigram(struct LangModel *model, short *context)
{
    double score = 0.0;
    int found = 0;
    struct Trigram *trigram = &model->trigrams[context[0] * model->count + context[1]];

    if (trigram->count != 0) {
        short index = findNext(trigram, context[2]);

        if (index >= 0) {
            score = trigram->scores[index] / 100.0;
            found = 1;
        }
    }
    if (found == 0)
        score = -14.508657738524;
    return score;
}

static inline int scoreText(struct LangSet *langs, int language, const unsigned short *text, int size,
    struct CodeBuf *codes, double *out)
{
    int n = size;
    double total = -10000.0;
    int err = 0;
    struct LangModel *model;
    short context[3];
    int i;

    if (Lex_debug != 0) {
        PNet_ToUtf8(text, 0, size);
        StarRec_PAL_printf(PNet_utf8);
    }
    if (codes == 0)
        return 54237;
    codes->count = 0;
    err = DynBuf_SetCount(&codes->data, &codes->size, &codes->count, 2, size, 100, s_0817a5cc);
    if (err == 0) {
        model = &langs->models[language];
        for (i = 0; i < n; i++) {
            short code = findChar(model, text[i]);

            if (code < 0) {
                total = -10000.0;
                goto done;
            }
            codes->data[i] = code;
        }
        if (Lex_debug != 0) {
            for (i = 0; i < n; i++)
                PNet_utf8[i] = model->chars[codes->data[i]];
            PNet_utf8[n] = 0;
        }
        total = 0.0;
        for (i = 0; i < n; i++) {
            if (i == 0) {
                context[0] = 0;
                context[1] = codes->data[0];
                if (n > 1)
                    context[2] = codes->data[1];
                else
                    context[2] = 0;
            } else if (i == n - 1) {
                context[0] = codes->data[i - 1];
                context[1] = codes->data[i];
                context[2] = 0;
            } else {
                context[0] = codes->data[i - 1];
                context[1] = codes->data[i];
                context[2] = codes->data[i + 1];
            }
            if (Lex_debug != 0)
                copyChars(model, context, 3, PNet_utf8);
            total += scoreTrigram(model, context);
        }
    }
done:
    *out = total;
    return err;
}

static inline int scorePhase(struct PNetText *net, struct PNetPhase *phase)
{
    int err = 0;
    int i;

    if (Lex_debug != 0) {
        PNet_ToUtf8(net->text + phase->begin, 0, phase->end - phase->begin);
        Lex_Trace(s_0817a3d4, PNet_utf8);
    }
    phase->best = 0;
    for (i = 0; i < net->langs->count; i++) {
        double score = 0.0;
        struct LangSet *langs = net->langs;

        if (langs->disabled != 0) {
            score = 0.0;
        } else if (phase->kind == 0) {
            int size = phase->end - phase->begin;

            err = (unsigned short)scoreText(langs, i, net->text + phase->begin, size, &net->codes,
                &score);
            if (err != 0)
                break;
            score /= size;
        }
        phase->scores[i] = score;
        if (Lex_debug != 0)
            Lex_Trace(s_0817a5e8, net->langs->names[i].name, score);
    }
    return err;
}

int PNet_ScoreLanguages(struct PNetText *net, int first, int end)
{
    struct PNetPhase *phases = net->phases;
    int index = first;
    int err = 0;

    do {
        struct PNetPhase *phase = &phases[index];

        if (phase->udp != 1) {
            int convert = phase->convert;
            int nested = phase->nested;

            if (convert != 0) {
                double max;
                double value;
                int i;

                err = (unsigned short)scorePhase(net, phase);
                if (err != 0)
                    return err;
                max = -1.7976931348623157e308;
                for (i = 0; i < net->nlangs; i++) {
                    value = phase->scores[i];
                    if (value > max)
                        max = value;
                }
                for (i = 0; i < net->nlangs; i++) {
                    value = phase->scores[i] - max;
                    phase->scores[i] = value;
                    if (Lex_debug != 0)
                        Lex_Trace(s_0817a5e8, net->langs->names[i].name, phase->scores[i]);
                }
                if (Lang_debug != 0 && phase->kind == 0) {
                    PNet_ToUtf8(net->text + phase->begin, 0, phase->end - phase->begin);
                    Lex_Trace(s_0817a3d4, PNet_utf8);
                    for (i = 0; i < net->langs->count; i++)
                        Lex_Trace(s_0817a5f4, net->langs->names[i].name, phase->scores[i]);
                    Lex_Trace(s_0817a414);
                }
            }
            if (nested != 0) {
                err = PNet_ScoreLanguages(net, phase->child, index);
                if (err != 0)
                    return err;
            }
        }
        index = phase->next;
    } while (index >= 0 && index != end);
    return err;
}
