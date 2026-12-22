/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int Srec_GetTripleScore(struct SrecModels *models, int phone, int next, int class, int nextClass, int f4,
                        int nextF4) __asm__("FUN_0810dc48");
void Srec_EnterSilence(struct SrecPhon *phon, int score, int path, struct SrecNode *nodes,
                       int node) __asm__("FUN_080c3188");

void Srec_EnterSilence(struct SrecPhon *phon, int score, int path, struct SrecNode *nodes, int node)
{
    int insert;
    int delta;
    int end;
    int id;
    struct SrecModel *model;
    unsigned char *classes;
    int *scores;
    int *bestScores;
    int *links;
    int *bestLinks;
    int *previous;
    int *bestPaths;
    int *groups = phon->models->groups;
    int nstates;
    int k;
    int pos;
    int phone;
    int class;
    int silence = nodes[node].phone;
    int nextPhone;
    int nextClass;
    int other;
    int otherGroup;
    int otherWord;
    int otherClass;
    int worst;
    int worstScore;
    int count;
    int max;
    int word;
    int group;

    nstates = phon->nstates;
    classes = phon->lexicon->classes;
    model = phon->models->models;
    scores = phon->trace.f0;
    delta = score - scores[path];
    links = phon->trace.links;
    previous = phon->trace.previous;
    bestScores = phon->history.f0;
    bestLinks = phon->history.f4;
    bestPaths = phon->history.f8;
    end = path / nstates * nstates + nstates;
    while (path < end) {
        pos = path;
        score = scores[pos] + delta;
        phone = links[pos];
        if (phone > 1)
            phone = nodes[phone - 2].phone;
        id = model[phone].id;
        class = id >= 0 ? classes[id] : 4;
        while (class <= 1 && phone > 1) {
            nextPhone = phone;
            nextClass = class;
            pos = previous[pos];
            phone = links[pos];
            if (phone > 1)
                phone = nodes[phone - 2].phone;
            id = model[phone].id;
            class = id >= 0 ? classes[id] : 4;
            score += Srec_GetTripleScore(phon->models, phone, nextPhone, class, nextClass, -1, -1);
        }
        if (!phone)
            return;
        score += Srec_GetTripleScore(phon->models, phone, silence, class, 10, -1, -1);
        insert = nstates - 1;
        if (bestScores[insert] > score) {
            if (groups) {
                worst = 0;
                worstScore = 0;
                count = 0;
                max = phon->f4576;
                word = model[silence].id - phon->models->firstWord;
                group = phon->models->groups[word] & 0xff00;
                for (k = insert; k >= 0; k--) {
                    other = bestLinks[k];
                    if (other > 1)
                        other = nodes[other - 2].phone;
                    id = model[other].id;
                    otherClass = id >= 0 ? classes[id] : 4;
                    if (otherClass == 10) {
                        otherWord = id - phon->models->firstWord;
                        otherGroup = phon->models->groups[otherWord] & 0xff00;
                        if (otherGroup == group) {
                            if (!count) {
                                worst = k;
                                worstScore = bestScores[k];
                            }
                            count++;
                            if (count > max) {
                                if (worstScore <= score)
                                    return;
                                insert = worst;
                                break;
                            }
                        }
                    }
                }
            } else {
                for (k = insert; k >= 0; k--) {
                    if (nodes[node].phone == nodes[bestLinks[k]].phone && bestPaths[k] == path) {
                        if (bestScores[k] <= score)
                            return;
                        insert = k;
                        break;
                    }
                }
            }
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
            bestLinks[k] = node + 2;
        }
        path++;
    }
}
