/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CHBComponentDescriptionC1EPKcRK16CHBThreadAddressiiitt=0x0804378c _ZN16CHBThreadAddressC1ERKS_=0x0804c9ca */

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
