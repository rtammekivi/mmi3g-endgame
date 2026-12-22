/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CMoipHostName {
public:
    CMoipHostName(const char *name) { assign(name); }
    void assign(const char *name) __asm__("FUN_08078040");

    char *m_text;
};

class CMoipAddress {
public:
    void construct(short port, const CMoipHostName &service, const CMoipHostName &host) __asm__("FUN_08182680");
    void destroy() __asm__("FUN_081826d4");
};

extern CMoipAddress localMoipAddress __asm__("d_09a75948");
extern const char serviceMoip[] __asm__("s_09402988");
extern const char hostLocal[] __asm__("s_09402990");

void staticInitMoipAddress(int initialize, int priority) __asm__("FUN_08182554");

void staticInitMoipAddress(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
    {
        CMoipHostName service(serviceMoip);
        CMoipHostName host(hostLocal);
        localMoipAddress.construct(10200, service, host);
    }
    if (int now = priority == 0xffff && initialize == 0)
        localMoipAddress.destroy();
}
