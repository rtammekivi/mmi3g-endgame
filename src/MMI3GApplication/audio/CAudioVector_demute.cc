/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

class CAudioNotifier {
public:
    void notify(const int &source, const int &sink, const unsigned short &result) __asm__("FUN_08380d10");
    unsigned short connect(const int &source, const int &sink) __asm__("FUN_08381088");
    void demute(const int &source, int sink) { notify(source, sink, connect(source, sink)); }
};

class CAudioVector {
public:
    void demute(int source) __asm__("FUN_0837dedc");

private:
    int m_0[13];
    CAudioNotifier *m_notifier;
};

void CAudioVector::demute(int source)
{
    m_notifier->notify(source, 0, m_notifier->connect(source, 0));
    m_notifier->notify(source, 3, m_notifier->connect(source, 3));
    m_notifier->notify(source, 4, m_notifier->connect(source, 4));
    m_notifier->notify(source, 5, m_notifier->connect(source, 5));
    m_notifier->notify(source, 6, m_notifier->connect(source, 6));
    m_notifier->notify(source, 13, m_notifier->connect(source, 13));
    m_notifier->notify(source, 7, m_notifier->connect(source, 7));
    m_notifier->notify(source, 20, m_notifier->connect(source, 20));
    m_notifier->notify(source, 11, m_notifier->connect(source, 11));
    m_notifier->notify(source, 10, m_notifier->connect(source, 10));
    m_notifier->notify(source, 8, m_notifier->connect(source, 8));
    m_notifier->notify(source, 9, m_notifier->connect(source, 9));
    m_notifier->notify(source, 35, m_notifier->connect(source, 35));
    m_notifier->notify(source, 1, m_notifier->connect(source, 1));
    m_notifier->notify(source, 2, m_notifier->connect(source, 2));
    m_notifier->notify(source, 21, m_notifier->connect(source, 21));
    m_notifier->notify(source, 22, m_notifier->connect(source, 22));
}
