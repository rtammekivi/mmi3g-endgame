/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct SMediaBaseEvent {
    int m_0[7];
    unsigned id;
};

class CPMMEMediaBase {
public:
#define SLOTS(n) virtual void slot##n##0(); virtual void slot##n##1(); virtual void slot##n##2(); virtual void slot##n##3(); \
    virtual void slot##n##4(); virtual void slot##n##5(); virtual void slot##n##6(); virtual void slot##n##7(); \
    virtual void slot##n##8(); virtual void slot##n##9();
    SLOTS(0) SLOTS(1) SLOTS(2) SLOTS(3)
#undef SLOTS
    virtual void onTrackSessions();
    void onEvent(const SMediaBaseEvent &event) __asm__("FUN_0879e174");
    void onMediaList(const SMediaBaseEvent &event) __asm__("FUN_0879dcb8");
    void onDeviceList(const SMediaBaseEvent &event) __asm__("FUN_0879dfb0");
};

void CPMMEMediaBase::onEvent(const SMediaBaseEvent &event)
{
    switch (event.id) {
    case 0xc0000000:
        onMediaList(event);
        break;
    case 0xc0000002:
        onDeviceList(event);
        break;
    case 0xc0000004:
        onTrackSessions();
        break;
    }
}
