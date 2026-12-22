/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void Srec_MarkPhones(struct SrecPhon *phon, unsigned char *flags, const short *symbols, const short *ranges, int start,
                     int end, int *scores, int score, int subrule) __asm__("FUN_080c383c");

void Srec_MarkPhones(struct SrecPhon *phon, unsigned char *flags, const short *symbols, const short *ranges, int start,
                     int end, int *scores, int score, int subrule)
{
    int i;
    short first = 0;
    short last = 0;
    int id;
    short any;
    int rule;
    int index;
    int from;
    int to;
    int more;
    int j;
    struct SrecItem *item;

    for (i = start; i < end; i++) {
        any = 0;
        if (symbols[i] < 0) {
            if (symbols[i + 1] < 0) {
                any = 1;
                more = (unsigned short)~symbols[i++];
                index = (unsigned short)~symbols[i];
                rule = phon->lexicon->subrules[index].rule;
                to = phon->lexicon->subrules[index].last;
                from = phon->lexicon->subrules[index].first;
                item = phon->lexicon->items[rule];
                if (item) {
                    if (to == -1)
                        to = phon->lexicon->sizes[rule].count;
                    if (subrule > -1 && more) {
                        item += subrule;
                        while (item) {
                            id = item->id;
                            if (id > 0 && !flags[id - 1]) {
                                scores[id - 1] = score;
                                flags[id - 1] = 1;
                            }
                            item = item->next;
                        }
                    } else {
                        if (from == to)
                            to++;
                        for (j = from; j < to; j++) {
                            item = phon->lexicon->items[rule];
                            item += j;
                            while (item) {
                                id = item->id;
                                item = item->next;
                                if (id > 0 && !flags[id - 1]) {
                                    scores[id - 1] = score;
                                    flags[id - 1] = 1;
                                }
                            }
                        }
                    }
                }
            } else {
                first = ~symbols[i];
                last = symbols[++i];
            }
        } else {
            first = symbols[i];
            last = first;
        }
        if (!any) {
            last = ranges[last + 1];
            first = ranges[first];
            while (first < last) {
                if (!flags[first]) {
                    scores[first] = score;
                    flags[first] = 1;
                }
                first++;
            }
        }
    }
}
