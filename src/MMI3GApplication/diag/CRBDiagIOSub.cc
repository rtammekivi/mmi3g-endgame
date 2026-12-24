/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZplRK9CHBStringS1_=0x0806a180 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN12CRBDiagBlockD2Ev=0x093ac7f4 _ZN19CRBDiagAsyncSectionC2EP19CRBDiagBlockFactory=0x093ac838 _ZN19CRBDiagAsyncSectionD2Ev=0x093ac884 _ZN19CASWDLTimerListenerC2Ev=0x0808581c _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN11CDiagClientD2Ev=0x093b1b30 _ZTV11CDiagClient=0x09a25f00 _ZN14CDiagNotifyMapC1Ev=0x093b43f8 _ZN14CDiagNotifyMapD1Ev=0x093b425c _ZN8CHBTimerC1EP19CASWDLTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN12CRBDiagIOSubC1EiiiiiP19CRBDiagBlockFactoryPKcS3_=0x093b44d0 _ZN12CRBDiagIOSubD1Ev=0x093b39d8 _ZN12CRBDiagIOSubD0Ev=0x093b3a0c _ZTV12CRBDiagIOSub=0x09a25ec8 _ZN12CRBDiagIOSub4ImplC1EiiiiiP19CRBDiagBlockFactoryPS_=0x093b4410 _ZN12CRBDiagIOSub4ImplD1Ev=0x093b4330 _ZN12CRBDiagIOSub4ImplD0Ev=0x093b428c _ZThn4_N12CRBDiagIOSub4ImplD1Ev=0x093b4324 _ZThn4_N12CRBDiagIOSub4ImplD0Ev=0x093b4280 _ZThn40_N12CRBDiagIOSub4ImplD1Ev=0x093b4318 _ZThn40_N12CRBDiagIOSub4ImplD0Ev=0x093b4274 _ZTVN12CRBDiagIOSub4ImplE=0x09a25e88 */
#include "CRBDiagIOSub.h"

extern const char textIOSub[] __asm__("s_09a266cc");
extern const char textPrefix[] __asm__("s_09a25f60");

CRBDiagIOSub::Impl::Impl(int subsystem, int id, int subIndex, int type, int isLocal, CRBDiagBlockFactory *factory,
                         CRBDiagIOSub *block)
    : CRBDiagAsyncSection(factory)
    , m_scope(subsystem)
    , m_id(id)
    , m_subIndex(subIndex)
    , m_openType(type)
    , m_isLocal(isLocal)
    , m_hasGetIndex(0)
    , m_isAnswered(1)
    , m_hasStatus(0)
    , m_hasOutput(0)
    , m_hasDenial(0)
    , m_block(block)
    , m_indexed(0)
    , m_array(0)
    , m_arrayState(ArrayUnused)
    , m_timer(0)
{
    m_timer = new CHBTimer(this);
}

CRBDiagIOSub::Impl::~Impl()
{
    delete m_timer;
}

CRBDiagIOSub::CRBDiagIOSub(int subsystem, int function, int kind, int first, int second, CRBDiagBlockFactory *factory,
                           const char *name, const char *processor)
    : CRBDiagBlock(name ? name : textIOSub, 34, processor)
    , m_impl(new Impl(subsystem, function, kind, first, second, factory, this))
{
}

CRBDiagIOSub::~CRBDiagIOSub()
{
    delete m_impl;
}

CHBString CRBDiagIOSub::logName() const
{
    return CHBString(textPrefix) + fullName();
}
