/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

struct SrecRule {
    struct SrecRuleTree *tree;
    int used;
    int size;
    int *offsets;
    char *names;
    int f20[2];
};

struct SrecRuleNode {
    int phone;
    int next;
};

struct SrecRuleTree {
    int f0[14];
    int count;
    struct SrecRuleNode *nodes;
};

struct SrecGroup {
    int f0[2];
    int first;
    int f12;
};

struct SrecWords {
    int f0[11];
    unsigned char *flags;
    int f48;
    int f52;
    int f56;
    int f60;
    struct SrecGroup *groups;
    int f68;
    struct SrecRule *rules;
    int f76;
    struct SrecRuleSize *sizes;
};

char *StarRec_PAL_strcpy(char *to, const char *from);
char *StarRec_PAL_strncpy(char *to, const char *from, int size);
unsigned int StarRec_PAL_strlen(const char *text);
int StarRec_PAL_strcmp(const char *a, const char *b);
void *internStarRec_PAL_malloc(unsigned int size);
void internStarRec_PAL_free(void *data);
char *StarRec_PAL_strcat(char *to, const char *from);
void uint2dezstr(int value, char *text);
void *internStarRec_PAL_realloc(void *data, unsigned int size);
unsigned int Srec_063(unsigned int code) __asm__("FUN_080bb648");
int UTF8_To_UCS2(const char *from, unsigned short *to, int size);
int StarRecPhone_ParseAll(const char *text, short *codes, int max) __asm__("FUN_08100c18");
int StarRecPhone_Print(short code, char *text) __asm__("FUN_08100b60");
struct SrecRuleTree *StarRecTree_Create(int size) __asm__("FUN_08100e88");
void Srec_062(struct Srec *srec, const char *text, int *phones, int count) __asm__("FUN_080bb49c");
void Srec_PrintGraPho(struct Srec *srec, const char *graphemes, const char *phonemes,
                      int level) __asm__("FUN_080bc1f4");
int StarRecNet_GrowRule(struct SrecWords *net, int rule, int size) __asm__("FUN_081034c0");
int StarRecPhone_Convert(char *to, const char *text, unsigned char charset) __asm__("FUN_0810063c");
int StarRecPhone_ToModels(struct SrecText *parser, short *from, short *to, int count, int *max,
                          int mode) __asm__("FUN_081056d4");
void StarRecTree_Add(struct SrecRuleTree *tree, int count, int *phones, int index) __asm__("FUN_08100f74");
int StarRecTree_Find(struct SrecRuleTree *tree, int count, int *phones) __asm__("FUN_08104216");
int Srec_AddWord(struct Srec *srec, int rule, int index, const char *name, char *text, int converted, int compact,
                 int mode, int *exists, int coding) __asm__("FUN_080bb6ac");

extern char s_08161138[], s_08161124[][];

extern char s_0816159c[];

void Srec_062(struct Srec *srec, const char *text, int *phones, int count)
{
    struct SrecOutput *output = &srec->session.phones;

    if (output->print) {
        char first[] = "Pho: <";
        char second[] = "> Mod: <";
        char last[] = ">";
        int size = StarRec_PAL_strlen(text) + count * 11 + 16;
        char *buffer = internStarRec_PAL_malloc(size);
        const char *message = "not enough memory";
        int i;

        if (buffer) {
            message = StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcpy(buffer, first), text), second);
            for (i = 0; i < count; i++) {
                if (i)
                    StarRec_PAL_strcat(buffer, s_08161138);
                uint2dezstr(phones[i], buffer + StarRec_PAL_strlen(buffer));
            }
            StarRec_PAL_strcat(buffer, last);
        }
        output->print(output->context, output->user, message, StarRec_PAL_strlen(message) + 1, 12);
        internStarRec_PAL_free(buffer);
        buffer = 0;
    }
}

unsigned int Srec_063(unsigned int code)
{
    int length;

    if (code <= 127)
        length = 1;
    else if (code > 239)
        length = 4;
    else if (code > 223)
        length = 3;
    else if (code > 191)
        length = 2;
    else
        length = 0;
    return length;
}

