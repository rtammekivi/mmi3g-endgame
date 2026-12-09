typedef struct {
    short a;
    short b;
    short c;
    short d;
    float e;
    float f;
    float g;
    float h;
} Out;

typedef struct {
    char pad0[14];
    short f14;
    char pad1[4];
    short f20;
    char pad2[212 - 22];
    float f212;
    char padx[6];
    short f222;
    char pad3[2];
    short f226;
} Src;

int copy_info2(Src *s, Out *o)
{
    int ret = 0;

    if ((s == 0) | (o == 0))
        ret = 0x101;
    else {
        o->a = s->f222;
        o->b = s->f226;
        o->c = s->f14;
        o->d = s->f20;
        o->f = 6.31f;
        o->g = 6.31f;
        o->h = 6.31f;
        o->e = s->f212;
    }
    return ret;
}
