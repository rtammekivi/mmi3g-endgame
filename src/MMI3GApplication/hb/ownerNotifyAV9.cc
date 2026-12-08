/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Inner {
    char m_0[8];
    int m_8;
};

struct Peer {
    char m_0[124];
    Inner m_124;
};

struct Owner {
    char m_0[16];
    Peer *m_16;
};

void notifyPeer(Peer *p, unsigned mask) __asm__("FUN_08469ebc");

void pre084241b8(Owner *self) __asm__("FUN_0841608c");
void notify084241b8(Owner *self) __asm__("FUN_084241b8");

void notify084241b8(Owner *self)
{
    pre084241b8(self);
    Peer *p = self->m_16;
    Inner *i = &p->m_124;
    if (i->m_8 == 2)
        notifyPeer(p, 0xc0000000);
}

void pre084241f8(Owner *self) __asm__("FUN_084163d8");
void notify084241f8(Owner *self) __asm__("FUN_084241f8");

void notify084241f8(Owner *self)
{
    pre084241f8(self);
    Peer *p = self->m_16;
    Inner *i = &p->m_124;
    if (i->m_8 == 2)
        notifyPeer(p, 0xc0000000);
}

void pre08424238(Owner *self) __asm__("FUN_08416434");
void notify08424238(Owner *self) __asm__("FUN_08424238");

void notify08424238(Owner *self)
{
    pre08424238(self);
    Peer *p = self->m_16;
    Inner *i = &p->m_124;
    if (i->m_8 == 2)
        notifyPeer(p, 0xc0000000);
}
