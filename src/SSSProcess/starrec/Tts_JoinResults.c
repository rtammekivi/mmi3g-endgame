/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct TtsSearch {
    int f0[23];
    int *keys;
    int *names;
    int *order;
    int f104[4];
    char *used;
    int f124;
    int maxResults;
};

struct TtsPair {
    int key;
    int group;
};

void Tts_MergeResults(struct TtsSearch *search, const int *groups, const int *names, int *index, int *scores, int *count,
                      int *limit) __asm__("FUN_080d999c");
void Tts_JoinResults(struct TtsSearch *search, int *count, int numPairs, const struct TtsPair *pairs,
                     const unsigned short *pairCosts, int *groups, int *names, int *scores, int *index,
                     const unsigned short *groupCosts, const unsigned short *nameCosts, int *limit)
    __asm__("FUN_080d9b3c");

void Tts_JoinResults(struct TtsSearch *search, int *count, int numPairs, const struct TtsPair *pairs,
                     const unsigned short *pairCosts, int *groups, int *names, int *scores, int *index,
                     const unsigned short *groupCosts, const unsigned short *nameCosts, int *limit)
{
    int i;
    int lo;
    int hi;
    int mid;
    int group;
    int name;
    int cost;
    int score;

    if (numPairs == 0)
        return;
    for (i = 0; i < search->maxResults; i++)
        search->used[i] = 1;
    for (i = 0; i < *count; i++)
        search->used[index[i]] = 0;
    for (i = 0; i < *count; i++) {
        if (search->used[index[i]] == 0) {
            hi = numPairs - 1;
            lo = 0;
            group = groups[index[i]];
            search->used[index[i]] = 1;
            while (lo != hi) {
                mid = (lo + hi) >> 1;
                if (pairs[mid].key < group)
                    lo = mid + 1;
                else
                    hi = mid;
            }
            if (group == pairs[lo].key) {
                name = names[index[i]];
                cost = nameCosts[name];
                scores[i] += pairCosts[lo] - groupCosts[group];
                for (; lo < numPairs && group == pairs[lo].key; lo++) {
                    score = groupCosts[pairs[lo].group] + cost;
                    if (score < *limit) {
                        groups[index[*count]] = pairs[lo].group;
                        names[index[*count]] = name;
                        scores[*count] = score;
                        search->used[index[*count]] = 1;
                        (*count)++;
                        if (*count == search->maxResults) {
                            Tts_MergeResults(search, groups, names, index, scores, count, limit);
                            i = -1;
                        }
                    }
                }
            }
        }
    }
    Tts_MergeResults(search, groups, names, index, scores, count, limit);
}
