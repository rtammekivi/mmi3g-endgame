typedef struct {
    char pad0[32];
    float f20;
    char pad24[8];
    float f2c;
    float f30;
    char pad34[32];
    char f54;
    char pad55[19];
    float f68;
    char pad6c[76];
    float fb8;
    char padbc[20];
    float fd0;
    char fd4;
    char padd5[3];
    int fd8;
    int fdc;
    float fe0;
    float fe4;
    float fe8[16];
    char pad128[100];
    char f18c;
} Adapt2;

extern void clamp_adapt(void *o);

int init_adapt(Adapt2 *o)
{
    int ret = 0;
    int i;

    if (o == 0)
        ret = 0x102;
    else {
        o->f54 = ret;
        o->fb8 = 0.0f;
        o->fd4 = ret;
        o->fd0 = 5000.0f;
        o->f68 = -1.0f;
        o->f20 = 2500.0f;
        o->f30 = 100.0f;
        o->f2c = 0.0f;
        o->fe0 = 16.0f;
        o->fe4 = 1.0f;
        for (i = 0; i < 16; i++)
            o->fe8[i] = 1.0f;
        o->f18c = 0;
        o->fdc = 0;
        o->fd8 = 0;
        clamp_adapt(o);
    }
    return ret;
}
