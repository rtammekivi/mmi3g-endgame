/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGMapViewImplD0Ev=0x08d44d70 _ZN13CGMapViewImplD1Ev=0x08d44f84 _ZN13CGMapViewImplD2Ev=0x08d45134 _ZTV13CGMapViewImpl=0x098344ec _ZN17CGMapViewImplBaseD2Ev=0x08d28f60 _ZN9CHBObjectD2Ev=0x080753b4 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN20IMapViewZoomListenerD2Ev=0x093522dc _ZN22IMapViewRegionListenerD2Ev=0x0935f0c0 _ZN21IMapViewInputListenerD2Ev=0x0927e0bc _ZN17CGMapWindowClientD2Ev=0x08d214f8 _ZN7CHBListIdED1Ev=0x08124b30 _ZN20CGMapTimeoutListenerD1Ev=0x0934924c _ZN14CGMapViewStateD1Ev=0x08d12174 _ZdlPv=0x0807e414 */
#include "CHBList.h"

#pragma interface

class CGMapViewImplBase {
public:
    virtual ~CGMapViewImplBase();
    virtual void request0();
    virtual void request1();
    virtual void request2();
    virtual void request3();
    virtual void request4();
    virtual void request5();
    virtual void request6();
    virtual void request7();
    virtual void request8();
    virtual void request9();
    virtual void request10();
    virtual void request11();
    virtual void request12();
    virtual void request13();
    virtual void request14();
    virtual void request15();
    virtual void request16();
    virtual void request17();
    virtual void request18();
    virtual void request19();
    virtual void request20();
    virtual void request21();
    virtual void request22();
    virtual void request23();
    virtual void request24();
    virtual void request25();
    virtual void request26();
    virtual void request27();
    virtual void request28();
    virtual void request29();
    virtual void request30();
    virtual void request31();
    virtual void request32();
    virtual void request33();
    virtual void request34();
    virtual void request35();
    virtual void request36();
    virtual void request37();
    virtual void request38();
    virtual void request39();
    virtual void request40();
    virtual void request41();
    virtual void request42();
    virtual void request43();
    virtual void request44();
    virtual void request45();
    virtual void request46();
    virtual void request47();
    virtual void request48();
    virtual void request49();
    virtual void request50();
    virtual void request51();
    virtual void request52();
    virtual void request53();
    virtual void request54();
    virtual void request55();
    virtual void request56();
    virtual void request57();
    virtual void request58();
    virtual void request59();
    virtual void request60();
    virtual void request61();
    virtual void request62();
    virtual void request63();
    virtual void request64();
    virtual void request65();
    virtual void request66();
    virtual void request67();
    virtual void request68();
    virtual void request69();
    virtual void request70();
    virtual void request71();
    virtual void request72();
    virtual void request73();
    virtual void request74();
    virtual void request75();
    virtual void request76();
    virtual void request77();
    virtual void request78();
    virtual void request79();
    virtual void request80();
    virtual void request81();
    virtual void request82();
    virtual void request83();
    virtual void request84();
    virtual void request85();
    virtual void request86();
    virtual void request87();
    virtual void request88();
    virtual void request89();
    virtual void request90();
    virtual void request91();
    virtual void request92();
    virtual void request93();
    virtual void request94();
    virtual void request95();
    virtual void request96();
    virtual void request97();
    virtual void request98();
    virtual void request99();
    virtual void request100();
    virtual void request101();
    virtual void request102();
    virtual void request103();
    virtual void request104();
    virtual void request105();
    virtual void request106();
    virtual void request107();
    virtual void request108();
    virtual void request109();
    virtual void request110();
    virtual void request111();
    virtual void request112();
    virtual void request113();
    virtual void request114();
    virtual void request115();
    virtual void request116();
    virtual void request117();
    virtual void request118();
    virtual void request119();
    virtual void request120();
    virtual void request121();

private:
    char m_4[612];
};

class CHBObject {
public:
    virtual ~CHBObject();

private:
    char m_4[16];
};

class CSGNavAppEventListener {
public:
    virtual ~CSGNavAppEventListener();
    virtual void onEvent();

private:
    char m_4[12];
};

class IMapViewZoomListener {
public:
    virtual ~IMapViewZoomListener();
    virtual void onZoom();
};

class IMapViewRegionListener {
public:
    virtual ~IMapViewRegionListener();
    virtual void onRegion();
};

class IMapViewInputListener {
public:
    virtual ~IMapViewInputListener();
    virtual void onInput0();
    virtual void onInput1();
    virtual void onInput2();
    virtual void onInput3();
    virtual void onInput4();
    virtual void onInput5();
    virtual void onInput6();
};

class IMapViewTimeListener {
public:
    virtual void onTime();
};

class CGMapWindowClient {
public:
    virtual ~CGMapWindowClient();
};

class CGMapController {
public:
    virtual ~CGMapController();
};

class CGMapLayer {
public:
    virtual void draw();
    virtual ~CGMapLayer();
};

class CGMapViewState {
public:
    ~CGMapViewState();
};

class CGMapTimeoutListener {
public:
    ~CGMapTimeoutListener();

private:
    char m_0[4];
};

void releaseTimer(void *timer) __asm__("FUN_08105bf0");

class CGMapViewImpl : public CGMapViewImplBase,
                      public CHBObject,
                      public CSGNavAppEventListener,
                      public IMapViewZoomListener,
                      public IMapViewRegionListener,
                      public IMapViewInputListener,
                      public IMapViewTimeListener,
                      public CGMapWindowClient {
public:
    virtual ~CGMapViewImpl();

private:
    CGMapController *m_camera;
    CGMapController *m_zoom;
    CGMapController *m_region;
    CGMapLayer *m_routes;
    CGMapLayer *m_symbols;
    CGMapController *m_messages;
    CGMapController *m_traces;
    CGMapController *m_input;
    CGMapViewState *m_state;
    CGMapController *m_commands;
    int m_712;
    CHBList<double> m_zoomLevels;
    void *m_timer;
    CGMapTimeoutListener m_timeout;
};

CGMapViewImpl::~CGMapViewImpl()
{
    delete m_commands;
    delete m_zoom;
    delete m_region;
    delete m_symbols;
    delete m_messages;
    delete m_traces;
    delete m_input;
    delete m_camera;
    delete m_routes;
    if (m_timer)
        releaseTimer(m_timer);
    delete m_state;
}
