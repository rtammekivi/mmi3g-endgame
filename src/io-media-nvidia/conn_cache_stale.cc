/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>

struct INvSocket;

struct cs_ent {
    INvSocket *sock;
    unsigned addr;
    int flag;
    bool stale;
};

struct INvConnectionCache {
    virtual void c0() = 0;
};

struct INvConnectionCacheFactory {
    struct CNvConnectionCache : virtual INvConnectionCache {
        std::vector<cs_ent> v;
        void c0();
        int GetIsConnectionStale(const INvSocket *s, bool &stale);
        int SetIsConnectionStaleByAddress(unsigned addr, bool stale);
        int SetIsConnectionStaleBySocket(const INvSocket *s, bool stale);
    };
};

__asm__(".global FUN_08274740\n.set FUN_08274740, _ZN25INvConnectionCacheFactory18CNvConnectionCache20GetIsConnectionStaleEPK9INvSocketRb\n"
        ".global FUN_082747c0\n.set FUN_082747c0, _ZN25INvConnectionCacheFactory18CNvConnectionCache29SetIsConnectionStaleByAddressEjb\n"
        ".global FUN_08274820\n.set FUN_08274820, _ZN25INvConnectionCacheFactory18CNvConnectionCache28SetIsConnectionStaleBySocketEPK9INvSocketb");

int INvConnectionCacheFactory::CNvConnectionCache::GetIsConnectionStale(const INvSocket *s, bool &stale)
{
    int hr = 0x8000000a;
    stale = true;
    for (unsigned i = 0; i < v.size(); i++) {
        if (v[i].sock == s) {
            stale = v[i].stale;
            hr = 0;
        }
    }
    return hr;
}

int INvConnectionCacheFactory::CNvConnectionCache::SetIsConnectionStaleByAddress(unsigned addr, bool stale)
{
    int hr = 0x8000000a;
    for (unsigned i = 0; i < v.size(); i++) {
        if (v[i].addr == addr) {
            v[i].stale = stale;
            hr = 0;
        }
    }
    return hr;
}

int INvConnectionCacheFactory::CNvConnectionCache::SetIsConnectionStaleBySocket(const INvSocket *s, bool stale)
{
    int hr = 0x8000000a;
    for (unsigned i = 0; i < v.size(); i++) {
        if (v[i].sock == s) {
            v[i].stale = stale;
            hr = 0;
            break;
        }
    }
    return hr;
}
