/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
int Srec_001(const unsigned char *data) __asm__("FUN_080b3308");
int Srec_048(const unsigned char *data, const char *magic, int *size, int *swapped) __asm__("FUN_080b93a0");
void StarRecNet_ResetRule(struct SrecLexicon *net, int rule) __asm__("FUN_08103e18");
struct SrecRuleTree *StarRecTree_Create(int size) __asm__("FUN_08100e88");
void StarRecTree_Add(struct SrecRuleTree *tree, int count, int *phones, int index) __asm__("FUN_08100f74");
int StarRecTree_Finish(struct SrecRuleTree *tree) __asm__("FUN_081014a0");
int Srec_LoadNet(struct Srec *srec, int rule, const unsigned char *data) __asm__("FUN_080be3bc");

extern char s_0816168c[];

int Srec_LoadNet(struct Srec *srec, int rule, const unsigned char *data)
{
    struct SrecLexicon *net = srec->lex->lexicon;
    struct SrecGroup *groups;
    struct SrecRule *rules;
    struct SrecRuleSize *sizes;
    struct SrecRuleTree *tree;
    int word;
    int total;
    int first;
    int length;
    int count;
    char *names = 0;
    int *offsets = 0;
    unsigned char *flags;
    int i;
    int phone;
    int value;
    int mode;
    int j;
    int pos;
    int size;
    int nwords;
    int k;
    int index;
    int step;
    int limit;
    int start;
    int result;
    int phones[1023];
    char begin;
    int error;
    int swapped;

    StarRecNet_ResetRule(net, rule);
    srec->flags |= 4;
    if (!data)
        return 0;
    error = Srec_048(data, s_0816168c, &size, &swapped);
    if (error)
        return error;
    if (!size)
        return 0;
    data += 24;
    value = data[0];
    mode = data[1];
    nwords = Srec_001(data + 2);
    if (!nwords)
        return 0;
    i = Srec_001(data + 6);
    if (srec->f548 != i)
        return -4;
    data += value;
    size = size - value;
    pos = 0;
    error = -5;
    groups = net->groups;
    rules = net->rules;
    sizes = net->sizes;
    flags = net->flags;
    index = 0;
    k = 0;
    nwords = 0;
    first = 0;
    total = 0;
    length = 0;
    start = index;
    begin = 1;
    limit = groups[rule].first + sizes[rule].count;
    while (pos < size) {
        do {
            index += step = data[pos++];
        } while (step == 255);
        if (index >= limit || groups[rule].first > index) {
            error = -6;
            goto done;
        }
        if (step > 0 || begin)
            length = length - pos;
        if (mode & 1)
            while (data[pos++])
                ;
        if (step > 0 || begin) {
            first++;
            length += pos;
        }
        begin = 0;
        count = data[pos++];
        total += count;
        for (j = 0; j < count; j++) {
            if (mode & 2)
                while (data[pos++])
                    ;
            if (mode & 4) {
                value = data[pos++];
                value += data[pos++] << 8;
                pos += value * 2;
            }
        }
        nwords++;
    }
    if (total) {
        tree = rules[rule].tree = StarRecTree_Create(total);
        if (!tree)
            goto done;
        if (mode & 1) {
            names = rules[rule].names = internStarRec_PAL_calloc(length, 1);
            if (!names)
                goto done;
            rules[rule].size = length;
            offsets = rules[rule].offsets;
        }
        pos = 0;
        length = 0;
        index = start;
        begin = 1;
        for (k = 0; k < nwords; k++) {
            do {
                index += step = data[pos++];
            } while (step == 255);
            word = index - groups[rule].first;
            if (mode & 1) {
                if (step > 0 || begin) {
                    offsets[word] = length;
                    while (names[length++] = data[pos++])
                        ;
                } else {
                    while (data[pos++])
                        ;
                }
            }
            begin = 0;
            count = data[pos++];
            for (j = 0; j < count; j++) {
                if (mode & 2)
                    while (data[pos++])
                        ;
                if (mode & 4) {
                    int n = 1023;

                    value = data[pos++];
                    value += data[pos++] << 8;
                    if (value < n)
                        n = value;
                    for (i = 0; i < n; i++) {
                        phone = data[pos++];
                        phone += data[pos++] << 8;
                        phones[i] = phone;
                    }
                    if (value > n)
                        pos += (value - n) * 2;
                    StarRecTree_Add(tree, n, phones, word);
                    flags[sizes[rule].flags + word] |= 2;
                }
            }
        }
        tree->f52 = tree->f64 + (total - first) + 1;
        result = StarRecTree_Finish(tree);
        switch (result) {
        case 0:
            error = 0;
            break;
        case 0xcc10:
            error = -5;
            break;
        default:
            error = -30000;
            break;
        }
        data += pos;
        size = size - pos;
        pos = 0;
    }
    if (pos != size)
        error = -3;
    else
        error = 0;
done:
    if (error)
        StarRecNet_ResetRule(net, rule);
    return error;
}
