/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

void hbErrorMsg(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const CHBTraceInfo tracePhoneStartup __asm__("d_09cdb47c");
extern const char fileNamePhoneStartup[] __asm__("s_09507728");
extern const char msgIllegalEventType[] __asm__("s_09507704");
extern const char msgIllegalClassId[] __asm__("s_09507744");
extern const char msgIllegalClass[] __asm__("s_09507764");

struct CPhoneNameProperty {
    const CHBString &getText() const __asm__("FUN_08c57118");
};

struct CPhoneFeatureProperty {
    int isSet(unsigned feature) const __asm__("FUN_08c58804");
};

struct CPhoneNameFunction {
    char m_0[424];
    CPhoneNameProperty m_name;
};

struct CPhoneFeatureFunction {
    char m_0[424];
    CPhoneFeatureProperty m_features;
};

class CPhoneDevice {
public:
    CPhoneNameFunction *getFBlockName() __asm__("FUN_0850a1b4");
    CPhoneFeatureFunction *getSupportedFeatures() __asm__("FUN_0850a0f4");
};

class CPBTPhoneEvent {
public:
    int getType() const __asm__("FUN_0840a5f0");

    int m_0;
    int m_classId;
    int m_type;
};

class CPBTPhoneFeatures {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void setFeature0(int supported);
    virtual void setFeature1(int supported);
    virtual void setFeature2(int supported);
};

class CPBTTelStartupHandler {
public:
    void processEvent(int state, const CPBTPhoneEvent &event) __asm__("FUN_08409afc");

private:
    int m_0[2];
    CPhoneDevice *m_device;
    int m_c;
    CPBTPhoneFeatures *m_features;
};

void CPBTTelStartupHandler::processEvent(int state, const CPBTPhoneEvent &event)
{
    CHBTrace trace(&tracePhoneStartup);
    if (event.m_classId == 0) {
        switch (event.getType()) {
        case 1:
            m_device->getFBlockName()->m_name.getText();
            break;
        case 2: {
            int supported = m_device->getSupportedFeatures()->m_features.isSet(0);
            m_features->setFeature0(supported);
            supported = m_device->getSupportedFeatures()->m_features.isSet(1);
            m_features->setFeature1(supported);
            supported = m_device->getSupportedFeatures()->m_features.isSet(2);
            m_features->setFeature2(supported);
            break;
        }
        default:
            trace.error(msgIllegalEventType);
            hbErrorMsg(64, fileNamePhoneStartup, msgIllegalEventType);
            break;
        }
    } else {
        trace.error(msgIllegalClassId, event.m_classId);
        hbErrorMsg(71, fileNamePhoneStartup, msgIllegalClass);
    }
}
