/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void CRYPTO_InitData(void);
void CRYPTO_EnCodeString(const char *text, char *to);
int Srec_001(const unsigned char *data) __asm__("FUN_080b3308");
int Srec_048(const unsigned char *data, const char *magic, int *size, int *swapped) __asm__("FUN_080b93a0");
void StarRecRules_ReleaseSlots(struct SrecRule *rules, int rule) __asm__("FUN_08100e08");
void StarRecNet_ResetRule(struct SrecLexicon *net, int rule) __asm__("FUN_08103e18");
int StarRecTree_Reopen(struct SrecRuleTree *tree) __asm__("FUN_08101650");
int Srec_061(struct Srec *srec, int kind, int rule, int count) __asm__("FUN_080bb2fc");
int Srec_CheckAlternatives(struct Srec *srec, int rule, int first, int last) __asm__("FUN_080baf20");
int Srec_070(struct Srec *srec, int kind, int rule) __asm__("FUN_080bcca8");
void Srec_071(struct Srec *srec, int rule) __asm__("FUN_080bcdcc");
void DsrPhase_2619(struct SrecSlot *slot) __asm__("FUN_081103f4");
void Srec_SetModel(struct Srec *srec, int rule, int word) __asm__("FUN_080bb054");
int Srec_LoadWords(struct Srec *srec, int rule, const unsigned char *data, int replace,
                   int word) __asm__("FUN_080bd30c");

extern int crypto_ready __asm__("d_0817f9b4");

extern char s_08161670[];

int Srec_LoadWords(struct Srec *srec, int rule, const unsigned char *data, int replace, int word)
{
    struct SrecLexicon *net = srec->lex->lexicon;
    struct SrecRule *rules = net->rules;
    struct SrecRuleSize *sizes = net->sizes;
    int count;
    int skip;
    int mode;
    int j;
    int size;
    int pos;
    int end;
    int nwords;
    int index;
    int last;
    int step;
    int result;
    int length;
    struct SrecSlot *slots;
    struct SrecSlot *slot;
    struct SrecWordList *list;
    int error;
    int swapped;
    int from;
    int to;

    if (replace == 1) {
        StarRecRules_ReleaseSlots(rules, rule);
        StarRecNet_ResetRule(net, rule);
    } else {
        if (sizes[rule].count <= word || word < 0)
            return -7;
        if (!rules[rule].slots)
            return -11;
        if (rules[rule].slots[word].list)
            return -10;
    }
    srec->flags |= 4;
    if (!data)
        return 0;
    error = Srec_048(data, s_08161670, &size, &swapped);
    if (error)
        return error;
    if (!size)
        return 0;
    data += 24;
    skip = data[0];
    mode = data[1];
    if (mode != 2)
        return -2;
    nwords = Srec_001(data + 2);
    if (!nwords)
        return 0;
    if (data[size - 1])
        return -3;
    if (replace != 1 && nwords != 1)
        return -8;
    data += skip;
    size = size - skip;
    pos = 0;
    index = 0;
    while (pos < size) {
        do {
            step = data[pos];
            index += step;
            pos++;
        } while (step == 255);
        count = data[pos];
        pos++;
        for (j = 0; j < count; j++) {
            while (data[pos] && !error) {
                pos++;
                if (pos == size)
                    error = -3;
            }
            pos++;
        }
    }
    if (error)
        return error;
    last = index;
    if (!replace)
        last = word;
    if (rules[rule].slots) {
        if (sizes[rule].count <= last)
            return -6;
        slots = rules[rule].slots;
    } else {
        slots = internStarRec_PAL_calloc(last + 1, sizeof(struct SrecSlot));
        if (!slots)
            return -5;
        rules[rule].slots = slots;
    }
    index = 0;
    pos = 0;
    while (pos < size) {
        do {
            step = data[pos];
            index += step;
            pos++;
        } while (step == 255);
        count = data[pos];
        pos++;
        if (replace == 1)
            slot = slots + index;
        else
            slot = slots + word;
        slot->list = 0;
        slot->count = count;
        for (j = 0; j < count && !error; j++) {
            list = internStarRec_PAL_calloc(sizeof(struct SrecWordList), 1);
            if (!list) {
                error = -5;
            } else {
                end = pos;
                while (data[end])
                    end++;
                length = end - pos;
                list->text = internStarRec_PAL_calloc(1, length + 1);
                if (!list->text) {
                    error = -5;
                } else {
                    if (!crypto_ready) {
                        CRYPTO_InitData();
                        crypto_ready = 1;
                    }
                    CRYPTO_EnCodeString((const char *)data + pos, list->text);
                    pos += length + 1;
                    list->next = slot->list;
                    slot->list = list;
                }
            }
        }
    }
    if (!error)
        error = Srec_061(srec, 2, rule, last + 1);
    if (!error) {
        if (replace == 1) {
            from = 0;
            to = last;
        } else {
            from = word;
            to = word;
            if (rules[rule].tree) {
                result = StarRecTree_Reopen(rules[rule].tree);
                if (result == 0xcc10)
                    error = -5;
                else if (result)
                    error = -30000;
            }
        }
        if (!error) {
            result = Srec_CheckAlternatives(srec, rule, from, to);
            if (result) {
                if (result == -3)
                    error = -5;
                else
                    error = -30000;
            }
        }
    }
    if (!error) {
        error = Srec_070(srec, 2, rule);
    } else if (error == -5 || replace == 1) {
        StarRecRules_ReleaseSlots(rules, rule);
        Srec_071(srec, rule);
    } else {
        DsrPhase_2619(slots + word);
        Srec_SetModel(srec, rule, word);
        Srec_070(srec, 2, rule);
    }
    return error;
}
