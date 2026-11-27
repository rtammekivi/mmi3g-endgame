/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxLink {
    char pad0[0x2c];
    int state;
};

void SermuxLink_Reset(struct SermuxLink *l) __asm__("FUN_0815da6c");

void SermuxLink_SetState(struct SermuxLink *l, int state) __asm__("FUN_0815ded8");

void SermuxLink_SetState(struct SermuxLink *l, int state)
{
    if (state != l->state || state == 0) {
        l->state = state;
        if (state == 0)
            SermuxLink_Reset(l);
    }
}
