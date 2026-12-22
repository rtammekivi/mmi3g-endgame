/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *data);
unsigned int StarRec_PAL_strlen(const char *text);
void *StarRec_PAL_memcpy(void *to, const void *from, unsigned int size);
int Srec_120(int flags) __asm__("FUN_080c118c");
int Srec_AddNet(struct Srec *srec, int rule, int *size, unsigned char **data) __asm__("FUN_080bda0c");

extern char s_0816167c[];

int Srec_AddNet(struct Srec *srec, int rule, int *size, unsigned char **data)
{
    unsigned int length;
    struct SrecLexicon *lexicon;
    struct SrecGroup *groups;
    struct SrecRule *rules;
    struct SrecRuleSize *sizes;
    struct SrecRuleTree *tree;
    struct SrecTranscript *transcripts;
    int node;
    int transcript;
    struct SrecRuleNode *nodes;
    short *phones;
    int word;
    int previous;
    int delta;
    int nwords;
    int phone;
    int count;
    int first;
    int end;
    int i;
    char *names;
    int *offsets;
    unsigned char *flags;
    unsigned char *out;
    unsigned char *text;
    unsigned char *body;
    int order = 0x10203;
    unsigned int sum;

    *size = 0;
    *data = 0;
    internStarRec_PAL_free(srec->f572);
    srec->f572 = 0;
    lexicon = srec->lex->lexicon;
    groups = lexicon->groups;
    rules = lexicon->rules;
    sizes = lexicon->sizes;
    flags = lexicon->flags;
    previous = 0;
    nwords = 0;
    length = 34;
    word = groups[rule].first;
    first = sizes[rule].flags;
    end = sizes[rule].count + first;
    tree = rules[rule].tree;
    if (!tree)
        return 0;
    transcripts = tree->transcripts;
    nodes = tree->nodes;
    phones = tree->phones;
    names = rules[rule].names;
    offsets = rules[rule].offsets;
    for (i = first; i < end; i++, word++) {
        if (Srec_120(flags[i])) {
            nwords++;
            length++;
            delta = word - previous;
            while (delta > 254) {
                previous += 255;
                delta = word - previous;
                length++;
            }
            previous = word;
            node = i - first;
            length = length + StarRec_PAL_strlen(&names[offsets[node]]) + 1;
            length++;
            while (node != -1) {
                length += 2;
                transcript = nodes[node].phone;
                while (transcript != -1) {
                    phone = transcripts[transcript].first;
                    do
                        length += 2;
                    while (phones[phone++] >= 0);
                    transcript = transcripts[transcript].next;
                }
                node = nodes[node].next;
            }
        }
    }
    if (!nwords)
        return 0;
    srec->f572 = out = internStarRec_PAL_calloc(length, 1);
    if (!out)
        return -5;
    *data = out;
    *size = length;
    StarRec_PAL_memcpy(out, s_0816167c, 12);
    out += 12;
    StarRec_PAL_memcpy(out, &order, 4);
    out += 4;
    length -= 24;
    *out++ = length;
    *out++ = length >> 8;
    *out++ = length >> 16;
    *out++ = length >> 24;
    body = out + 4;
    {
        unsigned int code = srec->f548;
        unsigned int n = nwords;

        body[0] = 10;
        body[1] = 5;
        body[2] = n;
        body[3] = n >> 8;
        body[4] = n >> 16;
        body[5] = n >> 24;
        body[6] = code;
        body[7] = code >> 8;
        body[8] = code >> 16;
        body[9] = code >> 24;
    }
    sum = 0;
    out = body + 10;
    previous = 0;
    word = groups[rule].first;
    first = sizes[rule].flags;
    end = sizes[rule].count + first;
    tree = rules[rule].tree;
    transcripts = tree->transcripts;
    nodes = tree->nodes;
    phones = tree->phones;
    names = rules[rule].names;
    offsets = rules[rule].offsets;
    for (i = first; i < end; i++, word++) {
        if (Srec_120(flags[i])) {
            int start;
            int code;
            unsigned char n;
            unsigned char c;

            delta = word - previous;
            while (delta > 254) {
                delta -= 255;
                *out++ = 255;
            }
            previous = word;
            *out++ = delta;
            node = i - first;
            text = &names[offsets[node]];
            while (*out++ = *text++)
                ;
            n = 0;
            while (node != -1) {
                n++;
                node = nodes[node].next;
            }
            *out++ = n;
            node = i - first;
            while (node != -1) {
                count = 0;
                text = out + 2;
                transcript = nodes[node].phone;
                while (transcript != -1) {
                    phone = transcripts[transcript].first;
                    start = phone;
                    while (phones[phone] >= 0)
                        phone++;
                    count = count + (phone - start) + 1;
                    while (phone >= start) {
                        code = phones[phone--];
                        if (code < 0)
                            code = ~code;
                        *text++ = (unsigned int)code >> 8;
                        *text++ = code;
                    }
                    transcript = transcripts[transcript].next;
                }
                *out++ = count & 0xff;
                *out++ = (unsigned int)count >> 8;
                text--;
                while (text > out) {
                    c = *out;
                    *out++ = *text;
                    *text-- = c;
                }
                out += count;
                node = nodes[node].next;
            }
        }
    }
    while (out > body)
        sum += *--out;
    out -= 4;
    *out++ = sum;
    *out++ = sum >> 8;
    *out++ = sum >> 16;
    *out = sum >> 24;
    return 0;
}
