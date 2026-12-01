#include "vgi.h"

typedef struct VGIFixed {
    int m;
    int e;
} VGIFixed;

VGIFixed vgiFixedMin(VGIFixed a, VGIFixed b)
{
    int d, s;
    if (a.e > b.e) {
        VGIFixed t = a;
        a = b;
        b = t;
    }
    d = b.e - a.e;
    s = 31;
    if (s > d)
        s = d;
    if (b.m >> s >= a.m)
        return a;
    return b;
}
