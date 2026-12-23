/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

struct CHBProcess {
    bool operator!=(const CHBProcess &other) const __asm__("FUN_08049d08");
    int m_0[2];
};

struct CHBThreadAddress {
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_080490a0");
    int m_process;
    unsigned short m_thread;
};

extern const CHBProcess hbInvalidProcess __asm__("d_080804f8");
extern const CHBThreadAddress hbInvalidAddress __asm__("d_08080504");

class CHBEvent {
public:
    virtual ~CHBEvent();
    void post(unsigned short thread) __asm__("FUN_0804eb48");
    void post(unsigned short thread, int priority) __asm__("FUN_0804eb90");

private:
    int m_4[4];
};

class CHBComponentEvent : public CHBEvent {
public:
    void send() __asm__("FUN_0804c5b0");

private:
    CHBProcess m_process;
    CHBThreadAddress m_address;
};

void CHBComponentEvent::send()
{
    if (!(m_address != hbInvalidAddress && m_process != hbInvalidProcess)) {
        hbAssertFailed(69, "CHBComponentEvent.cpp");
        post(0x7fff);
    } else {
        post(m_address.m_thread, 1);
    }
}
