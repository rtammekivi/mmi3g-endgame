/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGNavDevCtrlC1EP21CGNavDevConfiguration=0x08d7d7b0 _ZN12CGNavDevStubC2Ev=0x0810136c _ZN14CGNavDevDeviceC1EP15CGNavDevMonitori=0x08da1258 _ZN14CGNavDevObjectC2Ev=0x08075388 _ZN15CGNavDevMonitorC1EP12CGNavDevCtrl=0x08da1830 _ZN18CGNavDevVersionIdsC1Ev=0x08336658 _ZN19CGNavDevEventBrokerC1EP12CGNavDevCtrli=0x08d7b624 _ZN21CGNavDevNotificationsC1EP12CGNavDevCtrl=0x08da06fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZTV12CGNavDevCtrl=0x09841c38 */
#include "CGNavDevConfiguration.h"

extern const char s_main[] __asm__("s_098427e0");
extern const char s_slowCom[] __asm__("s_098427e8");
extern const char s_spellGet[] __asm__("s_098427f0");
extern const char s_rT[] __asm__("s_098427fc");
extern const char s_navDeviceControllerIsAliveMyConfigurationIs[] __asm__("s_09842800");
extern const char s_mAFASMIsOfTypeV[] __asm__("s_0984283c");
extern const char s_mCommandValueSpellGetSMIsOfType[] __asm__("s_09842858");
extern const char s_mCommandSMIsOfType[] __asm__("s_09842880");
extern const char s_mCommandSlowCommandsSMIsOfType[] __asm__("s_0984289c");
extern const char s_mCommandRouteTreeSMIsOfType[] __asm__("s_098428c4");
extern const char s_mDISKSMIsOfTypeV[] __asm__("s_098428e8");
extern const char s_mETCSMIsOfTypeV[] __asm__("s_09842904");
extern const char s_mLISMIsOfTypeV[] __asm__("s_09842920");
extern const char s_mLIPrepareRouteSMIsOfTypeV[] __asm__("s_0984293c");
extern const char s_mOnOffSMIsOfTypeV[] __asm__("s_09842964");
extern const char s_mRGSMIsOfTypeV[] __asm__("s_09842980");
extern const char s_mRTSMIsOfTypeV[] __asm__("s_0984299c");
extern const char s_mSDSSMIsOfTypeV[] __asm__("s_098429b8");
extern const char s_mSOSMIsOfTypeV[] __asm__("s_098429d4");
extern const char s_mZipCodeExpanderSMIsOfTypeV[] __asm__("s_098429f0");
extern const char s_mLANGSMIsOfTypeV[] __asm__("s_09842a18");
extern const char s_mLICheckLastDescriptorSMIsOfTypeV[] __asm__("s_09842a34");
extern const char s_mRRDSMIsOfTypeV[] __asm__("s_09842a60");
extern const char s_mRGInterSectionSMIsOfTypeV[] __asm__("s_09842a7c");
extern const char s_mWPSMIsOfTypeV[] __asm__("s_09842aa4");
extern const CHBTraceInfo traceBaseCGNavDevCtrl __asm__("d_09d0f6d4");

