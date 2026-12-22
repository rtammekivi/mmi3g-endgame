/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#pragma interface

struct SCarKombiEvent {
    int m_event[5];
    int m_type;
};

class CCarKombiEventHandler {
public:
    virtual void handler0();
    virtual void handler1();
    virtual void processEvent(const SCarKombiEvent &event) __asm__("FUN_0884dbcc");
    virtual void handler3();
    virtual void handler4();
    virtual void handler5();
    virtual void handler6();
    virtual void handler7();
    virtual void handler8();
    virtual void handler9();
    virtual void handler10();
    virtual void handler11();
    virtual void handler12();
    virtual void handler13();
    virtual void handler14();
    virtual void handler15();
    virtual void handler16();
    virtual void handler17();
    virtual void handler18();
    virtual void handler19();
    virtual void handler20();
    virtual void handler21();
    virtual void handler22();
    virtual void handler23();
    virtual void handler24();
    virtual void handler25();
    virtual void handler26();
    virtual void handler27();
    virtual void handler28();
    virtual void handler29();
    virtual void handler30();
    virtual void handler31();
    virtual void handler32();
    virtual void handler33();
    virtual void handler34();
    virtual void handler35();
    virtual void handler36();
    virtual void handler37();
    virtual void handler38();
    virtual void handler39();
    virtual void handler40();
    virtual void handler41();
    virtual void handler42();
    virtual void setupReceived(const SCarKombiEvent &event);
    virtual void setupFailed(const SCarKombiEvent &event);
    virtual void connectionChanged(const SCarKombiEvent &event, int connected);
};

void CCarKombiEventHandler::processEvent(const SCarKombiEvent &event)
{
    switch (event.m_type) {
    case 11:
        setupReceived(event);
        break;
    case 12:
        setupFailed(event);
        break;
    case 1:
        connectionChanged(event, 0);
        break;
    case 4:
        connectionChanged(event, 1);
        break;
    }
}
