/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Dun {
    void *owner;
    void *info;
    char name[64];
    void *strArray;
    const char *codecName;
    void *codecMgr;
    char pad54[0x140];
};

int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int Dun_DeInit(struct Dun **pp) __asm__("FUN_0815ef2c");

extern const char msg_strArrayDeInit[] __asm__("s_08351204");

int Dun_DeInit(struct Dun **pp)
{
    int ret = 0;
    struct Dun *m;

    if (pp == 0 || (m = *pp) == 0)
        ret = 1;
    else {
        if (m->strArray != 0 && GCFStrArray_DeInit(&m->strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_strArrayDeInit);
        }
        internStarRec_PAL_free(m);
    }
    return ret;
}
