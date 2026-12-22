/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CTunerObjectC2Ev=0x08075388 _ZN14CTVHI01ServiceC2Ev=0x084267b8 _ZN24CAudioManagementListenerC2Ev=0x08391a80 _ZN14CDSIDeviceInfoC1ERKS_=0x086ef56c _ZTV14CTVHI01DevCtrl=0x0950f320 _ZN14CTVHI01DevCtrlC1ERK14CDSIDeviceInfo=0x08424dc8 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceTVHI01DevCtrl __asm__("d_09cdb924");
extern const char roleAudioManagementDevCtrl[] __asm__("s_0950f4dc");

class CTunerObject {
public:
    CTunerObject();
    virtual ~CTunerObject();
    virtual void processEvent();

private:
    int m_4[4];
};

class CTVHI01Service {
public:
    CTVHI01Service();
    virtual ~CTVHI01Service();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();

private:
    char m_4[656];
};

class CAudioManagementListener {
public:
    CAudioManagementListener();
    virtual ~CAudioManagementListener();
    virtual void processEvent();

private:
    int m_4[3];
};

class CAudioManagementProxy {
public:
    static CAudioManagementProxy *getProxy(const char *roleName) __asm__("FUN_0839075c");
    void addListener(unsigned id, CAudioManagementListener *listener) __asm__("FUN_0839085c");
};

class CDSIDeviceInfo {
public:
    CDSIDeviceInfo(const CDSIDeviceInfo &other);

private:
    int m_0;
};

class CTVHI01DevCtrl : public CTunerObject, public CTVHI01Service, public CAudioManagementListener {
public:
    CTVHI01DevCtrl(const CDSIDeviceInfo &info);
    virtual ~CTVHI01DevCtrl();
    virtual void processEvent();

private:
    void registerAdapters() __asm__("FUN_08424d38");

    CDSIDeviceInfo m_info;
    int m_audioSource;
    class CTVTunerDevice *m_tuner;
    CAudioManagementProxy *m_audioManagement;
};

extern CTVHI01DevCtrl *tvhi01DevCtrl __asm__("d_09a37794");

CTVHI01DevCtrl::CTVHI01DevCtrl(const CDSIDeviceInfo &info)
    : m_info(info), m_tuner(0), m_audioManagement(CAudioManagementProxy::getProxy(roleAudioManagementDevCtrl))
{
    CHBTrace trace(&traceTVHI01DevCtrl);
    registerAdapters();
    if (m_audioManagement)
        m_audioManagement->addListener(0xc0000005, this);
    tvhi01DevCtrl = this;
}
