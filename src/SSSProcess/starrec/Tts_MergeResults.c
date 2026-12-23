/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct TtsSearch {
    int f0[23];
    int *keys;
    int *names;
    int *order;
    int f104[5];
    int maxResults;
};

void Tts_Sort(int *keys, int *order, int from, int to) __asm__("FUN_080d987c");
void Tts_MergeResults(struct TtsSearch *search, const int *groups, const int *names, int *index, int *scores, int *count,
                      int *limit) __asm__("FUN_080d999c");

void Tts_MergeResults(struct TtsSearch *search, const int *groups, const int *names, int *index, int *scores, int *count,
                      int *limit)
{
    int *keys = search->keys;
    int *sorted = search->names;
    int *order = search->order;
    int i;
    int j;
    int k;
    int best;

    for (i = 0; i < *count; i++) {
        keys[i] = groups[index[i]];
        order[i] = i;
    }
    Tts_Sort(keys, order, 0, *count - 1);
    for (i = 0; i < *count; i++)
        sorted[i] = names[index[order[i]]];
    i = 0;
    while (i < *count) {
        j = i;
        j++;
        while (j < *count && keys[i] == keys[j])
            j++;
        if (i + 1 < j) {
            best = i;
            Tts_Sort(sorted, order, i, j - 1);
            for (k = i + 1; k < j; k++) {
                if (names[index[order[k - 1]]] != names[index[order[k]]]) {
                    best = k;
                } else if (scores[order[k]] < scores[order[best]]) {
                    scores[order[best]] = 30000;
                    best = k;
                } else {
                    scores[order[k]] = 30000;
                }
            }
        }
        i = j;
    }
    Tts_Sort(scores, index, 0, *count - 1);
    i = 0;
    while (i < *count && i < search->maxResults && scores[i] < 30000)
        i++;
    *count = i;
    *limit = i < search->maxResults ? 30000 : scores[search->maxResults - 1];
}
