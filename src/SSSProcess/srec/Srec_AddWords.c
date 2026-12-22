/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void internStarRec_PAL_free(void *data);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void *StarRec_PAL_memcpy(void *to, const void *from, unsigned int size);
unsigned int StarRec_PAL_strlen(const char *text);
void CRYPTO_InitData(void);
void CRYPTO_DeCodeString(const char *text, char *to);
int Srec_AddWords(struct Srec *srec, int rule, int word, unsigned int *length,
                  unsigned char **data) __asm__("FUN_080bce0c");

extern int crypto_ready __asm__("d_0817f9b4");

extern char s_08161660[];

int Srec_AddWords(struct Srec *srec, int rule, int word, unsigned int *length, unsigned char **data)
{
    unsigned int size;
    int index;
    int last;
    int delta;
    int count;
    int n;
    int first;
    int end;
    unsigned char *to;
    unsigned char *start;
    int order = 0x10203;
    unsigned int sum;
    struct SrecSlot *slots;
    struct SrecSlot slot;
    struct SrecWordList *list;
    int i;
    unsigned int id;
    unsigned int nwords;

    *data = 0;
    internStarRec_PAL_free(srec->f572);
    srec->f572 = 0;
    *length = 0;
    slots = srec->lex->lexicon->rules[rule].slots;
    if (word == -1) {
        first = 0;
        end = srec->lex->lexicon->rules[rule].nslots;
    } else if (slots[word].list) {
        first = word;
        end = word + 1;
    } else {
        return -12;
    }
    last = 0;
    count = 0;
    size = 34;
    for (i = first; i < end; i++) {
        slot = slots[i];
        if (slot.list) {
            index = i;
            count++;
            delta = index - last;
            last = index;
            while (delta > 254) {
                size++;
                delta -= 255;
            }
            size++;
            list = slot.list;
            size++;
            while (list) {
                size += StarRec_PAL_strlen(list->text) + 1;
                list = list->next;
            }
        }
    }
    if (!count)
        return 0;
    srec->f572 = to = internStarRec_PAL_calloc(size, 1);
    if (!to)
        return -5;
    *data = to;
    *length = size;
    StarRec_PAL_memcpy(to, s_08161660, 12);
    to += 12;
    StarRec_PAL_memcpy(to, &order, 4);
    to += 4;
    size -= 24;
    *to++ = size;
    *to++ = size >> 8;
    *to++ = size >> 16;
    *to++ = size >> 24;
    start = to + 4;
    id = srec->f548;
    nwords = count;
    start[0] = 10;
    start[1] = 2;
    start[2] = nwords;
    start[3] = nwords >> 8;
    start[4] = nwords >> 16;
    start[5] = nwords >> 24;
    start[6] = id;
    start[7] = id >> 8;
    start[8] = id >> 16;
    start[9] = id >> 24;
    sum = 0;
    to = start + 10;
    last = 0;
    for (i = first; i < end; i++) {
        slot = slots[i];
        if (slot.list) {
            index = i;
            delta = index - last;
            last = index;
            while (delta > 254) {
                *to = 255;
                to++;
                delta -= 255;
            }
            *to = delta;
            to++;
            *to = slot.count;
            to++;
            list = slot.list;
            while (list) {
                if (!crypto_ready) {
                    CRYPTO_InitData();
                    crypto_ready = 1;
                }
                CRYPTO_DeCodeString(list->text, (char *)to);
                n = StarRec_PAL_strlen(list->text) + 1;
                to += n;
                list = list->next;
            }
        }
    }
    while (to > start) {
        to--;
        sum += *to;
    }
    to -= 4;
    *to++ = sum;
    *to++ = sum >> 8;
    *to++ = sum >> 16;
    *to = sum >> 24;
    return 0;
}
