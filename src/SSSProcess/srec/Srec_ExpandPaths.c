/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *data);
int bitarray_tst(struct bitarray *bits, unsigned int index);
int Srec_HasTriple(struct SrecPhon *phon, int left, int right, int leftF4, int rightF4) __asm__("FUN_080ca98c");
void Srec_ExpandPaths(struct SrecPhon *phon, int from, int to, int max, int start, struct bitarray **sets,
                      int *counts) __asm__("FUN_080cab8c");

void Srec_ExpandPaths(struct SrecPhon *phon, int from, int to, int max, int start, struct bitarray **sets, int *counts)
{
    int i;
    int k;
    int count;
    int stop = 0;
    int pos;
    int bit;
    struct SrecPaths *paths = &phon->paths;
    unsigned int length = paths->lengths[from];
    int *choices;
    int *values;
    int value;
    int id;
    int class;
    struct SrecNodeSet *members;
    struct SrecNode *nodes = phon->lexicon->net->nodes;
    int last = 0;
    int set = start;
    int found = 0;
    int made = 0;
    int j;

    if (!length)
        return;
    choices = internStarRec_PAL_calloc(length * 2, sizeof(int));
    values = internStarRec_PAL_calloc(length, sizeof(int));
    for (i = 0; i < length; i++)
        values[i] = paths->f8[from][i];
    i = 0;
    count = 0;
    for (; i < length; i++) {
        value = values[i];
        if (value < -1) {
            choices[count++] = -1;
            choices[count++] = counts[set++] - 1;
        }
    }
    k = count - 2;
    while (made < max && !stop && to >= 0) {
        if (k >= 0) {
            last = 0;
            if (choices[k] < choices[k + 1]) {
                choices[k] = choices[k] + 1;
            } else {
                while (choices[k] == choices[k + 1] && k >= 0)
                    k -= 2;
                if (k < 0)
                    break;
                choices[k] = choices[k] + 1;
                for (j = k + 2; j < count; j += 2)
                    choices[j] = -1;
                k = count - 2;
            }
        }
        if (k < 0)
            stop = 1;
        pos = 0;
        set = start;
        for (i = 0; i < length; i++) {
            found = 0;
            if (choices[pos] == -1)
                choices[pos] = 0;
            if ((value = values[i]) < -1) {
                int phone;
                int f4;

                j = -1;
                members = &phon->buffer->sets[-value - 2];
                bit = 0;
                value = members->first;
                while (sets[set]->size > bit) {
                    if (bitarray_tst(sets[set], bit)) {
                        j++;
                        if (choices[pos] == j) {
                        if (!last) {
                            phone = last;
                            f4 = -1;
                        }
                        if (last > 1) {
                            phone = nodes[last - 2].phone;
                            f4 = nodes[last - 2].f4;
                        }
                        if (Srec_HasTriple(phon, nodes[value].phone, phone, nodes[value].f4, f4)) {
                            paths->f8[to][i] = value + 2;
                            last = value + 2;
                            pos += 2;
                            found = 1;
                            break;
                        }
                        if (choices[pos] == choices[pos + 1])
                            k = pos;
                        break;
                        }
                    }
                    bit++;
                    value = nodes[value].next;
                }
                set++;
            } else if (values[i] > -1) {
                int phone = value;

                if (value > 1)
                    phone = phon->lexicon->net->nodes[value - 2].phone;
                id = phon->models->models[phone].id;
                class = id >= 0 ? phon->lexicon->classes[id] : 4;
                if (class > 1)
                    last = value;
                paths->f8[to][i] = value;
                found = 1;
            }
            if (!found)
                break;
            paths->f24[to][i] = paths->f24[from][i];
            paths->f28[to][i] = paths->f28[from][i];
            paths->f32[to][i] = paths->f32[from][i];
            paths->f4444[to][i] = paths->f4444[from][i];
        }
        paths->lengths[to] = paths->lengths[from];
        paths->f36[to] = paths->f36[from];
        paths->f40[to] = paths->f40[from];
        if (found) {
            to--;
            made++;
        }
    }
    internStarRec_PAL_free(choices);
    choices = 0;
    internStarRec_PAL_free(values);
    values = 0;
}
