/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CGMOSTDeviceD2Ev=0x0808f2b8 _ZN21CGMOSTSubSystemDeviceD1Ev=0x08de4a08 _ZTV21CGMOSTSubSystemDevice=0x09858464 _ZN12CGMOSTLogDevD2Ev=0x08c6ef34 _ZN21CGMOSTSubSystemLogDevD1Ev=0x08de4ac8 _ZTV21CGMOSTSubSystemLogDev=0x098584cc _ZN24CHBMOSTOverIPProxyLogDevD1Ev=0x08df2c88 _ZTV24CHBMOSTOverIPProxyLogDev=0x0985a87c */
#pragma interface

class CGMOSTDevice {
public:
    virtual ~CGMOSTDevice();

private:
    char m_state[180];
};

class CGMOSTLogDev {
public:
    virtual ~CGMOSTLogDev();

private:
    char m_state[88];
};

class CGMOSTSubSystemDevice : public CGMOSTDevice {
public:
    virtual ~CGMOSTSubSystemDevice();

private:
    int m_value184;
};

class CGMOSTSubSystemLogDev : public CGMOSTLogDev {
public:
    virtual ~CGMOSTSubSystemLogDev();

private:
    int m_value92;
};

class CHBMOSTOverIPProxyLogDev : public CGMOSTLogDev {
public:
    virtual ~CHBMOSTOverIPProxyLogDev();

private:
    int m_value92;
};

CGMOSTSubSystemDevice::~CGMOSTSubSystemDevice()
{
    m_value184 = 0;
}

CGMOSTSubSystemLogDev::~CGMOSTSubSystemLogDev()
{
    m_value92 = 0;
}

CHBMOSTOverIPProxyLogDev::~CHBMOSTOverIPProxyLogDev()
{
    m_value92 = 0;
}
