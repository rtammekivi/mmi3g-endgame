/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class IRouteEvent {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int getValue();
};

class CRouteFlags {
public:
    void set(int flag) __asm__("FUN_0820236c");

private:
    int m_values[4];
};

class CRouteEventSender {
public:
    void send(IRouteEvent *event) __asm__("FUN_0822097c");
    int isRequested(int flag) __asm__("FUN_08202600");

private:
    int m_values[1407];
    int m_value;
    int m_values2[64];
    CRouteFlags m_flags;
};

void CRouteEventSender::send(IRouteEvent *event)
{
    if (isRequested(44)) {
        m_value = event->getValue();
        m_flags.set(44);
    } else if (isRequested(43)) {
        m_value = event->getValue();
        m_flags.set(43);
    }
}
