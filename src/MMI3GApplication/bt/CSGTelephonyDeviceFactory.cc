/* cflags: -gcc=3.4 -fcheck-new -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN25CSGTelephonyDeviceConfigAC1Ev=0x086f14d4 _ZN25CSGTelephonyDeviceConfigBC1Ev=0x086f1394 _ZN18CSGTelephonyDeviceC1EP24CSGTelephonyDeviceConfig=0x0849e08c */
class CSGTelephonyDeviceConfig {
public:
    virtual ~CSGTelephonyDeviceConfig();
};

class CSGTelephonyDeviceConfigA : public CSGTelephonyDeviceConfig {
public:
    CSGTelephonyDeviceConfigA();
};

class CSGTelephonyDeviceConfigB : public CSGTelephonyDeviceConfig {
public:
    CSGTelephonyDeviceConfigB();
};

typedef void (*CComponentDestroyFn)(CSGTelephonyDeviceConfig *config);

class C_093d5154 {
public:
    virtual ~C_093d5154();

    CComponentDestroyFn m_destroy;
    int m_8;
    CSGTelephonyDeviceConfig *m_config;
    int m_16;
};

class CSGTelephonyDevice : public C_093d5154 {
public:
    CSGTelephonyDevice(CSGTelephonyDeviceConfig *config);

private:
    char m_20[0xa68];
};

void destroyTelephonyDeviceConfigA(CSGTelephonyDeviceConfig *config) __asm__("FUN_0804f518");
void destroyTelephonyDeviceConfigB(CSGTelephonyDeviceConfig *config) __asm__("FUN_0804f58c");

C_093d5154 *createTelephonyDeviceA() __asm__("FUN_0804f534");
C_093d5154 *createTelephonyDeviceA()
{
    CSGTelephonyDeviceConfig *config = new CSGTelephonyDeviceConfigA;
    CSGTelephonyDevice *device = new CSGTelephonyDevice(config);
    device->m_destroy = destroyTelephonyDeviceConfigA;
    device->m_config = config;
    return device;
}

C_093d5154 *createTelephonyDeviceB() __asm__("FUN_0804f5a8");
C_093d5154 *createTelephonyDeviceB()
{
    CSGTelephonyDeviceConfig *config = new CSGTelephonyDeviceConfigB;
    CSGTelephonyDevice *device = new CSGTelephonyDevice(config);
    device->m_destroy = destroyTelephonyDeviceConfigB;
    device->m_config = config;
    return device;
}
