/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct MixerItem;

struct MixerSlotA {
    MixerItem *get() __asm__("FUN_0809d2f4");
};

struct MixerSlotB {
    MixerItem *get() __asm__("FUN_0809d558");
};

struct MixerTarget {
    int busy(int v) __asm__("FUN_0809b520");
    void set(int v) __asm__("FUN_0809b566");
};

struct MixerSlotC {
    MixerItem *get(int a) __asm__("FUN_0809d088");
};

class CAudioMixerSlots2 {
public:
    MixerItem *pickA(int a) __asm__("FUN_0836105c");
    MixerItem *pickB() __asm__("FUN_083610b4");
    MixerItem *pickC() __asm__("FUN_0836110c");
    MixerItem *pickD() __asm__("FUN_083611e4");
    MixerItem *pickE(int a) __asm__("FUN_0836123c");
};

struct MixerPeer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const int &a);
    virtual void v6(const int &a);
};

void mixerReset(MixerPeer *peer) __asm__("FUN_08364828");

class CAudioMixerPeer {
public:
    void resetPeer() __asm__("FUN_083623e4");
    void clearPeer() __asm__("FUN_08362c30");

private:
    char m_0[12];
    MixerPeer *m_peer;
    char m_10[16];
    int m_20;
};

struct MixerSub {
    char m_0[40];
    int m_28;
};

struct MixerGate {
    char m_0[68];
    MixerSub m_44;
    void run() __asm__("FUN_08347d34");
};

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
extern const char gateFile[] __asm__("s_094941c8");
extern const char gateText[] __asm__("s_094941dc");

class CAudioMixerGate {
public:
    void check() __asm__("FUN_08364724");

private:
    char m_0[0x27c];
    MixerGate *m_gate;
};

class CAudioMixerSlots {
public:
    MixerItem *takeA() __asm__("FUN_08361164");
    MixerItem *takeB() __asm__("FUN_083611a4");

private:
    char m_0[0x178];
    MixerTarget m_target;
    char m_pad[0x30];
    MixerSlotA m_a;
    char m_pad2[0x17];
    MixerSlotB m_b;
};

MixerItem *CAudioMixerSlots::takeA()
{
    MixerItem *item = ((MixerSlotA *)((char *)this + 0x1a8))->get();
    if (item)
        ((MixerTarget *)((char *)this + 0x178))->set(0);
    return item;
}

MixerItem *CAudioMixerSlots::takeB()
{
    MixerItem *item = ((MixerSlotB *)((char *)this + 0x1c0))->get();
    if (item)
        ((MixerTarget *)((char *)this + 0x178))->set(1);
    return item;
}

void CAudioMixerPeer::resetPeer()
{
    m_20 = 0;
    mixerReset(m_peer);
    m_peer->v5(0);
}

void CAudioMixerPeer::clearPeer()
{
    m_peer->v6(0);
}

void CAudioMixerGate::check()
{
    MixerGate *g = m_gate;
    MixerSub *sub = &g->m_44;
    if (sub->m_28 == 0)
        g->run();
    else
        hbFatal(363, gateFile, gateText);
}

MixerItem *CAudioMixerSlots2::pickA(int a)
{
    MixerItem *item = ((MixerSlotC *)((char *)this + 0x1a8))->get((unsigned char)a);
    MixerTarget *t = (MixerTarget *)((char *)this + 0x178);
    if (!t->busy(0) && item)
        t->set(0);
    return item;
}

MixerItem *CAudioMixerSlots2::pickB()
{
    MixerItem *item = ((MixerSlotA *)((char *)this + 0x1c0))->get();
    MixerTarget *t = (MixerTarget *)((char *)this + 0x178);
    if (!t->busy(0) && item)
        t->set(0);
    return item;
}

MixerItem *CAudioMixerSlots2::pickC()
{
    MixerItem *item = ((MixerSlotB *)((char *)this + 0x1c0))->get();
    MixerTarget *t = (MixerTarget *)((char *)this + 0x178);
    if (!t->busy(0) && item)
        t->set(0);
    return item;
}

MixerItem *CAudioMixerSlots2::pickD()
{
    MixerItem *item = ((MixerSlotB *)((char *)this + 0x1b0))->get();
    MixerTarget *t = (MixerTarget *)((char *)this + 0x14c);
    if (!t->busy(0) && item)
        t->set(0);
    return item;
}

MixerItem *CAudioMixerSlots2::pickE(int a)
{
    MixerItem *item = ((MixerSlotC *)((char *)this + 0x1c8))->get(a);
    MixerTarget *t = (MixerTarget *)((char *)this + 0x14c);
    if (!t->busy(1) && item)
        t->set(1);
    return item;
}
