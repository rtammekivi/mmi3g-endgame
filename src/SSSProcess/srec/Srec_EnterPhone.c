/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_realloc(void *data, unsigned int size);
int bitarray_tst(struct bitarray *bits, unsigned int index);
void bitarray_clearall(struct bitarray *bits);
int Srec_130(int link, struct SrecPhon *phon) __asm__("FUN_080c1610");
void Srec_131(struct SrecPhon *phon, int index, int score) __asm__("FUN_080c16c4");
int Srec_132(struct SrecPhon *phon, int node, struct SrecBlock *block) __asm__("FUN_080c18cc");
int Srec_GetTripleScore(struct SrecModels *models, int phone, int next, int class, int nextClass, int f4,
                        int nextF4) __asm__("FUN_0810dc48");
void Srec_EnterPhone(struct SrecPhon *phon, int score, int path, struct SrecNode *nodes,
                     int node) __asm__("FUN_080c1a8c");

extern int srec_wordClass __asm__("d_08161788");

void Srec_EnterPhone(struct SrecPhon *phon, int score, int path, struct SrecNode *nodes, int node)
{
    int insert;
    int delta;
    int limit;
    int base;
    int end;
    int class;
    int id;
    int beam;
    struct SrecModel *model;
    unsigned char *classes;
    int *scores;
    int *bestScores;
    int *links;
    int *bestLinks;
    int *previous;
    int *bestPaths;
    int nstates;
    int k;
    int bestLink;
    int bestPath;
    int bestClass;
    int link;
    int linkPath;
    int linkClass;
    int f4;
    int nextF4;
    int pos;
    int phone;
    int phoneClass;
    int nextPhone;
    int nextClass;
    int found;
    int first = node;
    struct SrecNode current = nodes[node];
    int result = current.phone;
    int sibling;
    int next;
    int bit;
    int index;
    struct bitarray *bits;
    struct SrecBlock **blocks = &phon->buffer->blocks;
    int *nblocks = &phon->buffer->count;
    int *values = phon->buffer->scores;
    int *nvalues = &phon->buffer->nscores;
    int *maxValues = &phon->buffer->maxScores;
    int j;
    int i;
    int triple;
    int a;
    int b;
    int member;
    int several = 0;
    int any = 0;
    int mode = 0;

    *nvalues = 0;
    nextF4 = nodes[node].f4;
    nstates = phon->nstates;
    classes = phon->lexicon->classes;
    model = phon->models->models;
    id = model[result].id;
    class = classes[id];
    end = path / nstates;
    if (class < 0 || class > 12)
        beam = 10;
    else
        beam = phon->beams[class];
    if (phon->frames.frame - end < beam)
        return;
    scores = phon->trace.f0;
    delta = score - scores[path];
    scores = phon->trace.f0;
    links = phon->trace.links;
    previous = phon->trace.previous;
    bestScores = phon->history.f0;
    bestLinks = phon->history.f4;
    bestPaths = phon->history.f8;
    end = end * nstates + nstates;
    for (; path < end; path++) {
        pos = path;
        score = scores[pos] + delta;
        phone = links[pos];
        if (phone < 0) {
            found = Srec_130(phone, phon);
            phone = nodes[found].phone;
            f4 = nodes[found].f4;
        } else if (phone > 1) {
            found = phone;
            phone = nodes[found - 2].phone;
            f4 = nodes[found - 2].f4;
        } else {
            f4 = nodes[phone].f4;
        }
        id = model[phone].id;
        phoneClass = id >= 0 ? classes[id] : 4;
        while (phoneClass <= 1 && phone > 1) {
            nextPhone = phone;
            nextClass = phoneClass;
            pos = previous[pos];
            phone = links[pos];
            if (phone < 0) {
                found = Srec_130(phone, phon);
                phone = nodes[found].phone;
                f4 = nodes[found].f4;
            } else if (phone > 1) {
                found = phone;
                phone = nodes[found - 2].phone;
                f4 = nodes[found - 2].f4;
            } else {
                f4 = nodes[phone].f4;
            }
            id = model[phone].id;
            phoneClass = id >= 0 ? classes[id] : 4;
            score += Srec_GetTripleScore(phon->models, phone, nextPhone, phoneClass, nextClass, f4, nextF4);
        }
        if (!phone)
            return;
        base = score;
        limit = bestScores[nstates - 1] - score;
        bit = 0;
        index = -1;
        a = phone;
        phone = links[pos];
        next = first;
        nextF4 = nodes[next].f4;
        if (nodes[next].next >= 0)
            several = 1;
        mode = 0;
        any = 0;
        while (next >= 0) {
            sibling = nodes[next].phone;
            nextF4 = nodes[next].f4;
            next = nodes[next].next;
            id = model[sibling].id;
            class = id >= 0 ? classes[id] : 4;
            index++;
            if (phone < 0) {
                struct SrecNodeSet *sets = phon->buffer->sets;
                int count = 0;

                *nvalues = 0;
                bit = 0;
                member = sets[-phone - 1].first;
                bits = sets[-phone - 1].bits;
                while (member >= 0 && count++ < bits->size) {
                    if (!bitarray_tst(bits, bit)) {
                        bit++;
                        member = nodes[member].next;
                    } else {
                        bit++;
                        b = nodes[member].phone;
                        f4 = nodes[member].f4;
                        member = nodes[member].next;
                        id = model[b].id;
                        phoneClass = b >= 0 ? classes[id] : 4;
                        triple = Srec_GetTripleScore(phon->models, b, sibling, phoneClass, class, f4, nextF4);
                        if (triple <= limit) {
                            j = 0;
                            while (*nvalues > j) {
                                if (values[j] == triple) {
                                    j = -1;
                                    break;
                                }
                                j++;
                            }
                            if (j >= 0) {
                                if (*nvalues >= *maxValues) {
                                    values = phon->buffer->scores =
                                        internStarRec_PAL_realloc(values, (*maxValues + 100) * sizeof(int));
                                    *maxValues = *maxValues + 100;
                                }
                                values[(*nvalues)++] = triple;
                                any = 1;
                                mode = 1;
                            }
                        }
                    }
                }
                if (any) {
                    if (*nvalues > 1) {
                        several = 1;
                        for (j = 0; *nvalues > j; j++)
                            Srec_131(phon, index, values[j]);
                    } else if (*nvalues == 1) {
                        if (several) {
                            Srec_131(phon, index, *values);
                        } else {
                            base += *values;
                            mode = 2;
                        }
                    }
                }
            } else {
                if (several) {
                    triple = Srec_GetTripleScore(phon->models, a, sibling, phoneClass, class, f4, nextF4);
                    if (triple > limit)
                        continue;
                    Srec_131(phon, index, triple);
                    mode = 1;
                } else {
                    base += Srec_GetTripleScore(phon->models, a, sibling, phoneClass, class, f4, nextF4);
                    mode = 2;
                }
            }
        }
        if (!mode)
            continue;
        for (i = 0; *nblocks >= i; i++) {
            score = base;
            insert = nstates - 1;
            if (mode == 2) {
                score = base;
                result = result;
            } else {
                if (*nblocks == i)
                    continue;
                score += (*blocks)[i].score;
                if (phon->history.f0[insert] <= score)
                    continue;
                if ((*blocks)[i].f8 > 1) {
                    result = Srec_132(phon, first, &(*blocks)[i]);
                    class = result > 1 ? classes[model[result].id] : 4;
                } else {
                    int entry = first;
                    int n = 0;

                    while (!bitarray_tst((*blocks)[i].bits, n)) {
                        entry = nodes[entry].next;
                        n++;
                        if ((*blocks)[i].size < n)
                            break;
                    }
                    node = entry;
                    result = nodes[entry].phone;
                    class = classes[model[result].id];
                }
            }
            for (k = insert; k >= 0; k--) {
                int nlink = 0;
                int nbest = 0;

                bestLink = bestLinks[k];
                b = bestLink;
                if (b < 0) {
                    found = Srec_130(bestLink, phon);
                    b = nodes[found].phone;
                } else if (b > 1) {
                    b = nodes[b - 2].phone;
                }
                if (!bestLink)
                    continue;
                bestPath = bestPaths[k];
                bestClass = b > 1 ? classes[model[b].id] : 4;
                if ((class == 1) ^ (bestClass == 1))
                    continue;
                while (bestClass == 1) {
                    bestLink = links[bestPath];
                    b = bestLink;
                    if (b < 0) {
                        found = Srec_130(bestLink, phon);
                        b = nodes[found].phone;
                    } else if (b > 1) {
                        b = nodes[b - 2].phone;
                    }
                    bestPath = previous[bestPath];
                    bestClass = b > 1 ? classes[model[b].id] : 4;
                    nbest++;
                }
                linkPath = path;
                link = node;
                linkClass = class;
                while (linkClass == 1) {
                    nlink++;
                    link = links[linkPath];
                    a = link;
                    if (a < 0) {
                        found = Srec_130(link, phon);
                        a = nodes[found].phone;
                    } else if (a > 1) {
                        a = nodes[a - 2].phone;
                    }
                    linkPath = previous[linkPath];
                    linkClass = a > 1 ? classes[model[a].id] : 4;
                }
                if (nlink != nbest)
                    continue;
                if (link != bestLink) {
                    int single = srec_wordClass == 1;

                    if (single)
                        continue;
                    if (linkClass != 2 || bestClass != 2)
                        continue;
                    a = link;
                    if (a < 0) {
                        found = Srec_130(link, phon);
                        a = nodes[found].phone;
                    } else if (a > 1) {
                        a = nodes[a - 2].phone;
                    }
                    b = bestLink;
                    if (b < 0) {
                        found = Srec_130(bestLink, phon);
                        b = nodes[found].phone;
                    } else if (b > 1) {
                        b = nodes[b - 2].phone;
                    }
                    if (model[a].f4 != model[b].f4)
                        continue;
                }
                do {
                    if (linkPath == bestPath) {
                        insert = k;
                        k = -1;
                        break;
                    }
                    do {
                        link = links[linkPath];
                        a = link;
                        if (a < 0) {
                            found = Srec_130(link, phon);
                            a = nodes[found].phone;
                        } else if (a > 1) {
                            a = nodes[a - 2].phone;
                        }
                        linkPath = previous[linkPath];
                    } while (a > 1 && classes[model[a].id] <= srec_wordClass);
                    do {
                        bestLink = links[bestPath];
                        b = bestLink;
                        if (b < 0) {
                            found = Srec_130(bestLink, phon);
                            b = nodes[found].phone;
                        } else if (b > 1) {
                            b = nodes[b - 2].phone;
                        }
                        bestPath = previous[bestPath];
                    } while (b > 1 && classes[model[b].id] <= srec_wordClass);
                } while (link == bestLink);
            }
            if (bestScores[insert] > score) {
                for (k = insert - 1; k >= 0; k--) {
                    if (bestScores[k] <= score)
                        break;
                    bestScores[k + 1] = bestScores[k];
                    bestPaths[k + 1] = bestPaths[k];
                    bestLinks[k + 1] = bestLinks[k];
                }
                k++;
                bestScores[k] = score;
                bestPaths[k] = path;
                if (result < 0)
                    bestLinks[k] = result;
                else
                    bestLinks[k] = node + 2;
            }
        }
        if (*nblocks) {
            for (i = 0; phon->buffer->last >= i; i++) {
                bitarray_clearall((*blocks)[i].bits);
                (*blocks)[i].f8 = 0;
                (*blocks)[i].size = 0;
                (*blocks)[i].score = 0;
            }
            *nblocks = 0;
        }
        *nvalues = 0;
    }
}
