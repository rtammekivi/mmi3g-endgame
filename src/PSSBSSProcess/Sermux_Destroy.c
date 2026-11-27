/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxChan;

struct SermuxLink {
    void *mux;
};

struct Sermux {
    void *owner;
    struct SermuxChan *chan[5];
    char pad18[0xf4 - 0x18];
    struct SermuxLink link;
};

void SermuxChan_Destroy(struct SermuxChan **pc) __asm__("FUN_0815d82c");
void SermuxLink_Destroy(struct SermuxLink *l) __asm__("FUN_0815da54");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void Sermux_Destroy(struct Sermux **pm) __asm__("FUN_0815e494");

void Sermux_Destroy(struct Sermux **pm)
{
    struct Sermux *m = *pm;
    unsigned int i;

    for (i = 1; i <= 4; i++) {
        if (m->chan[i] != 0)
            SermuxChan_Destroy(&m->chan[i]);
    }
    SermuxLink_Destroy(&m->link);
    internStarRec_PAL_free(*pm);
    *pm = 0;
}
