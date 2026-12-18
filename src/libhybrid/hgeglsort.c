#include "hgegli.h"

extern int hgeglConfigBefore(EGLConfig a, EGLConfig b, const int *wanted, HGEGLState *s);

void hgeglConfigSort(EGLConfig *list, int count, const int *wanted, HGEGLState *s)
{
    int i;
    int j;

    for (i = 1; i < count; i++) {
        j = i;
        while (--j >= 0 && hgeglConfigBefore(list[j], list[j + 1], wanted, s)) {
            EGLConfig t = list[j];

            list[j] = list[j + 1];
            list[j + 1] = t;
        }
    }
}