int Srec_AddWord(struct Srec *srec, int rule, int index, const char *name, char *text, int converted, int compact,
                 int mode, int *exists, int coding)
{
    int result;
    int total;
    struct SrecWords *net;
    struct SrecGroup *groups;
    struct SrecRule *rules;
    struct SrecRuleSize *sizes;
    struct SrecRuleTree *tree;
    int max;
    int n;
    int pos;
    int size;
    int error;
    int grown = 0;

    net = (struct SrecWords *)srec->lex->lexicon;
    groups = net->groups;
    rules = net->rules;
    sizes = net->sizes;
    total = net->f52 + net->f56 + net->f60;
    if (rule >= total)
        return -1;
    if (groups[rule].first > index)
        return -1;
    if (sizes[rule].count <= index) {
        if (!sizes[rule].growing)
            return -1;
        grown = StarRecNet_GrowRule((struct SrecWords *)srec->lex->lexicon, rule, index + 1);
        if (!grown)
            srec->pending = index + 1;
    }
    if (coding) {
        const unsigned char *p = (const unsigned char *)text;

        if (srec->parser->count < 0)
            return -15;
        n = 0;
        while (1) {
            unsigned short code = 0;
            unsigned int length = 1;

            if (srec->maxPhones - 1 > n) {
                code = *p;
                switch (coding) {
                case 1:
                    break;
                case 2:
                    length = Srec_063(code);
                    if (length > 1 || length == 0) {
                        unsigned short wide;
                        char buffer[8];

                        StarRec_PAL_strncpy(buffer, (const char *)p, length);
                        buffer[length] = 0;
                        if (UTF8_To_UCS2(buffer, &wide, 4) || wide > 255)
                            return -5;
                        code = wide;
                    }
                    break;
                default:
                    StarRec_PAL_strcpy(srec->message, "invalid pseudo-phonetic selection parameter");
                    return 99;
                }
            }
            srec->codes[n] = code;
            if (!code)
                break;
            p = p + length;
            n++;
        }
    } else {
        char **buffer = &srec->text;
        int *room = &srec->textSize;
        int tries;
        int length;
        char *data;

        length = StarRec_PAL_strlen(text);
        if (*room <= length) {
            data = internStarRec_PAL_realloc(*buffer, length + 1);
            if (!data)
                return -3;
            *buffer = data;
            *room = length + 1;
        }
        if (converted) {
            result = StarRecPhone_Convert(*buffer, text, srec->charset >> 24);
            if (result == 1)
                return -10;
            if (result == 2)
                return -13;
        } else {
            StarRec_PAL_strcpy(*buffer, text);
        }
        text = *buffer;
        tries = 100;
        while (1) {
            n = StarRecPhone_ParseAll(*buffer, srec->codes, srec->maxPhones);
            if (n == -2)
                tries = 0;
            if (n == -1)
                tries++;
            if (tries > 4 || n >= 0 || length <= 0)
                break;
            length--;
            (*buffer)[length] = 0;
        }
    }
    if (n <= 0)
        return -5;
    max = srec->maxPhones;
    error = StarRecPhone_ToModels(srec->parser, srec->codes, srec->codes, n, &max, coding);
    if (error == 18823) {
        if (!StarRecPhone_Print(srec->codes[0], srec->message))
            srec->message[0] = 0;
        return -11;
    }
    if (error)
        return -6;
    n = 0;
    {
        int zeros = 0;
        int empty = 1;
        int i;

        for (i = 0; i < max; i++) {
            empty = empty && !srec->codes[i];
            if (i > 0 && !srec->codes[i])
                zeros++;
            else
                zeros = 0;
            srec->phones[n] = srec->codes[i];
            if (!compact || !i || !(zeros & 1))
                n++;
        }
        if (empty == 1)
            return -14;
    }
    if (mode == 2) {
        unsigned char mask;

        Srec_PrintGraPho(srec, name, text, 1);
        Srec_062(srec, text, srec->phones, n);
        size = srec->pending--;
        if (size <= 0)
            srec->pending = size = 1;
        else if (sizes[rule].count < size)
            size = sizes[rule].count;
        if (!rules[rule].tree) {
            rules[rule].names = 0;
            rules[rule].size = 0;
            rules[rule].used = 0;
            rules[rule].tree = StarRecTree_Create(size);
            if (!rules[rule].tree)
                return -3;
        }
        tree = rules[rule].tree;
        pos = index - groups[rule].first;
        mask = 2;
        if (!(net->flags[sizes[rule].flags + pos] & mask)) {
            unsigned int room;
            int length;
            int offset;
            unsigned int end;
            int bytes;
            char *names;

            if (!name)
                return -12;
            room = rules[rule].size;
            length = StarRec_PAL_strlen(name) + 1;
            offset = rules[rule].used;
            end = offset + length;
            if (end > room) {
                bytes = (size - 1) * 15 + end;
                names = internStarRec_PAL_realloc(rules[rule].names, bytes);
                if (!names)
                    return -3;
                rules[rule].names = names;
                rules[rule].size = bytes;
            }
            rules[rule].offsets[pos] = offset;
            rules[rule].used = end;
            StarRec_PAL_strcpy(rules[rule].names + offset, name);
        }
        StarRecTree_Add(tree, n, srec->phones, pos);
        net->flags[sizes[rule].flags + pos] |= mask;
        srec->flags |= 4;
    } else if (!mode) {
        struct SrecRule *entry = &rules[rule];
        struct SrecRuleTree *words = entry->tree;

        if (words) {
            int node;
            int i;
            const char *other;
            int k;
            int count = words->count;

            *exists = 0;
            node = StarRecTree_Find(words, n, srec->phones);
            if (node >= 0) {
                for (i = 0; !*exists && i < count; i++) {
                    k = i;
                    while (k >= 0) {
                        if (words->nodes[k].phone == node) {
                            other = entry->names + entry->offsets[i];
                            if (StarRec_PAL_strcmp(other, name) == 0) {
                                *exists = 1;
                                break;
                            }
                        }
                        k = words->nodes[k].next;
                        if (k > i && k < count)
                            count = k;
                    }
                }
            }
        }
    }
    return 0;
}

void Srec_PrintGraPho(struct Srec *srec, const char *graphemes, const char *phonemes, int level)
{
    struct SrecOutput *output = &srec->session.words;

    if (!graphemes)
        graphemes = s_08161124;
    if (output->print) {
        char first[] = "Gra: <";
        char second[] = "> Pho: <";
        char last[] = ">";
        int size = StarRec_PAL_strlen(graphemes) + StarRec_PAL_strlen(phonemes) + 16;
        char *buffer = internStarRec_PAL_malloc(size);
        const char *text = "not enough memory";

        if (buffer)
            text = StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcpy(buffer, first), graphemes), second), phonemes), last);
        output->print(output->context, output->user, text, -1, level);
        internStarRec_PAL_free(buffer);
        buffer = 0;
    }
}
