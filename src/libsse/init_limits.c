typedef struct {
    int f0;
    int f4;
    short f8;
    short fa;
} Limits;

void init_limits(Limits *p)
{
    if (p != 0) {
        p->f4 = 0;
        p->f0 = 0;
        p->f8 = -32768;
        p->fa = 32767;
    }
}
