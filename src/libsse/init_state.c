typedef struct {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    short f24;
    short f26;
    short f28[4];
} State;

void init_state(State *o, short a, short b, short c, int d, int e)
{
    int i;

    o->f24 = a;
    o->f26 = b;
    o->f8 = c;
    o->f4 = d;
    o->f0 = 0;
    o->f16 = e;
    o->f12 = 0;
    o->f20 = 0;
    for (i = 0; i < 4; i++)
        o->f28[i] = 0;
}
