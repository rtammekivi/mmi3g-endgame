/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk {
    char pad0[28];
    int f28;
    void *cb;
    void *arg;
    void *thread;
    unsigned char f44;
    char pad45[39];
    int f84;
    char pad88[0x17c - 88];
    int f17c;
    int f180;
    unsigned short f184;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");

extern const char s_threadName[] __asm__("s_082a5c98");

int dsdk_Create(struct dsdk **pp, void *cb, void *arg, int prio) __asm__("FUN_0809050c");

int dsdk_Create(struct dsdk **pp, void *cb, void *arg, int prio)
{
    int ret;

    if (pp == 0 || cb == 0)
        return 2;
    if (*pp != 0)
        return 2;
    *pp = internStarRec_PAL_malloc(sizeof(struct dsdk));
    if (*pp == 0)
        ret = 0;
    else {
        (*pp)->f28 = 0;
        (*pp)->cb = cb;
        (*pp)->arg = arg;
        (*pp)->thread = 0;
        (*pp)->f44 = 0;
        (*pp)->f184 = 0;
        (*pp)->f84 = 0;
        (*pp)->f17c = 0;
        (*pp)->f180 = 0;
        ret = StarRec_PAL_ThreadInit(&(*pp)->thread, s_threadName, prio) == 0;
    }
    return ret;
}
