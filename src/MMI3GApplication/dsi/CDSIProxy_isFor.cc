/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
struct CDSIAddress {
    short m_id;
    short m_type;
};

class CDSIMessage {
public:
    short id() const { return m_address.m_id; }
    short type() const { return m_address.m_type; }
    int m_0[7];
    CDSIAddress m_address;
};

struct CDSIProxy {
    short id() const __asm__("FUN_086fcf64") __attribute__((pure));
    short type() const __asm__("FUN_086fcf76") __attribute__((pure));
    int isFor(const CDSIMessage *message) const __asm__("FUN_086fcf88");
};

int CDSIProxy::isFor(const CDSIMessage *message) const
{
    return message->id() == id() && message->type() == type();
}
