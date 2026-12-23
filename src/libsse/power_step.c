#include "sse.h"

typedef struct {
    char pad0[48];
    int count;
    char pad1[236];
    Complex **rows;
    char pad2[40];
    float *power;
    char pad3[44];
    struct {
        char pad0[52];
        int cur;
    } ring;
    int pos;
    char pad4[4];
    int n;
    char pad5[84];
    float *inverse;
} Filter;

extern void power_update(const Complex *const src, Complex *const *const rows, float *const power, float *const inverse,
    int *pos, const int cur, const int n, const int count, const int invert);

void power_step(Filter *const o, const Complex *const src)
{
    float *const inverse = o->inverse;
    Complex **const rows = o->rows;
    float *const power = o->power;

    power_update(src, rows, power, inverse, &o->pos, o->ring.cur, o->n, o->count, 0);
    if (++o->ring.cur == o->count)
        o->ring.cur = 0;
}
