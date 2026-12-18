/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct Listener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void notify(void *a);
};
extern Listener nullListener __asm__("d_080806a8");
int check(void *list, Listener *l, void *a) __asm__("FUN_0805d930");

struct Owner {
    void *m_0;
    char m_4[48];
    void *m_list;
    char m_56[4];
    Listener *m_listener;
    void send(int a, int b, int c) __asm__("FUN_08051420");
    void notifyA() __asm__("FUN_080514e0");
    void notifyB() __asm__("FUN_0805152c");
};

void Owner::notifyA()
{
    void *a = m_0;
    if (a && m_listener && m_listener != &nullListener) {
        m_listener->notify(a);
        send(64, 258, 0);
    }
}

void Owner::notifyB()
{
    void *a = m_0;
    if (a && m_listener && m_listener != &nullListener && check(m_list, m_listener, a))
        send(64, 256, 0);
}
