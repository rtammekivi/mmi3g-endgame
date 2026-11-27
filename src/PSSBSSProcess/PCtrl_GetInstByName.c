/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Phone {
    int used;
    char name[0x40];
    char pad44[0x14c - 0x44];
};

struct PCtrl {
    void *owner;
    char pad4[0x14 - 4];
    unsigned int nPhones;
    struct PCtrl_Phone *phones;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int PCtrl_GetInstByName(struct PCtrl *pc, const char *name, struct PCtrl_Phone **pp) __asm__("FUN_0814029c");

extern const char msg_gibnName[] __asm__("s_08335fa4");
extern const char msg_gibnData[] __asm__("s_08335fdc");

int PCtrl_GetInstByName(struct PCtrl *pc, const char *name, struct PCtrl_Phone **pp)
{
    int err = 1;
    unsigned int i = 0;

    if (pc == 0)
        ;
    else if (name == 0)
        CDispatcher_SendError2Router(pc->owner, msg_gibnName);
    else if (pp == 0)
        CDispatcher_SendError2Router(pc->owner, msg_gibnData);
    else {
        *pp = 0;
        for (; i < pc->nPhones; i++)
            if (StarRec_PAL_strcmp(pc->phones[i].name, name) == 0) {
                *pp = &pc->phones[i];
                err = 0;
                i = pc->nPhones;
            }
    }
    return err;
}
