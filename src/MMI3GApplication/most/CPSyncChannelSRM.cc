/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CPSyncChannelSRMC1Eiiiit=0x0874ad04 _ZTV16CPSyncChannelSRM=0x095e00d4 _ZN12CSyncChannelC2Eiiiii=0x090428d0 */

extern const char s_095e0124[] __asm__("d_095e0124");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CSyncChannel {
public:
    CSyncChannel(int device, int kind, int source, int sink, int width);
    ~CSyncChannel();
    virtual void v0();

private:
    int m_4[14];
};

class CPSyncChannelSRM : public CSyncChannel {
public:
    CPSyncChannelSRM(int device, int source, int sink, int width, unsigned short state);
    virtual void v0();

private:
    void setState(int state) __asm__("FUN_09042744");
    int allocate(int mode, int source, int sink, int width) __asm__("FUN_09043178");

    int m_60;
    unsigned short m_64;
};

CPSyncChannelSRM::CPSyncChannelSRM(int device, int source, int sink, int width, unsigned short state)
    : CSyncChannel(device, 0xffff, source, sink, width)
{
    m_60 = 0;
    m_64 = state;
    int invalid = state != 0x8001 && state != 0x8004;
    if (invalid)
        hbAssertFailed(38, s_095e0124);
    setState(m_64);
    m_60 = allocate(0, source, sink, width);
}
