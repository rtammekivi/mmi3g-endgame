/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void *internStarRec_PAL_realloc(void *data, unsigned int size);
void internStarRec_PAL_free(void *data);
void *StarRec_PAL_memset(void *to, int value, unsigned int size);
void *StarRec_PAL_memcpy(void *to, const void *from, unsigned int size);
int StarRec_PAL_memcmp(const void *a, const void *b, unsigned int size);
unsigned int StarRec_PAL_strlen(const char *text);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size);
struct bitarray *bitarray_new(unsigned int size);
void bitarray_free(struct bitarray *bits);
int bitarray_tst(struct bitarray *bits, unsigned int index);
void bitarray_set(struct bitarray *bits, unsigned int index);
const char *StarRecCode_GetName(struct SrecLexicon *lexicon, int code) __asm__("FUN_08103f58");
int Srec_130(int link, struct SrecPhon *phon) __asm__("FUN_080c1610");
void Srec_151(struct SrecPhon *phon, int link, int *rule, int *id, int *code, int *f4) __asm__("FUN_080ca884");
int Srec_GetBestScore(struct SrecPhon *phon, int index, int state) __asm__("FUN_080c7768");
int Srec_GetTripleScore(struct SrecModels *models, int phone, int next, int class, int nextClass, int f4,
                        int nextF4) __asm__("FUN_0810dc48");
int Srec_HasTriple(struct SrecPhon *phon, int left, int right, int leftF4, int rightF4) __asm__("FUN_080ca98c");
void Srec_ExpandPaths(struct SrecPhon *phon, int from, int to, int max, int start, struct bitarray **sets,
                      int *counts) __asm__("FUN_080cab8c");
int Confidence_Compute(int model, struct SrecSegmentStats *stats, int nstates) __asm__("FUN_0810caa0");
int vit_GenerateResult(struct SrecPhon *phon) __asm__("FUN_080c78c8");

extern char s_081617b8[];

