/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSPHNavAudiNG3Impl.h"

int currentTime(int *time) __asm__("FUN_08555b8c");

extern const CHBTraceInfo traceSatellites __asm__("d_09ce0900");
extern const CHBTraceInfo traceDistance __asm__("d_09ce099c");
extern const CHBTraceInfo traceTestCommand __asm__("d_09ce0954");
extern const CHBTraceInfo traceAfaRepeat __asm__("d_09ce0a74");
extern const char sCSPHNavAudiNG3ImplRequestGetMwb6E2OrMoreSatellitesVisibleForD[] __asm__("s_0956418c");
extern const char sCSPHNavAudiNG3ImplRequestGetMwb6EReplaceStoredMaxDurationDByD[] __asm__("s_095641dc");
extern const char sCSPHNavAudiNG3ImplRequestGetMwb6EResponseD[] __asm__("s_09564228");
extern const char sCSPHNavAudiNG3ImplSetSatellitesUsedTransitionToMoreThan2SatellitesD[] __asm__("s_0956425c");
extern const char sCSPHNavAudiNG3ImplSetSatellitesUsedTransitionToLessThan2SatellitesD[] __asm__("s_095642ac");
extern const char sCSPHNavAudiNG3ImplSetSatellitesUsedTimeWith2SatellitesD[] __asm__("s_095642fc");
extern const char sCSPHNavAudiNG3ImplSetSatellitesUsedMaxtimeD[] __asm__("s_09564340");
extern const char sCSPHNavAudiNG3ImplSendAirDistanceToNextDestinationI[] __asm__("s_09564378");
extern const char sCSPHNavAudiNG3ImplSendDistToNextDestinationI[] __asm__("s_095643b4");
extern const char sCSPHNavAudiNG3ImplSendTimeToNextDestinationI[] __asm__("s_095643e8");
extern const char sCSPHNavAudiNG3ImplSendDistToManeuverIDistanceIShowBargraphIBargraphI[] __asm__("s_0956441c");
extern const char sCSPHNavAudiNG3ImplOnETCTestCommandUpdateSGNavETestStartGuidance[] __asm__("s_0956447c");
extern const char sCSPHNavAudiNG3ImplOnETCTestCommandUpdateSGNavETestStopGuidance[] __asm__("s_095644c4");
extern const char sCSPHNavAudiNG3ImplRequestAfaRepeatCallRequestAFATriggerVoiceOutputRg72[] __asm__("s_09564534");
extern const char sRg72[] __asm__("s_09564584");
extern const char sCSPHNavAudiNG3ImplRequestAfaRepeatDemuteISourceI[] __asm__("s_0956458c");

void CSPHNavAudiNG3Impl::requestGetMwb6E()
{
    CHBTrace trace(&traceSatellites);
    unsigned int duration = m_maximumSatelliteTime;
    if (m_satelliteTime) {
        unsigned int elapsed = currentTime(0) - m_satelliteTime;
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestGetMwb6E2OrMoreSatellitesVisibleForD, elapsed);
        if (elapsed > duration) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavAudiNG3ImplRequestGetMwb6EReplaceStoredMaxDurationDByD, duration,
                            elapsed);
            duration = elapsed;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestGetMwb6EResponseD, duration);
    responseGetMwb6E(duration);
}

static inline int isCrossing(int isBefore, int isAfter)
{
    return isBefore & isAfter;
}

void CSPHNavAudiNG3Impl::setSatellitesUsed(unsigned int count, unsigned int previousCount)
{
    CHBTrace trace(&traceSatellites);
    if (isCrossing(previousCount < 2, count > 1)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplSetSatellitesUsedTransitionToMoreThan2SatellitesD, count);
        m_satelliteTime = currentTime(0);
    } else if (isCrossing(previousCount > 1, count < 2)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplSetSatellitesUsedTransitionToLessThan2SatellitesD, count);
        if (m_satelliteTime) {
            unsigned int elapsed = currentTime(0) - m_satelliteTime;
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavAudiNG3ImplSetSatellitesUsedTimeWith2SatellitesD, elapsed);
            if (elapsed > m_maximumSatelliteTime)
                m_maximumSatelliteTime = elapsed;
            m_satelliteTime = 0;
        }
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplSetSatellitesUsedMaxtimeD, m_maximumSatelliteTime);
    }
}

void CSPHNavAudiNG3Impl::sendAirDistanceToNextDestination()
{
    m_isAirDistanceSent = 1;
    updateAirDistanceToNextDestination(m_airDistanceToDestination);
    CHBTrace trace(&traceDistance);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSendAirDistanceToNextDestinationI, m_airDistanceToDestination);
    if (!m_airDistanceTimer.isRunning())
        m_airDistanceTimer.start(10000, 1);
}

void CSPHNavAudiNG3Impl::sendDistToNextDestination()
{
    m_isDistanceSent = 1;
    updateDistanceToNextDestination(m_distanceToDestination);
    CHBTrace trace(&traceDistance);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSendDistToNextDestinationI, m_distanceToDestination);
    if (!m_distanceTimer.isRunning())
        m_distanceTimer.start(3000, 1);
}

void CSPHNavAudiNG3Impl::sendTimeToNextDestination()
{
    m_isTimeSent = 1;
    updateTimeToNextDestination(m_timeToDestination);
    CHBTrace trace(&traceDistance);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSendTimeToNextDestinationI, m_timeToDestination);
    if (!m_distanceTimer.isRunning())
        m_distanceTimer.start(3000, 1);
}

void CSPHNavAudiNG3Impl::sendDistToManeuver()
{
    CHBTrace trace(&traceDistance);
    CManeuverDistance distance;
    m_maneuverDistance.read(distance);
    updateDistanceToManeuver(distance);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSendDistToManeuverIDistanceIShowBargraphIBargraphI,
                    m_maneuverDistance.m_maneuver, m_maneuverDistance.m_distance,
                    m_maneuverDistance.m_isBargraphShown, m_maneuverDistance.m_bargraph);
}

void CSPHNavAudiNG3Impl::onETC_TestCommandUpdate(const int &command, const int &status)
{
    CHBTrace trace(&traceTestCommand);
    if (status == 2) {
        if (command == 1) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavAudiNG3ImplOnETCTestCommandUpdateSGNavETestStartGuidance);
            startTestGuidance(1);
        } else if (command == 2) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavAudiNG3ImplOnETCTestCommandUpdateSGNavETestStopGuidance);
            startTestGuidance(0);
        }
    }
}

void CSPHNavAudiNG3Impl::requestAfaRepeat(const int &demute, const int &source)
{
    CHBTrace trace(&traceAfaRepeat);
    if (source == 3) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestAfaRepeatCallRequestAFATriggerVoiceOutputRg72);
        m_voice->trigger(sRg72, 5);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestAfaRepeatDemuteISourceI, demute, source);
        m_device->setDemute(demute);
    }
}
