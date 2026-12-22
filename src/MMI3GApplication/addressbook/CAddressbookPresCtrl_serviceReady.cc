/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZNK20CAddressbookPresCtrl14isServiceReadyEv=0x0887b294 */

class CAdbServiceAttribute {
public:
    int get() const { return m_value; }

private:
    int m_value;
};

class CAdbServiceProxy {
public:
    int m_0[30];
    CAdbServiceAttribute m_available;
    int m_124[5];
    int m_state;
};

class CAddressbookPresCtrl {
public:
    bool isServiceReady() const;

private:
    int m_0[81];
    CAdbServiceProxy *m_service;
};

bool CAddressbookPresCtrl::isServiceReady() const
{
    CAdbServiceProxy *service = m_service;
    int state = service->m_state;
    int available = service->m_available.get();
    bool ready = false;
    if (state == 2) {
        if (available)
            ready = true;
    }
    return ready;
}
