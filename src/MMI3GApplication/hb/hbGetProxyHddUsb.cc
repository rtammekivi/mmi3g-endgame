/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

typedef void *(*ProxyCreate)(const char *, const char *);

void *hbGetProxy(const char *interface, const char *name, ProxyCreate create, int major, int minor)
    __asm__("FUN_0809323c");

void *hbGetProxyMajor(const char *interface, const char *name, ProxyCreate create, int major, int minor)
    __asm__("FUN_08094160");

extern const char s_HddMgrInt[] __asm__("s_0954f948");
extern const char s_0955331c[] __asm__("s_0955331c");
extern const char s_0955444c[] __asm__("s_0955444c");
extern const char s_USBSDC[] __asm__("s_0971b7c0");

void *createHddMgrIntProxy(const char *, const char *) __asm__("FUN_0852c510");
void *createProxy085382d4(const char *, const char *) __asm__("FUN_085382d4");
void *createProxy0853ff3c(const char *, const char *) __asm__("FUN_0853ff3c");
void *createUSBSDCProxy(const char *, const char *) __asm__("FUN_089be118");

void *getHddMgrIntProxy(const char *name) __asm__("FUN_0852bc30");
void *getHddMgrIntProxyV0(const char *name) __asm__("FUN_0852bc5c");
void *getHddMgrIntProxyMajor(const char *name, int major) __asm__("FUN_0852bc88");
void *getProxy08537ff8(const char *name) __asm__("FUN_08537ff8");
void *getProxy0853fc4c(const char *name) __asm__("FUN_0853fc4c");
void *getUSBSDCProxy(const char *name) __asm__("FUN_089bdbdc");

void *getHddMgrIntProxy(const char *name)
{
    return hbGetProxy(s_HddMgrInt, name, createHddMgrIntProxy, 1, 1);
}

void *getHddMgrIntProxyV0(const char *name)
{
    return hbGetProxy(s_HddMgrInt, name, createHddMgrIntProxy, 0, 1);
}

void *getHddMgrIntProxyMajor(const char *name, int major)
{
    return hbGetProxyMajor(s_HddMgrInt, name, createHddMgrIntProxy, major, 1);
}

void *getProxy08537ff8(const char *name)
{
    return hbGetProxy(s_0955331c, name, createProxy085382d4, 1, 1);
}

void *getProxy0853fc4c(const char *name)
{
    return hbGetProxy(s_0955444c, name, createProxy0853ff3c, 1, 1);
}

void *getUSBSDCProxy(const char *name)
{
    return hbGetProxy(s_USBSDC, name, createUSBSDCProxy, 1, 1);
}
