/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsPropObj {
    char pad0[8];
    unsigned int fI : 1;
    unsigned int fO : 1;
    unsigned int fStar : 1;
    unsigned int fN : 1;
    unsigned int fA : 1;
    unsigned int fF : 1;
    char pad0c[0x407c - 0x0c];
    int p407c;
    int p4080;
    int p4084[7];
    int p40a0;
    int p40a4;
    int p40a8;
    int p40ac;
    int p40b0;
    int p40b4;
    int p40b8;
    int p40bc;
    char p40c0[52];
    int p40f4;
    char pad40f8[8];
    int p4100;
    int p4104;
};

struct SmsProp {
    unsigned int id;
    union {
        int i;
        short s;
        char *p;
    } v;
    char pad8[48];
    int len;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

void Sms_GetProperty(struct SmsPropObj *obj, unsigned int id, struct SmsProp *prop) __asm__("FUN_0815abf8");

void Sms_GetProperty(struct SmsPropObj *obj, unsigned int id, struct SmsProp *prop)
{
    unsigned int idx = obj->p4080 - 1;

    StarRec_PAL_memset(prop, 0, sizeof(*prop));
    prop->id = id;
    switch (id) {
    case 1:
        prop->v.i = obj->fA;
        break;
    case 24:
        prop->v.s = obj->p4080;
        break;
    case 2:
        prop->v.i = obj->p40a0;
        break;
    case 25:
        if (idx > 6)
            prop->v.i = 10;
        else
            prop->v.i = obj->p4084[idx];
        break;
    case 6:
        prop->v.i = obj->fStar;
        break;
    case 7:
        prop->v.i = obj->p40a4;
        break;
    case 8:
        prop->v.i = obj->fN;
        break;
    case 10:
        prop->v.p = obj->p40c0;
        prop->len = 52;
        break;
    case 11:
        prop->v.i = obj->p40a8;
        break;
    case 12:
        prop->v.i = obj->p40bc;
        break;
    case 14:
        prop->v.i = obj->p40ac;
        break;
    case 15:
        prop->v.i = obj->p40b0;
        break;
    case 17:
        prop->v.i = obj->p40b4;
        break;
    case 18:
        prop->v.i = obj->p40b8;
        break;
    case 23:
        prop->v.i = obj->p40f4;
        break;
    case 5:
        prop->v.i = obj->p407c;
        break;
    case 27:
        prop->v.i = obj->p4100;
        break;
    case 28:
        prop->v.i = obj->p4104;
        break;
    default:
        prop->id = 33;
        break;
    }
}
