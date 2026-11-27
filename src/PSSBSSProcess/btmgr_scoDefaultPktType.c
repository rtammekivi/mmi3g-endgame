/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct btmgr_scoEvent {
    char pad0;
    unsigned char status;
    char pad2[0x10 - 2];
    void *sco;
    unsigned char f14;
};

int bt_scoSetPktType(void *s, unsigned short pktType) __asm__("FUN_081f278c");

int btmgr_scoDefaultPktType(struct btmgr_scoEvent *e) __asm__("FUN_082012ac");

int btmgr_scoDefaultPktType(struct btmgr_scoEvent *e)
{
    if (e->status == 0 && e->f14 == 0)
        bt_scoSetPktType(e->sco, 0xc0);
}
