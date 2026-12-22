/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#pragma interface

struct SAudioConnection {
    int m_id;
    int m_state;
};

class CAudioSourceRegistry {
public:
    virtual void registry0();
    virtual void registry1();
    virtual void registry2();
    virtual void registry3();
    virtual void registry4();
    virtual void modeChanged();
    void reset() __asm__("FUN_08f7eb64");
    void setMode(int mode) __asm__("FUN_08f7eb8e");

private:
    int m_registry[50];
    SAudioConnection m_source;
    SAudioConnection m_sink;
    int m_state[12];
    int m_pending;
    int m_unused;
    int m_active;
    int m_requested;
};

void CAudioSourceRegistry::reset()
{
    m_sink.m_id = 0;
    m_sink.m_state = 0;
    m_source.m_id = 0;
    m_source.m_state = 0;
    m_pending = 0;
    m_active = 0;
    m_requested = 0;
}

void CAudioSourceRegistry::setMode(int mode)
{
    m_source.m_id = mode;
    modeChanged();
}
