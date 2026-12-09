#include "scp.h"

typedef struct Triplet {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    struct Triplet *next;
} Triplet;

typedef struct TripletOwner {
    int a[3];
    Triplet *head;
} TripletOwner;

int sTriplet_Add(TripletOwner *o, unsigned char a, unsigned char b, unsigned char c) __asm__("FUN_00031568");

int sTriplet_Add(TripletOwner *o, unsigned char a, unsigned char b, unsigned char c)
{
    int ret = 0;
    Triplet *t;

    if (o == NULL) {
        ret = 1;
    } else {
        t = internStarRec_PAL_calloc(1, 8);
        if (t == NULL) {
            ret = 5;
        } else {
            t->a = a;
            t->b = b;
            t->c = c;
            t->next = o->head;
            o->head = t;
        }
    }
    return ret;
}
