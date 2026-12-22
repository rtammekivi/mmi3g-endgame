/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CSNCNavPositioningImplC1Ev=0x081e7be0 _ZTV22CSNCNavPositioningImpl=0x0941192c _ZN13CNavPosObjectC2Ev=0x08075388 _ZN22CSNCNavPositioningStubC2Ev=0x08e53d7c _ZN20CNavPosEventReceiverC2Ev=0x081e7898 _ZN20CNavPosTimerListenerC2Ev=0x0808581c _ZN17CNavPosRingReaderC2Ev=0x08e45ecc _ZN12CNavPosTimerC1EP20CNavPosTimerListener=0x08094968 _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN22CNavPositioningFromGRMC1EP22CSNCNavPositioningImpl=0x081e8990 _ZN22SNavCarDisplayPositionC1Ev=0x081d5cdc _ZN22SNavCarDisplayPositionD1Ev=0x081d5d0c _ZN15SNavGpsPositionC1Ev=0x08e3ca5c _ZN15SNavGpsPositionD1Ev=0x08e3cab0 _ZN14SNavLocRawdataC1Ev=0x081d5a9c _ZN14SNavLocRawdataD1Ev=0x081d5b30 _ZN19SNavVehiclePositionC1Ev=0x081d5bcc _ZN19SNavVehiclePositionD1Ev=0x081d5c24 _ZN22SNavPositionAttributesC1Ev=0x081d5c34 _ZN22SNavPositionAttributesD1Ev=0x081d5c68 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 */
#include "CSNCNavPositioningImpl.h"

enum {
    MAX_ORDERS = 8,
    TIMER_INTERVAL = 500,
    SATELLITE_LISTS = 3,
    DEFAULT_FREQUENCY = 100
};

CSNCNavPositioningImpl::CSNCNavPositioningImpl()
    : m_gpsCount(0), m_sensorStatusCount(0), m_sensorStatus(-1), m_hasPosition(0), m_timer(this), m_auftragVector(MAX_ORDERS),
      m_channelGRM(posRingSpeicherGRM.openPositioningChannel()), m_channelMMI(posRingSpeicherMMI.openControlChannel()),
      m_fromGRM(this)
{
    registerPosReceiver(this);
    posThreadId = hbThreadId();
    setNotification(0);
    registerNotification();
    m_timer.start(TIMER_INTERVAL, -1);
    {
        SNavGpsPosition position;
        setGpsPosition(position);
    }
    setSensorStatus(0);
    {
        SNavLocRawdata rawdata;
        setLocRawdata(rawdata);
    }
    {
        SNavVehiclePosition position;
        setPosition(position);
    }
    setLogmeter(0);
    {
        SNavPositionAttributes attributes;
        attributes.m_data.reserve(4);
        attributes.m_data.writeCount(0);
        setPositionAttributes(attributes);
    }
    {
        CNavDataBuffer data(12);
        for (int i = 0; i < SATELLITE_LISTS; ++i)
            data.writeCount(0);
        setSatelliteInfo(data);
    }
    {
        SNavCarDisplayPosition position;
        setCarPosDisplay(position);
    }
    setCarPosDisplayFrequency(DEFAULT_FREQUENCY);
}
