/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN22CNvNetFileCloseCommandD1Ev,_ZN22CNvNetFileCloseCommandD0Ev,_ZN22CNvNetFileFlushCommandD1Ev,_ZN22CNvNetFileFlushCommandD0Ev,_ZN16INvNetFilePacketD1Ev,_ZN16INvNetFilePacketD0Ev */
/* asmtree-syms: _ZdlPv=0x08045420 */
__asm__(".set _ZTV16INvNetFilePacket, 0x082c2358 - 8");
__asm__(".set _ZTV22CNvNetFileBasicCommand, 0x082c210c - 8");
__asm__(".set _ZTV22CNvNetFileCloseCommand, 0x082c2128 - 8");
__asm__(".set _ZTV22CNvNetFileFlushCommand, 0x082c202c - 8");
__asm__(".global FUN_08284ec0\n.set FUN_08284ec0, _ZN22CNvNetFileCloseCommandD1Ev");
__asm__(".global FUN_08284ee0\n.set FUN_08284ee0, _ZN22CNvNetFileCloseCommandD0Ev");
__asm__(".global FUN_08284f20\n.set FUN_08284f20, _ZN22CNvNetFileFlushCommandD1Ev");
__asm__(".global FUN_08284f40\n.set FUN_08284f40, _ZN22CNvNetFileFlushCommandD0Ev");
__asm__(".global FUN_08284f80\n.set FUN_08284f80, _ZN16INvNetFilePacketD1Ev");
__asm__(".global FUN_08284fa0\n.set FUN_08284fa0, _ZN16INvNetFilePacketD0Ev");

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct INvBuffer;

struct INvSerializer {
    virtual void s0() = 0;
    ~INvSerializer() {}
};

struct CNvBinarySerializer : INvSerializer {
    virtual void s0();
    ~CNvBinarySerializer() {}
};

struct INvNetFilePacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetFilePacket() {}
};

struct CNvNetFileBasicCommand : INvNetFilePacket {
    CNvBinarySerializer m_ser;
    CNvNetFileBasicCommand() {}
    virtual ~CNvNetFileBasicCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
};

struct CNvNetFileCloseCommand : CNvNetFileBasicCommand {
    int GetType() { return 0; }
};

struct CNvNetFileFlushCommand : CNvNetFileBasicCommand {
    int GetType() { return 0; }
};

template <int N> void nf_mk(void *p, void *q)
{
    new (p) CNvNetFileCloseCommand;
    new (q) CNvNetFileFlushCommand;
}
template void nf_mk<0>(void *, void *);
