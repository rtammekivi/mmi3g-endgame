#include "cc.h"

int StarRec_CC_GetControlValue(CC *h, int id, int *value)
{
    int *out = value;

    switch (id) {
    case 1:
        *out = h->w44;
        break;
    case 2:
        *value = h->w8;
        break;
    case 3:
        *out = h->s.w12;
        break;
    case 4:
        *out = h->s.w16;
        break;
    case 5:
        *out = h->s.w20;
        break;
    case 6:
        *out = h->s.w24;
        break;
    case 7:
        *out = h->s.w28;
        break;
    case 8:
        *out = h->s.w32;
        break;
    default:
        return 2;
    }
    return 0;
}