int vit_GenerateResult(struct SrecPhon *phon)
{
    const char *function = s_081617b8;
    int error = 0;
    struct SrecLexicon *lexicon = phon->lexicon;
    struct SrecModels *models = phon->models;
    unsigned char *classes = lexicon->classes;
    struct SrecModel *table = models->models;
    struct SrecNode *nodes = lexicon->net->nodes;
    int nstates = phon->nstates;
    int state;
    int begin;
    int end;
    int split;
    int frame;
    int best;
    int link;
    int id;
    int class;
    int entry;
    unsigned int count;
    int result;
    int i;
    int found;
    int first;
    int last;
    int any;
    int matched;
    unsigned int otherLength;
    unsigned int length;
    const char *otherName;
    const char *name;
    struct SrecTrace *trace = &phon->trace;
    struct SrecPaths *paths = &phon->paths;
    struct SrecFrames *frames = &phon->frames;
    int score;
    int low;
    struct SrecSegmentStats *stats = paths->f1244;
    int bestScore;
    int lastScore;
    int offset;
    int ends[200];
    int begins[200];
    int hits[200];
    int done[100];
    int rows[200];
    int columns[200];
    int nsegments;
    unsigned int total = 1;
    int segment;
    int rule;
    int f4;
    int modelId;
    int code;

    paths->f4448 = nsegments = 0;
    if (frames->count <= 0)
        return error;
    offset = -3144;
    for (i = 0; frames->frame > i; i++)
        offset = offset - phon->history.beams[i];
    for (i = 0; i <= 199; i++) {
        hits[i] = 0;
        rows[i] = 0;
        columns[i] = 0;
        begins[i] = 0;
        ends[i] = 0;
    }
    for (i = 0; i <= 99; i++)
        done[i] = 0;
    any = 0;
    bestScore = 0;
    lastScore = 0;
    score = 0;
    result = 0;
    for (i = 0; i < nstates; i++) {
        state = frames->count * nstates + i;
        paths->f36[result] = trace->f0[state];
        count = 0;
        first = 1;
        last = !trace->previous[state];
        while (!last || trace->links[state] > 1 || trace->links[state] < 0) {
            link = entry = trace->links[state];
            if (link < 0) {
                struct SrecNodeSet *members = &phon->buffer->sets[-link - 1];

                total = total > members->bits->size ? total : members->bits->size;
                found = Srec_130(link, phon);
                link = nodes[found].phone;
                Srec_151(phon, found, &rule, &modelId, &code, &f4);
                name = StarRecCode_GetName(phon->lexicon, code);
                length = StarRec_PAL_strlen(name);
            } else {
                Srec_151(phon, link, &rule, &modelId, &code, &f4);
                name = StarRecCode_GetName(phon->lexicon, code);
                length = StarRec_PAL_strlen(name);
                if (link > 1)
                    link = nodes[link - 2].phone;
            }
            id = table[link].id;
            class = classes[id];
            end = state / nstates;
            begin = trace->previous[state] / nstates;
            if (count == 100) {
                unsigned int j;

                count--;
                for (j = 0; j < count; j++) {
                    paths->f8[result][j] = paths->f8[result][j + 1];
                    paths->f24[result][j] = paths->f24[result][j + 1];
                    paths->f28[result][j] = paths->f28[result][j + 1];
                    paths->f32[result][j] = paths->f32[result][j + 1];
                }
            }
            if (first && (class > 1 || last)) {
                if (trace->links[state] < 0)
                    paths->f36[result] = paths->f36[result] + Srec_GetBestScore(phon, trace->links[state], 0);
                else
                    paths->f36[result] = paths->f36[result] + Srec_GetTripleScore(models, link, 0, class, 4, -1, -1);
                first = 0;
            }
            matched = 0;
            for (segment = 0; paths->f4448 > segment; segment++) {
                int beginDelta = begin - begins[segment];
                int endDelta = end - ends[segment];

                if (beginDelta > -20 && beginDelta < 20 && endDelta > -20 && endDelta < 20) {
                    int other = paths->f8[rows[segment]][columns[segment]];
                    int otherRule;
                    int otherF4;
                    int otherId;
                    int otherCode;

                    if (other < 0) {
                        int k;
                        struct SrecNodeSet *members = &phon->buffer->sets[-other - 2];
                        int node;
                        struct SrecNode *list = phon->lexicon->net->nodes;

                        k = 0;
                        node = members->first;
                        while (members->bits->size > k) {
                            Srec_151(phon, node, &otherRule, &otherId, &otherCode, &otherF4);
                            otherName = StarRecCode_GetName(phon->lexicon, otherCode);
                            otherLength = StarRec_PAL_strlen(otherName);
                            if (otherLength == length && !StarRec_PAL_strncmp(otherName, name, otherLength)) {
                                stats[segment].hits = stats[segment].hits + 1;
                                hits[segment] = 1;
                                paths->f4444[result][count] = segment;
                                matched = 1;
                                break;
                            }
                            k++;
                            node = list[node].next;
                        }
                    } else {
                        Srec_151(phon, other, &otherRule, &otherId, &otherCode, &otherF4);
                        otherName = StarRecCode_GetName(phon->lexicon, otherCode);
                        otherLength = StarRec_PAL_strlen(otherName);
                        if (otherLength == length && !StarRec_PAL_strncmp(otherName, name, otherLength)) {
                            stats[segment].hits = stats[segment].hits + 1;
                            hits[segment] = 1;
                            paths->f4444[result][count] = segment;
                            matched = 1;
                            break;
                        }
                    }
                }
            }
            if (!matched) {
                rows[nsegments] = result;
                columns[nsegments] = count;
                paths->f4444[result][count] = nsegments;
                ends[nsegments] = end;
                begins[nsegments] = begin;
                low = 9431;
                best = begin;
                for (frame = begin; (end - begin) / 3 + begin >= frame; frame++) {
                    if (phon->history.bests[frame] <= low) {
                        low = phon->history.bests[frame];
                        best = frame;
                    }
                }
                if (low < -2461) {
                    int quiet = 1;

                    split = best;
                    while (split < end && quiet == 1) {
                        if (phon->history.bests[split + 1] > low + 2)
                            quiet = 0;
                        if (phon->history.gains[split] > 628)
                            quiet = 0;
                        split++;
                    }
                    split--;
                    if (begin + 1 >= split || end - 10 < split)
                        split = begin;
                } else {
                    split = begin;
                }
                score = trace->f0[state] - phon->history.bests[split];
                for (segment = split; segment <= end; segment++)
                    score = score - phon->history.beams[segment];
                stats[nsegments].length = end - split + 1;
                stats[nsegments].hits = 0;
                stats[nsegments].average = score / stats[nsegments].length;
                for (segment = begin; segment < split; segment++)
                    score = score - phon->history.beams[segment];
                score += phon->history.bests[split] - trace->f0[trace->previous[state]];
                paths->f32[result][count] = score * 30 / 4096;
                if (any)
                    stats[nsegments].offset = bestScore - paths->f36[result];
                if (nsegments < 199)
                    nsegments++;
            } else {
                paths->f32[result][count] = paths->f32[rows[segment]][columns[segment]];
            }
            if (trace->links[state] < 0) {
                int value = trace->links[state];

                entry = value - 1;
            }
            paths->f8[result][count] = entry;
            paths->f24[result][count] = begin;
            paths->f28[result][count] = end;
            count++;
            state = trace->previous[state];
            last = !trace->previous[state];
        }
        paths->lengths[result] = count;
        if (any && paths->f36[result] < 23000) {
            int k;

            for (k = 0; paths->lengths[0] > k; k++) {
                if (!hits[k] && !done[k]) {
                    stats[k].offset = paths->f36[result] - bestScore;
                    done[k] = 1;
                }
                hits[k] = 0;
            }
        }
        if (count) {
            int k;

            for (k = 0; k < result; k++) {
                if (paths->lengths[k] == count &&
                    !StarRec_PAL_memcmp(paths->f8[k], paths->f8[result], count * sizeof(int))) {
                    result--;
                    nsegments = paths->f4448;
                    break;
                }
            }
            if (paths->f36[k] < 12288) {
                paths->f4448 = nsegments;
                lastScore = paths->f36[result];
                paths->f40[result] = paths->f36[result] + offset + 3144;
                if (!any) {
                    any = 1;
                    bestScore = paths->f36[result];
                }
                result++;
            } else {
                nsegments = paths->f4448;
            }
        }
    }
    paths->count = result;
    if (result > 0) {
        for (i = 0; paths->lengths[0] > i; i++) {
            if (!done[i])
                stats[i].offset = lastScore - bestScore;
            if (phon->f52)
                paths->f44[i] = Confidence_Compute(phon->f52, &stats[i], nstates);
            if (phon->f60)
                paths->f844[i] = Confidence_Compute(phon->f60, &stats[i], nstates);
        }
        if (phon->f56) {
            for (i = paths->lengths[0]; paths->f4448 > i; i++)
                paths->f44[i] = Confidence_Compute(phon->f56, &stats[i], nstates);
        }
    }
    if (!error) {
        int npaths = 0;
        int expanded = 0;
        int limit = phon->f4584;
        int lastRow = 0;
        int *counts = internStarRec_PAL_calloc(nstates, sizeof(int));
        struct SrecNode *list = phon->lexicon->net->nodes;
        struct bitarray **sets = 0;
        int *sizes = 0;
        struct bitarray *members = 0;
        int capacity = 0;
        int nsets = 0;
        int *starts;
        int *cursor;
        int nrows;
        int value;
        int *current;
        int *previous;
        int previousLink;
        int sum;
        int k;

        segment = 0;
        starts = internStarRec_PAL_calloc(nstates, sizeof(int));
        cursor = starts;
        nrows = paths->count;
        current = internStarRec_PAL_calloc(total, sizeof(int));
        previous = internStarRec_PAL_calloc(total, sizeof(int));
        if (!counts || !starts || !current || !previous)
            error = 50448;
        for (i = 0; i < nrows && !error; i++) {
            previousLink = 0;
            if (limit && npaths >= limit)
                break;
            if (paths->lengths[i] <= 0)
                continue;
            if (*paths->f8[i] == -1)
                break;
            StarRec_PAL_memset(current, 0, total * sizeof(int));
            *current = 1;
            for (k = 0; paths->lengths[i] > k; k++) {
                StarRec_PAL_memcpy(previous, current, total * sizeof(int));
                StarRec_PAL_memset(current, 0, total * sizeof(int));
                value = paths->f8[i][k];
                if (value < -1) {
                    int member;
                    int size;
                    int bit;
                    struct SrecNodeSet *set;
                    struct bitarray *bits;

                    set = &phon->buffer->sets[-value - 2];
                    bits = 0;
                    expanded = 1;
                    size = set->bits->size;
                    if (capacity <= nsets) {
                        int need;
                        struct bitarray **grownSets;
                        int *grownSizes;

                        need = capacity + 10;
                        grownSets = internStarRec_PAL_realloc(sets, need * sizeof(struct bitarray *));
                        grownSizes = internStarRec_PAL_realloc(sizes, need * sizeof(int));
                        if (grownSets)
                            sets = grownSets;
                        if (grownSizes)
                            sizes = grownSizes;
                        if (grownSets && grownSizes)
                            capacity = need;
                        else
                            error = 50448;
                    }
                    if (!error) {
                        bits = bitarray_new(set->bits->size);
                        if (bits)
                            sets[nsets++] = bits;
                        else
                            error = 50448;
                    }
                    bit = 0;
                    member = set->first;
                    while (set->bits->size > bit && !error) {
                        if (bitarray_tst(set->bits, bit)) {
                            if (previousLink > -1) {
                                int phone;
                                int phoneF4;

                                if (!previousLink) {
                                    phone = previousLink;
                                    phoneF4 = -1;
                                }
                                if (previousLink > 1) {
                                    phone = list[previousLink - 2].phone;
                                    phoneF4 = list[previousLink - 2].f4;
                                }
                                if (Srec_HasTriple(phon, list[member].phone, phone, list[member].f4, phoneF4)) {
                                    bitarray_set(bits, bit);
                                    current[bit] = *previous;
                                }
                            } else if (previousLink < -1) {
                                int otherBit;
                                int other;
                                struct SrecNodeSet *otherSet;

                                otherSet = &phon->buffer->sets[-previousLink - 2];
                                otherBit = 0;
                                other = otherSet->first;
                                while (members->size > otherBit) {
                                    if (bitarray_tst(members, otherBit) &&
                                        Srec_HasTriple(phon, list[member].phone, list[other].phone, list[member].f4,
                                                       list[other].f4)) {
                                        if (!bitarray_tst(bits, bit))
                                            bitarray_set(bits, bit);
                                        current[bit] = current[bit] + previous[otherBit];
                                    }
                                    otherBit++;
                                    other = list[other].next;
                                }
                            }
                        }
                        bit++;
                        member = list[member].next;
                    }
                    sizes[nsets - 1] = size;
                    members = bits;
                    previousLink = value;
                } else if (value > -1) {
                    int phone = value;
                    int phoneId;
                    int phoneClass;
                    int j;

                    if (value > 1)
                        phone = phon->lexicon->net->nodes[value - 2].phone;
                    phoneId = phon->models->models[phone].id;
                    phoneClass = phoneId >= 0 ? phon->lexicon->classes[phoneId] : 4;
                    if (phoneClass > 1)
                        previousLink = value;
                    for (j = 0; j < total; j++)
                        *current = *current + previous[j];
                }
            }
            sum = 0;
            {
                int j;

                for (j = 0; j < total; j++)
                    sum += current[j];
            }
            if (!error &&
                (!sum || (phon->frames.f36 && paths->lengths[i] == k && !previousLink && i > 0))) {
                int j;
                int set;

                for (set = nsets - 1; set >= segment; set--)
                    bitarray_free(sets[set]);
                nsets = segment;
                for (j = i; nrows - 1 > j; j++) {
                    for (k = 0; paths->lengths[j + 1] > k; k++) {
                        paths->f8[j][k] = paths->f8[j + 1][k];
                        paths->f24[j][k] = paths->f24[j + 1][k];
                        paths->f28[j][k] = paths->f28[j + 1][k];
                        paths->f32[j][k] = paths->f32[j + 1][k];
                        paths->f4444[j][k] = paths->f4444[j + 1][k];
                    }
                    while (paths->lengths[j] > k) {
                        paths->f8[j][k] = -1;
                        k++;
                    }
                    paths->lengths[j] = paths->lengths[j + 1];
                    paths->f36[j] = paths->f36[j + 1];
                    paths->f40[j] = paths->f40[j + 1];
                }
                nrows--;
                i--;
            } else if (!error) {
                *cursor++ = nsets;
                counts[i] = sum;
                segment = nsets;
                npaths += sum;
            }
        }
        internStarRec_PAL_free(current);
        current = 0;
        internStarRec_PAL_free(previous);
        previous = 0;
        lastRow = i - 1;
        if (limit > 0 && npaths > limit) {
            int used = 0;

            npaths = limit;
            for (i = 0; i < nrows; i++) {
                if (counts[i] + used > limit) {
                    if (limit > used) {
                        counts[i] = limit - used;
                        lastRow = i;
                    } else {
                        counts[i] = 0;
                    }
                }
                used += counts[i];
            }
        }
        if (expanded && !error) {
            if (phon->nlists < npaths) {
                int failed = 0;
                int need = npaths;
                void *grown;
                int j;

                grown = internStarRec_PAL_realloc(phon->paths.lengths, need * sizeof(int *));
                if (grown)
                    phon->paths.lengths = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f8, need * sizeof(int *));
                if (grown)
                    phon->paths.f8 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f12, need * sizeof(int *));
                if (grown)
                    phon->paths.f12 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f16, need * sizeof(int *));
                if (grown)
                    phon->paths.f16 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f20, need * sizeof(int *));
                if (grown)
                    phon->paths.f20 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f24, need * sizeof(int *));
                if (grown)
                    phon->paths.f24 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f28, need * sizeof(int *));
                if (grown)
                    phon->paths.f28 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f32, need * sizeof(int *));
                if (grown)
                    phon->paths.f32 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f4444, need * sizeof(int *));
                if (grown)
                    phon->paths.f4444 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f36, need * sizeof(int *));
                if (grown)
                    phon->paths.f36 = grown;
                else
                    failed = 1;
                grown = internStarRec_PAL_realloc(phon->paths.f40, need * sizeof(int *));
                if (grown)
                    phon->paths.f40 = grown;
                else
                    failed = 1;
                if (!failed) {
                    for (j = phon->nlists; j < npaths && !failed; j++) {
                        phon->paths.f8[j] = internStarRec_PAL_calloc(100, sizeof(int));
                        phon->paths.f12[j] = internStarRec_PAL_calloc(100, sizeof(int));
                        phon->paths.f16[j] = internStarRec_PAL_calloc(100, sizeof(int));
                        phon->paths.f20[j] = internStarRec_PAL_calloc(100, sizeof(int));
                        phon->paths.f24[j] = internStarRec_PAL_calloc(100, sizeof(int));
                        phon->paths.f28[j] = internStarRec_PAL_calloc(100, sizeof(int));
                        phon->paths.f32[j] = internStarRec_PAL_calloc(100, sizeof(int));
                        phon->paths.f4444[j] = internStarRec_PAL_calloc(100, sizeof(int));
                        if (!phon->paths.f8[j] || !phon->paths.f12[j] || !phon->paths.f16[j] || !phon->paths.f20[j] || !phon->paths.f24[j] || !phon->paths.f28[j] || !phon->paths.f32[j] || !phon->paths.f4444[j]) {
                            failed = 1;
                            npaths = j + 1;
                        }
                    }
                    phon->nlists = npaths;
                }
                if (failed)
                    error = 50448;
            }
            if (!limit || npaths < limit)
                phon->paths.count = npaths;
            else
                phon->paths.count = limit;
            npaths--;
            for (i = lastRow; i >= 0 && !error; i--) {
                int start;
                int j;

                if (!i)
                    start = 0;
                else
                    start = starts[i - 1];
                if (paths->lengths[i] > 0) {
                    Srec_ExpandPaths(phon, i, npaths, counts[i], start, sets, sizes);
                    npaths = npaths - counts[i];
                } else {
                    for (j = 0; paths->f8[i][j] != -1; j++)
                        paths->f8[i][j] = -1;
                }
            }
        } else if (!error) {
            for (i = npaths; phon->nlists > i; i++) {
                int j;

                for (j = 0; paths->lengths[i] > j; j++)
                    paths->f8[i][j] = -1;
                paths->lengths[i] = 0;
            }
            paths->count = npaths;
        }
        for (npaths = 0; phon->buffer->last >= npaths; npaths++)
            bitarray_free(phon->buffer->blocks[npaths].bits);
        phon->buffer->last = -1;
        phon->buffer->count = 0;
        for (npaths = 0; npaths < nsets; npaths++)
            bitarray_free(sets[npaths]);
        internStarRec_PAL_free(sets);
        internStarRec_PAL_free(sizes);
        internStarRec_PAL_free(counts);
        internStarRec_PAL_free(starts);
        if (!error) {
            for (npaths = 0; paths->count > npaths; npaths++) {
                for (i = 0; paths->lengths[npaths] > i; i++) {
                    int pathRule;
                    int pathId;
                    int pathF4;
                    int pathCode;

                    Srec_151(phon, paths->f8[npaths][i], &pathRule, &pathId, &pathCode, &pathF4);
                    paths->f12[npaths][i] = pathId;
                    paths->f16[npaths][i] = pathCode;
                    paths->f20[npaths][i] = pathF4;
                }
            }
        }
    }
    return error;
}
