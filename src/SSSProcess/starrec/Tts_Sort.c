/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
void Tts_Sort(int *keys, int *order, int from, int to) __asm__("FUN_080d987c");

void Tts_Sort(int *keys, int *order, int from, int to)
{
    int j;
    int i;
    int pivot;
    int tmp;
    int first;
    int last;

    if (from >= to)
        return;
    pivot = keys[(to + from) >> 1];
    i = from;
    j = to;
    do {
        while (pivot > keys[i])
            i++;
        while (keys[j] > pivot)
            j--;
        if (i <= j) {
            tmp = keys[i];
            keys[i] = keys[j];
            keys[j] = tmp;
            tmp = order[i];
            order[i] = order[j];
            order[j] = tmp;
            i++;
            j--;
        }
    } while (i <= j);
    if (j - from > to - i) {
        first = i;
        last = to;
        to = j;
    } else {
        first = from;
        last = j;
        from = i;
    }
    Tts_Sort(keys, order, first, last);
    Tts_Sort(keys, order, from, to);
}
