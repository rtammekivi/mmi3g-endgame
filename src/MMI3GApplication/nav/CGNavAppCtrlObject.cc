/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CNavAppObjectD2Ev=0x080753b4 _ZN11CNavAppStubD2Ev=0x0816ddfc _ZN21CNavAppDeviceListenerD2Ev=0x08108b10 _ZN23CNavAppStateMachineListD1Ev=0x0805f374 _ZTV18CGNavAppCtrlObject=0x093ec354 _ZN18CGNavAppCtrlObjectD1Ev=0x08130ff4 _ZN18CGNavAppCtrlObjectD0Ev=0x08130f64 _ZdlPv=0x0807e414 _ZN18CGNavAppCtrlObjectC1EP20CNavAppConfiguration=0x08133308 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CNavAppStateMachineListC1Ev=0x0813118c _ZN13CNavAppObjectC2Ev=0x08075388 _ZN11CNavAppStubC2Ev=0x0816f814 _ZN21CNavAppDeviceListenerC2Ev=0x08108aec */
#include "CGNavAppCtrlObject.h"

void logText(const CHBString &text) __asm__("FUN_081358f4");

extern const CHBTraceInfo traceNavAppCtrl __asm__("d_09a6cf28");
extern const char s_navDevCtrl[] __asm__("s_093f1230");
extern const char s_enabled[] __asm__("s_093f123c");
extern const char s_disabled[] __asm__("s_093f1244");
extern const char s_creating[] __asm__("s_093f1250");
extern const char s_initialized[] __asm__("s_093f1288");

CGNavAppCtrlObject::CGNavAppCtrlObject(CNavAppConfiguration *configuration)
    : m_devices(CNavAppDeviceCtrl::getInstance(s_navDevCtrl)),
      m_persistence(configuration->createPersistence(this)),
      m_isRT2Enabled(configuration->isRT2Enabled()),
      m_isDemoEnabled(configuration->isDemoEnabled()),
      m_location(configuration->createLocation(this)),
      m_guidance(configuration->createGuidance(this)),
      m_route(configuration->createRoute(this)),
      m_poi(configuration->createPoi(this)),
      m_speech(configuration->createSpeech(this)),
      m_voice(configuration->createVoice(this)),
      m_signpost(configuration->createSignpost(this)),
      m_traffic(configuration->createTraffic(this)),
      m_memory(configuration->createMemory(this)),
      m_startup(0)
{
    CHBTrace trace(&traceNavAppCtrl);
    CHBString text;
    text.format(s_creating, configuration->name().c_str(), m_isRT2Enabled ? s_enabled : s_disabled);
    logText(text);
    addStateMachine(configuration->createOnOff(this));
    addStateMachine(configuration->createEtc(this));
    configuration->createDevices(this);
    m_startup = configuration->createStartup(this);
    m_persistence->open(7);
    m_persistence->load();
    if (trace.isEnabled(64))
        trace.debug(s_initialized);
}

CGNavAppCtrlObject::~CGNavAppCtrlObject()
{
}