CGNavDevCtrl::CGNavDevCtrl(CGNavDevConfiguration *configuration)
    : m_monitor(this), m_device(&m_monitor, configuration->deviceOptions()), m_notifications(this), m_broker(this, configuration->brokerOptions()), m_configuration(configuration), m_onOff(0), m_routeGuidance(0), m_locationInput(0), m_audio(0), m_control(0), m_speechOutput(0), m_routeTree(0), m_commandQueue(0), m_slowCommandQueue(0), m_spellerQueue(0), m_routeTreeQueue(0), m_zipCodeExpander(0), m_disk(0), m_language(0), m_prepareRoute(0), m_lastDescriptor(0), m_roadDistance(0), m_intersection(0)
{
    CHBTrace trace(&traceBaseCGNavDevCtrl);
    m_monitor.start();
    m_onOff = m_configuration->createOnOff(this);
    m_routeGuidance = m_configuration->createRouteGuidance(this);
    m_locationInput = m_configuration->createLocationInput(this);
    m_audio = m_configuration->createAudio(this);
    m_control = m_configuration->createControl(this);
    m_speechOutput = m_configuration->createSpeechOutput(this);
    m_routeTree = m_configuration->createRouteTree(this);
    m_commandQueue = m_configuration->createCommandQueue(this, s_main);
    m_slowCommandQueue = m_configuration->createCommandQueue(this, s_slowCom);
    m_spellerQueue = m_configuration->createCommandQueue(this, s_spellGet);
    m_routeTreeQueue = m_configuration->createCommandQueue(this, s_rT);
    m_zipCodeExpander = m_configuration->createZipCodeExpander(this);
    m_disk = m_configuration->createDisk(this);
    m_speech = m_configuration->createSpeech(this);
    m_language = m_configuration->createLanguage(this);
    m_prepareRoute = m_configuration->createPrepareRoute(this);
    m_lastDescriptor = m_configuration->createLastDescriptor(this);
    m_roadDistance = m_configuration->createRoadDistance(this);
    m_intersection = m_configuration->createIntersection(this);
    m_waypoints = m_configuration->createWaypoints(this);
    if (trace.isEnabled(64))
        trace.debug(s_navDeviceControllerIsAliveMyConfigurationIs, configuration->name().c_str());
    if (m_audio) {
        m_versionIds.m_audio = m_audio->version();
        if (trace.isEnabled(64))
            trace.debug(s_mAFASMIsOfTypeV, m_audio->name().c_str(), m_audio->version());
    }
    if (m_spellerQueue) {
        if (trace.isEnabled(64))
            trace.debug(s_mCommandValueSpellGetSMIsOfType, m_spellerQueue->name().c_str());
    }
    if (m_commandQueue) {
        if (trace.isEnabled(64))
            trace.debug(s_mCommandSMIsOfType, m_commandQueue->name().c_str());
    }
    if (m_slowCommandQueue) {
        if (trace.isEnabled(64))
            trace.debug(s_mCommandSlowCommandsSMIsOfType, m_commandQueue->name().c_str());
    }
    if (m_routeTreeQueue) {
        if (trace.isEnabled(64))
            trace.debug(s_mCommandRouteTreeSMIsOfType, m_routeTreeQueue->name().c_str());
    }
    if (m_disk) {
        m_versionIds.m_disk = m_disk->version();
        if (trace.isEnabled(64))
            trace.debug(s_mDISKSMIsOfTypeV, m_disk->name().c_str(), m_disk->version());
    }
    if (m_control) {
        m_versionIds.m_control = m_control->version();
        if (trace.isEnabled(64))
            trace.debug(s_mETCSMIsOfTypeV, m_control->name().c_str(), m_control->version());
    }
    if (m_locationInput) {
        m_versionIds.m_locationInput = m_locationInput->version();
        if (trace.isEnabled(64))
            trace.debug(s_mLISMIsOfTypeV, m_locationInput->name().c_str(), m_locationInput->version());
    }
    if (m_prepareRoute) {
        m_versionIds.m_prepareRoute = m_prepareRoute->version();
        if (trace.isEnabled(64))
            trace.debug(s_mLIPrepareRouteSMIsOfTypeV, m_prepareRoute->name().c_str(), m_prepareRoute->version());
    }
    if (m_onOff) {
        m_versionIds.m_onOff = m_onOff->version();
        if (trace.isEnabled(64))
            trace.debug(s_mOnOffSMIsOfTypeV, m_onOff->name().c_str(), m_onOff->version());
    }
    if (m_routeGuidance) {
        m_versionIds.m_routeGuidance = m_routeGuidance->version();
        if (trace.isEnabled(64))
            trace.debug(s_mRGSMIsOfTypeV, m_routeGuidance->name().c_str(), m_routeGuidance->version());
    }
    if (m_routeTree) {
        m_versionIds.m_routeTree = m_routeTree->version();
        if (trace.isEnabled(64))
            trace.debug(s_mRTSMIsOfTypeV, m_routeTree->name().c_str(), m_routeTree->version());
    }
    if (m_speech) {
        m_versionIds.m_speech = m_speech->version();
        if (trace.isEnabled(64))
            trace.debug(s_mSDSSMIsOfTypeV, m_speech->name().c_str(), m_speech->version());
    }
    if (m_speechOutput) {
        m_versionIds.m_speechOutput = m_speechOutput->version();
        if (trace.isEnabled(64))
            trace.debug(s_mSOSMIsOfTypeV, m_speechOutput->name().c_str(), m_speechOutput->version());
    }
    if (m_zipCodeExpander) {
        m_versionIds.m_zipCode = m_zipCodeExpander->version();
        if (trace.isEnabled(64))
            trace.debug(s_mZipCodeExpanderSMIsOfTypeV, m_zipCodeExpander->name().c_str(), m_zipCodeExpander->version());
    }
    if (m_language) {
        m_versionIds.m_language = m_language->version();
        if (trace.isEnabled(64))
            trace.debug(s_mLANGSMIsOfTypeV, m_language->name().c_str(), m_language->version());
    }
    if (m_lastDescriptor) {
        m_versionIds.m_lastDescriptor = m_lastDescriptor->version();
        if (trace.isEnabled(64))
            trace.debug(s_mLICheckLastDescriptorSMIsOfTypeV, m_lastDescriptor->name().c_str(), m_lastDescriptor->version());
    }
    if (m_roadDistance) {
        m_versionIds.m_roadDistance = m_roadDistance->version();
        if (trace.isEnabled(64))
            trace.debug(s_mRRDSMIsOfTypeV, m_roadDistance->name().c_str(), m_roadDistance->version());
    }
    if (m_intersection) {
        m_versionIds.m_intersection = m_intersection->version();
        if (trace.isEnabled(64))
            trace.debug(s_mRGInterSectionSMIsOfTypeV, m_intersection->name().c_str(), m_intersection->version());
    }
    if (m_waypoints) {
        m_versionIds.m_waypoint = m_waypoints->version();
        if (trace.isEnabled(64))
            trace.debug(s_mWPSMIsOfTypeV, m_waypoints->name().c_str(), m_waypoints->version());
    }
    setVER_VersionIds(m_versionIds);
}
