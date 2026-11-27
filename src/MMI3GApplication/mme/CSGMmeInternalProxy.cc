/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSGMmeInternalProxynwEj=0x0807e738 _ZN19CSGMmeInternalProxyC1EPKcS1_=0x08452dac _ZN8CHBProxyC2EPKcS1_iPKviPv=0x080936c8 _ZTV19CSGMmeInternalProxy=0x0951bff8 */
class CHBProxy {
public:
    CHBProxy(const char *interface, const char *name, int major, const void *info, int a, void *b);
    virtual ~CHBProxy();

private:
    char m_data[96];
};

class CSGMmeInternalProxy : public CHBProxy {
public:
    CSGMmeInternalProxy(const char *interface, const char *name);
    virtual ~CSGMmeInternalProxy();
    void *operator new(unsigned size) throw();
    static const void *info() __asm__("FUN_08452d60");
};

extern const char s_SGMmeInternal[] __asm__("s_0951c014");

struct CHBProxyInfo {
    int m_version;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_count;
    const void *m_table;
};

extern const char d_0951c03c[] __asm__("d_0951c03c");
extern int s_infoDone __asm__("d_09a37868");
extern int s_methodCount __asm__("d_09a3786c");
extern const void *s_methodTable __asm__("d_09a37870");
extern CHBProxyInfo s_info __asm__("d_09cdc4c4");

CSGMmeInternalProxy *createSGMmeInternalProxy(const char *interface, const char *name) __asm__("FUN_08452df8");
CSGMmeInternalProxy *hbGetProxy(const char *interface, const char *name,
                                CSGMmeInternalProxy *(*create)(const char *, const char *), int major, int minor)
    __asm__("FUN_0809323c");
CSGMmeInternalProxy *getSGMmeInternalProxy(const char *name) __asm__("FUN_08452c68");

const void *CSGMmeInternalProxy::info()
{
    if (s_infoDone == 0) {
        s_methodTable = d_0951c03c;
        s_info.m_version = 1;
        s_info.m_4 = 0;
        s_info.m_8 = 0;
        s_info.m_c = 0;
        s_info.m_count = s_methodCount;
        s_info.m_table = d_0951c03c;
        s_info.m_10 = 0;
        s_info.m_14 = 0;
        s_infoDone = 1;
    }
    return &s_info;
}

CSGMmeInternalProxy *getSGMmeInternalProxy(const char *name)
{
    return hbGetProxy(s_SGMmeInternal, name, createSGMmeInternalProxy, 1, 1);
}

CSGMmeInternalProxy::CSGMmeInternalProxy(const char *interface, const char *name)
    : CHBProxy(interface, name, 1, info(), 0, 0)
{
}

CSGMmeInternalProxy *createSGMmeInternalProxy(const char *interface, const char *name)
{
    return new CSGMmeInternalProxy(interface, name);
}
