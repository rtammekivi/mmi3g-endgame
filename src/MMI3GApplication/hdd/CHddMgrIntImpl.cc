/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN19CHddRequestReceiverC2Ev=0x0852f5c4 _ZN19CHddRequestReceiverD2Ev=0x0852efa0 _ZN17CHddStateReceiverC2Ev=0x0852f5e8 _ZN17CHddStateReceiverD2Ev=0x0852efc0 _ZN22CHddConnectionReceiverC2Ev=0x0852f60c _ZN22CHddConnectionReceiverD2Ev=0x0852efe0 _ZN16CHddDataReceiverC2Ev=0x0852f630 _ZN16CHddDataReceiverD2Ev=0x0852f000 _ZN23CHddTemperatureReceiverC2Ev=0x0852f654 _ZN23CHddTemperatureReceiverD2Ev=0x0852f020 _ZN21CHddVibrationReceiverC2Ev=0x0852f678 _ZN21CHddVibrationReceiverD2Ev=0x0852f040 _ZN20CHddShutdownReceiverC2Ev=0x0852f69c _ZN20CHddShutdownReceiverD2Ev=0x0852f060 _ZN17CHddErrorReceiverC2Ev=0x0852f6c0 _ZN17CHddErrorReceiverD2Ev=0x0852f080 _ZN9CHddMutexC1Ev=0x0853399c _ZN9CHddMutexD1Ev=0x085339b8 _ZN9CHBThreadC1EPKci=0x08c77d14 _ZN9CHBThreadD1Ev=0x08c779a4 _ZN14CHddStatisticsC1Ev=0x0853c52c _ZN14CHddStatisticsD1Ev=0x0853c59c _ZN14CHddMgrIntStubC1Ev=0x08530840 _ZN14CHddMgrIntStubD1Ev=0x08530910 _ZN16CHddStateMachineC1Ev=0x08532ce4 _ZN16CHddStateMachineD1Ev=0x08532d3c _ZN16CHddMgrIntClientC1EP14CHddMgrIntStubRKi=0x085335f8 _ZN16CHddMgrIntClientD1Ev=0x08533630 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CHddMgrIntImplC1Ev=0x0852f6e4 _ZN14CHddMgrIntImplD1Ev=0x0852f3a8 _ZN14CHddMgrIntImplD0Ev=0x0852f114 _ZTV14CHddMgrIntImpl=0x0954fbec _ZThn20_N14CHddMgrIntImplD1Ev=0x0852f39c _ZThn20_N14CHddMgrIntImplD0Ev=0x0852f108 _ZThn36_N14CHddMgrIntImplD1Ev=0x0852f390 _ZThn36_N14CHddMgrIntImplD0Ev=0x0852f0fc _ZThn52_N14CHddMgrIntImplD1Ev=0x0852f384 _ZThn52_N14CHddMgrIntImplD0Ev=0x0852f0f0 _ZThn68_N14CHddMgrIntImplD1Ev=0x0852f378 _ZThn68_N14CHddMgrIntImplD0Ev=0x0852f0e4 _ZThn84_N14CHddMgrIntImplD1Ev=0x0852f36c _ZThn84_N14CHddMgrIntImplD0Ev=0x0852f0d8 _ZThn100_N14CHddMgrIntImplD1Ev=0x0852f360 _ZThn100_N14CHddMgrIntImplD0Ev=0x0852f0cc _ZThn116_N14CHddMgrIntImplD1Ev=0x0852f354 _ZThn116_N14CHddMgrIntImplD0Ev=0x0852f0c0 _ZThn132_N14CHddMgrIntImplD1Ev=0x0852f344 _ZThn132_N14CHddMgrIntImplD0Ev=0x0852f0b0 _ZThn148_N14CHddMgrIntImplD1Ev=0x0852f334 _ZThn148_N14CHddMgrIntImplD0Ev=0x0852f0a0 */
#include "CHddMgrIntImpl.h"

extern const char sDataReader[] __asm__("s_0954ffcc");
extern const int sClientTimeout __asm__("d_0954fcfc");

CHddMgrIntImpl::CHddMgrIntImpl() : m_dataReader(sDataReader, 0), m_timer(0), m_client(&m_stub, sClientTimeout)
{
    CHddStateReceiver::attach();
    CHddRequestReceiver::attach();
    CHddTemperatureReceiver::attach();
    CHddShutdownReceiver::attach();
    CHddVibrationReceiver::attach();
    CHddDataReceiver::attach();
    CHddConnectionReceiver::attach();
    CHddErrorReceiver::attach();
    m_timer = new CHBTimer(this);
    m_timer->start(20, 1);
}

CHddMgrIntImpl::~CHddMgrIntImpl()
{
    if (m_timer) {
        m_timer->stop();
        delete m_timer;
    }
    CHddStateReceiver::detach();
    CHddRequestReceiver::detach();
    CHddTemperatureReceiver::detach();
    CHddShutdownReceiver::detach();
    CHddVibrationReceiver::detach();
    CHddDataReceiver::detach();
    CHddConnectionReceiver::detach();
    CHddErrorReceiver::detach();
    m_mutex.stop();
    m_dataReader.stop();
}

void CHddMgrIntImpl::processEvent(const SHddTemperatureEvent &event)
{
    m_stub.temperatureChanged(event.value());
}

void CHddMgrIntImpl::processEvent(const SHddShutdownEvent &event)
{
    m_stub.shutdownRequested(event.value());
}

void CHddMgrIntImpl::processEvent(const SHddVibrationEvent &event)
{
    m_stub.vibrationChanged(event.value());
}

void CHddMgrIntImpl::processEvent(const SHddErrorEvent &event)
{
    m_stub.errorOccurred(event.value());
}
