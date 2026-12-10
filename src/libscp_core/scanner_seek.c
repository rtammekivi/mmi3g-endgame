#include "scp.h"

typedef struct Scanner {
    int start;
    int pos;
    int a8;
    int end;
    int mode;
} Scanner;

int sScanner_Step(Scanner *s) __asm__("FUN_00022d7c");
int sScanner_Seek(Scanner *s, int key) __asm__("FUN_0002306c");

int sScanner_Seek(Scanner *s, int key)
{
    int n;

    if (s == NULL || s->start == 0) {
        return -2;
    }
    s->pos = s->end;
    s->mode = 8;
    n = sScanner_Step(s);
    while (n != 0) {
        if (n == key) {
            n = sScanner_Step(s);
            s->mode = n;
            return n;
        }
        s->pos += sScanner_Step(s);
        s->mode = 8;
        n = sScanner_Step(s);
    }
    return -1;
}
