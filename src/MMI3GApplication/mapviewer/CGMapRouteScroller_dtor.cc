/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CGMapEventListenerD2Ev=0x080857fc _ZN16CGMapScrollTimerD1Ev=0x08094ab4 _ZN18CGMapRouteScrollerD0Ev=0x0935d9c8 _ZTV18CGMapRouteScroller=0x09a169b8 _ZdlPv=0x0807e414 */
#pragma interface

class CGMapEventListener {
public:
    virtual ~CGMapEventListener();

private:
    char m_listener[20];
};

class CGMapScrollTimer {
public:
    ~CGMapScrollTimer();

private:
    int m_timer;
};

class CGMapRouteScroller : public CGMapEventListener {
public:
    virtual ~CGMapRouteScroller();

private:
    CGMapScrollTimer m_timer;
};

CGMapRouteScroller::~CGMapRouteScroller()
{
}
