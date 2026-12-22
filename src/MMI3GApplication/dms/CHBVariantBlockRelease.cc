/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 atomic_sub_value=0x0804aac8 */
#pragma interface

extern "C" unsigned atomic_sub_value(volatile unsigned *location, unsigned value);

class CHBVariantBlock {
public:
    virtual ~CHBVariantBlock();
    virtual void destroy();
    void release() __asm__("FUN_08327200");

private:
    int deref() { return atomic_sub_value(&m_references, 1) != 1; }

    volatile unsigned m_references;
};

void CHBVariantBlock::release()
{
    if (!deref())
        destroy();
}
