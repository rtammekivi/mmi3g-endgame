/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x0807e738 _ZN21CGHydraInterfaceEventC1Ev=0x08c8a38c */
class CHBEventTarget;

struct SGHydraInterfaceEventData {
    void set(int type, int id, int parameter, int value)
    {
        m_type = type;
        m_parameter = parameter;
        m_id = id;
        m_value = value;
    }

    int m_type;
    int m_id;
    int m_parameter;
    int m_value;
};

class CGHydraInterfaceEvent {
public:
    CGHydraInterfaceEvent();
    virtual ~CGHydraInterfaceEvent();
    virtual void dispatch(CHBEventTarget *target);
    virtual void send();

    static void send(int type, int parameter, int id, int value, CHBEventTarget *const target) __asm__("FUN_08c89910");

    CHBEventTarget *m_target;
    int m_8[3];
    SGHydraInterfaceEventData m_data;
};

void CGHydraInterfaceEvent::send(int type, int parameter, int id, int value, CHBEventTarget *const target)
{
    CGHydraInterfaceEvent *event = new CGHydraInterfaceEvent;
    event->m_data.set(type, id, parameter, value);
    event->m_target = target;
    event->send();
}
