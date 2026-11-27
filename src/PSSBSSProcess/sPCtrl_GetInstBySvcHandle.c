/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Svc {
    int type;
};

struct PCtrl_Phone {
    int used;
    char name[0x40];
    char pad44[0xb8 - 0x44];
    struct PCtrl_Svc *svc;
    char padbc[0x108 - 0xbc];
    int handle;
    char pad10c[0x14c - 0x10c];
};

struct PCtrl {
    void *owner;
    char pad4[0x14 - 4];
    unsigned int nPhones;
    struct PCtrl_Phone *phones;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPCtrl_GetInstBySvcHandle(struct PCtrl *pc, int type, int handle, struct PCtrl_Phone **pp) __asm__("FUN_08140840");

extern const char msg_gibhData[] __asm__("s_0833621c");

int sPCtrl_GetInstBySvcHandle(struct PCtrl *pc, int type, int handle, struct PCtrl_Phone **pp)
{
    int err = 1;
    unsigned int i = 0;

    if (pc == 0)
        ;
    else if (pp == 0)
        CDispatcher_SendError2Router(pc->owner, msg_gibhData);
    else {
        *pp = 0;
        for (; i < pc->nPhones; i++)
            if (pc->phones[i].svc != 0 && pc->phones[i].handle == handle && pc->phones[i].svc->type == type) {
                *pp = &pc->phones[i];
                i = pc->nPhones;
                err = 0;
            }
    }
    return err;
}
