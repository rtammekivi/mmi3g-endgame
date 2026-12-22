/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CHBThreadDescriptionC1Etiiitt=0x0804d37c _ZN23CHBComponentDescriptionC1EPKcRK16CHBThreadAddressiiitt=0x0804d3ac _ZN16CHBThreadAddressC1ERKS_=0x08073d42 */

class CHBThreadDescription {
public:
    CHBThreadDescription(unsigned short thread, int timeout, int priority, int stackSize, unsigned short component,
                         unsigned short events);

private:
    unsigned short m_thread;
    int m_timeout;
    int m_priority;
    int m_stackSize;
    unsigned short m_component;
    unsigned short m_events;
};

CHBThreadDescription::CHBThreadDescription(unsigned short thread, int timeout, int priority, int stackSize,
                                           unsigned short component, unsigned short events)
    : m_thread(thread), m_timeout(timeout), m_priority(static_cast<unsigned char>(priority)), m_stackSize(stackSize),
      m_component(component), m_events(events)
{
}

class CHBThreadAddress {
public:
    CHBThreadAddress(const CHBThreadAddress &other);

private:
    int m_process;
    unsigned short m_thread;
};

class CHBComponentDescription {
public:
    CHBComponentDescription(const char *name, const CHBThreadAddress &address, int interface, int a, int b,
                            unsigned short first, unsigned short count);

private:
    const char *m_name;
    CHBThreadAddress m_address;
    int m_interface;
    int m_16;
    int m_20;
    unsigned short m_first;
    unsigned short m_count;
};

CHBComponentDescription::CHBComponentDescription(const char *name, const CHBThreadAddress &address, int interface,
                                                 int a, int b, unsigned short first, unsigned short count)
    : m_name(name), m_address(address), m_interface(interface), m_16(a), m_20(b), m_first(first), m_count(count)
{
}
