/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN11CNavCommandC2Ev=0x08daeda0 _ZN19CNavCallbackCommandC1Ei=0x08daf050 _ZTV19CNavCallbackCommand=0x0984f788 _ZN17CNavNotifyCommandC1Ei=0x08daf0b8 _ZTV17CNavNotifyCommand=0x0984f3d0 */
#pragma interface

class CNavCommand {
public:
    CNavCommand();
    virtual ~CNavCommand();

private:
    int m_state[3];
};

class CNavCommandListener;
class CNavCommandTarget;

class CNavCallbackCommand : public CNavCommand {
public:
    CNavCallbackCommand(int context);
    virtual ~CNavCallbackCommand();

private:
    int m_context;
    CNavCommandListener *m_listener;
    CNavCommandTarget *m_target;
    void (CNavCommandTarget::*m_done)();
};

CNavCallbackCommand::CNavCallbackCommand(int context) : m_context(context), m_listener(0), m_target(0), m_done(0)
{
}

class CNavNotifyCommand : public CNavCommand {
public:
    CNavNotifyCommand(int context);
    virtual ~CNavNotifyCommand();

private:
    int m_context;
    CNavCommandListener *m_listener;
    CNavCommandTarget *m_target;
    void (CNavCommandTarget::*m_notify)();
};

CNavNotifyCommand::CNavNotifyCommand(int context) : m_context(context), m_listener(0), m_target(0), m_notify(0)
{
}
