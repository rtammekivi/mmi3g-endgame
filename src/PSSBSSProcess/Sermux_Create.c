/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxChan;

struct SermuxLink {
    void *mux;
};

struct Sermux {
    void *owner;
    struct SermuxChan *chan[5];
    int next;
    int version;
    char timer[0xf4 - 0x20];
    struct SermuxLink link;
    char pad[0x238 - 0xf8];
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
void SermuxTimer_Init(void *t) __asm__("FUN_0815ce28");
int SermuxLink_Init(struct SermuxLink *l, int size, struct Sermux *m) __asm__("FUN_0815d9e8");
void Sermux_Destroy(struct Sermux **pm) __asm__("FUN_0815e494");

int Sermux_Create(void *owner, struct Sermux **pm) __asm__("FUN_0815e4fc");

int Sermux_Create(void *owner, struct Sermux **pm)
{
    int ret = 5;
    struct Sermux *m;

    m = internStarRec_PAL_malloc(sizeof(struct Sermux));
    if (m != 0) {
        StarRec_PAL_memset(m, 0, sizeof(struct Sermux));
        SermuxTimer_Init(m->timer);
        ret = SermuxLink_Init(&m->link, 1000, m);
        if (ret != 0) {
            Sermux_Destroy(&m);
            *pm = 0;
        } else {
            m->version = 0;
            m->owner = owner;
            m->next = 1;
            *pm = m;
        }
    }
    return ret;
}
