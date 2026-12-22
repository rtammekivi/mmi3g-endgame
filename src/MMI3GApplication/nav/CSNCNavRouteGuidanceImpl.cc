/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN24CSNCNavRouteGuidanceImplC1Ev=0x081eea10 _ZTV24CSNCNavRouteGuidanceImpl=0x0941434c _ZN15CGuidanceObjectC2Ev=0x08075388 _ZN24CSNCNavRouteGuidanceStubC2Ev=0x08e50910 _ZN22CGuidanceEventReceiverC2Ev=0x081ee9ec _ZN22CGuidanceTimerListenerC2Ev=0x0808581c _ZN19CGuidanceRingReaderC2Ev=0x08e45ecc _ZN14CGuidanceTimerC1EP22CGuidanceTimerListener=0x08094968 _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN24CNavRouteGuidanceDTIInfoC1EP24CSNCNavRouteGuidanceImpl=0x081f0438 _ZN25CNavRouteGuidanceTextInfoC1EP24CSNCNavRouteGuidanceImpl=0x081ef834 _ZN17SManeuverDistanceC1Ev=0x081cfb9c _ZN17SManeuverDistanceD1Ev=0x081cfbf0 _ZN19SManeuverDescriptorC1Ev=0x081cfeb8 _ZN19SManeuverDescriptorD1Ev=0x081cff00 _ZN16SManeuverTriggerC1Ev=0x081cfbfe _ZN16SManeuverTriggerD1Ev=0x081cfc48 _ZN12CNavSignpostC1Ei=0x08e33658 _ZN12CNavSignpostD1Ev=0x08e33924 _ZN16SLaneDescriptionC1Ev=0x081cfcbc _ZN16SLaneDescriptionD1Ev=0x081cfcdc _ZN17SRouteSummaryTimeC1Ev=0x081cfd48 _ZN17SRouteSummaryTimeD1Ev=0x081cfda4 _ZN13SDistanceTimeC1Ev=0x081cfc56 _ZN13SDistanceTimeD1Ev=0x081cfcac _ZN15SDistanceTimeExC1Ev=0x081cfcf4 _ZN15SDistanceTimeExD1Ev=0x081cfd3a */
#include "CSNCNavRouteGuidanceImpl.h"

extern const char textEmpty[] __asm__("s_0941478c");

enum {
    MAX_ORDERS = 8,
    DATA_SIZE = 256,
    TIMER_INTERVAL = 1000,
    NO_THREAD = 32767
};

CSNCNavRouteGuidanceImpl::CSNCNavRouteGuidanceImpl()
    : m_timer(this), m_auftragVector(MAX_ORDERS), m_data(DATA_SIZE), m_dti(this), m_textInfo(this), m_isTriggerPending(1)
{
    registerGuidanceReceiver(this);
    guidanceThreadId = hbThreadId();
    startNotification();
    m_timer.start(TIMER_INTERVAL, -1);
    {
        SManeuverDistance distance;
        setDistanceToNextManeuver(distance);
    }
    {
        CHBString text(textEmpty);
        setCurrentPositionInfo(text);
        setNextPositionInfo(text);
        setTurnToInfo(text);
        setNextTurnToInfo(text);
    }
    {
        CNavDataBuffer data(DATA_SIZE);
        data.writeInt(0);
        data.writeInt(0);
        setNextManeuverDescriptor(data);
        setNextManeuverHeader(data);
    }
    {
        SManeuverDescriptor descriptor;
        setNextManeuverDescriptorAudiD3(descriptor);
    }
    {
        SManeuverTrigger trigger;
        setNextManeuverTrigger(trigger);
    }
    {
        CNavSignpost signpost(MAX_SIGNPOSTS);
        setSignpost(signpost);
    }
    {
        SLaneDescription lanes;
        setLaneDescription(lanes);
    }
    setGuidedRoute(0);
    setGuidanceStatus(0);
    setGuidanceMode(0);
    setGuidanceActive(0);
    {
        SRouteSummaryTime summary;
        setRouteSummaryTime(summary);
    }
    {
        CHBMessageAddress client;
        unsigned short handle = 0;
        SDistanceTime time;
        distanceTimeToNextDestinationResult(client, handle, time);
        distanceTimeToFinalDestinationResult(client, handle, time);
        {
            const unsigned char kind = 0;
            distanceTimeToDestinationResult(client, handle, kind, time);
        }
        SDistanceTimeEx timeEx;
        distanceTimeToNextDestinationExResult(client, handle, timeEx);
    }
}
