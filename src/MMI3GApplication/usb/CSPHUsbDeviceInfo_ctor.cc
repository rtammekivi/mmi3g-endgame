/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSPHUsbDeviceInfoC1Ev=0x085df9e8 _ZN21CSPHUsbDeviceInfoStubC2Ev=0x085f9b98 _ZN9CHBObjectC2Ev=0x08075388 _ZTV17CSPHUsbDeviceInfo=0x09592f60 */
class CSPHUsbDeviceInfoStub {
public:
    CSPHUsbDeviceInfoStub();
    virtual ~CSPHUsbDeviceInfoStub();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();

private:
    int m_4[26];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CSPHUsbDeviceInfo : public CSPHUsbDeviceInfoStub, public CHBObject {
public:
    CSPHUsbDeviceInfo();
    virtual ~CSPHUsbDeviceInfo();
};

CSPHUsbDeviceInfo::CSPHUsbDeviceInfo()
{
}
