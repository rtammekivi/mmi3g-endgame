/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CHBAllocatednwEj=0x0807e738 _ZN18CPBluetoothDevicesC1EPvS0_=0x085d15b8 _ZN20CPBluetoothComponentC1EPvS0_S0_=0x085d18d8 _ZN18CPBluetoothRequestC1EPv=0x085d1704 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBAllocated {
public:
    void *operator new(unsigned size) throw();
};

class CPBluetoothComponent;

class CPBluetoothDevices : public CHBAllocated {
public:
    CPBluetoothDevices(void *proxy, void *process);
    void *client() const { return m_client; }
    void connect(CPBluetoothComponent *component) __asm__("FUN_08f8317c");

private:
    int m_0[4];
    void *m_client;
    int m_20[14];
};

class CPBluetoothComponent : public CHBAllocated {
public:
    CPBluetoothComponent(void *proxy, void *process, void *client);

private:
    int m_0[27];
};

class CPBluetoothRequest : public CHBAllocated {
public:
    CPBluetoothRequest(void *client);

private:
    int m_0[16];
};

class CPBluetoothFactory {
public:
    virtual ~CPBluetoothFactory();
    virtual int createComponents() __asm__("FUN_085d1328");
    virtual void destroyComponents();

private:
    void *m_proxy;
    void *m_process;
    CPBluetoothDevices *m_devices;
    CPBluetoothComponent *m_component;
    CPBluetoothRequest *m_request;
};

extern const CHBTraceInfo traceCreateComponents __asm__("d_09ce178c");
extern const char sFile[] __asm__("s_0958bbf0");
extern const char sCreateFailed[] __asm__("s_0958bc08");

int CPBluetoothFactory::createComponents()
{
    CHBTrace trace(&traceCreateComponents);
    m_devices = new CPBluetoothDevices(m_proxy, m_process);
    if (m_devices == 0) {
        hbAssertFailed(43, sFile);
    } else {
        void *client = m_devices->client();
        m_component = new CPBluetoothComponent(m_proxy, m_process, client);
        if (m_component == 0)
            hbAssertFailed(46, sFile);
        m_devices->connect(m_component);
        void *requestClient = m_devices->client();
        m_request = new CPBluetoothRequest(requestClient);
        if (m_request == 0)
            hbAssertFailed(51, sFile);
    }
    if (m_devices == 0 || m_component == 0 || m_request == 0) {
        trace.error(sCreateFailed);
        destroyComponents();
        return 0;
    }
    return 1;
}
