/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct PNetArc {
    int child;
    int begin;
    int end;
    int f12[2];
    int f20;
    int type;
    int f28;
    int f32[2];
    int f40;
    int f44[20];
    unsigned short flags;
    short f126;
    int f128[3];
};

struct PNetText {
    struct Scores *scores;
    int f4[11];
    struct PNetArc *arcs;
    int f52[5];
    unsigned short *text;
    int f76[41];
    void *options;
    int f244[5];
    char message[1];
};

struct Phonetizer {
    int f0[271];
    void *lexicon;
};

extern int pnet_trace __asm__("d_08180bd0");
extern int pnet_once __asm__("d_0817fe2c");
extern char pnet_text[] __asm__("d_08180be8");
extern const char s_0817a68c[], s_0817a6a0[], s_0817a628[];

int PNet_ToUtf8(const unsigned short *text, int begin, int end) __asm__("FUN_0810947c");
int LexFind_Get(void *lexicon, const unsigned short *text, int len, int *found, unsigned short *mask,
                unsigned short *right, int *whole, unsigned short *flags, void *options) __asm__("FUN_081075f8");
int PNet_LookUp(struct Phonetizer *self, struct PNetText *net, struct PNetArc *first, struct PNetArc *last, int *result)
    __asm__("FUN_08109fb4");

int PNet_LookUp(struct Phonetizer *self, struct PNetText *net, struct PNetArc *first, struct PNetArc *last, int *result)
{
    unsigned short mask;
    unsigned short flags;
    unsigned short right;
    int whole;
    int found;
    struct PNetArc *arc;
    const char *text;
    int ret;

    found = 0;
    mask = 0;
    flags = 0;
    right = 0;
    whole = 0;
    if (pnet_trace)
        PNet_ToUtf8(net->text, first->begin, last->end);
    ret = LexFind_Get(self->lexicon, net->text + first->begin, last->end - first->begin, &found, &mask, &right, &whole,
                      &flags, net->options);
    if (ret != 0) {
        PNet_ToUtf8(net->text, first->begin, last->end);
        StarRec_PAL_strcpy(net->message, s_0817a68c);
        if (StarRec_PAL_strlen(pnet_text) <= 461)
            StarRec_PAL_strcat(net->message, pnet_text);
        else
            StarRec_PAL_strcat(net->message, s_0817a6a0);
        StarRec_PAL_strcat(net->message, s_0817a628);
    } else {
        if (found) {
            if (whole) {
                first->child = last->child;
                first->end = last->end;
                first->f20 = last->f20;
                first->f28 = 1;
                if (first->type == 1)
                    first->f40 = 1;
                ret = Scores_Mask(net->scores, (struct ScorePair *)first, mask);
                if (ret != 0)
                    goto done;
            } else {
                arc = first;
                do {
                    ret = Scores_Mask(net->scores, (struct ScorePair *)arc, mask);
                    if (ret != 0)
                        return ret;
                    arc->flags = flags;
                    if (arc == last)
                        break;
                    arc = &net->arcs[first->child];
                } while (pnet_once);
            }
        }
        if (result != 0)
            *result = found;
    }
done:
    return ret;
}
