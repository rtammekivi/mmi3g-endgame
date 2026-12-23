/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN25CHBDmsAdministrationProxyC1Eii=0x08f5a6cc _ZTV25CHBDmsAdministrationProxy=0x0992ff68 */
#include "CHBString.h"

const int *administrationAttributeInfo() __asm__("FUN_08f5a670");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

class CHBAttributeFlag {
public:
    CHBAttributeFlag() : m_value(0) {}

private:
    int m_value;
};

class CHBDmsAdministrationProxy : public CHBClient {
public:
    CHBDmsAdministrationProxy(int a, int b);
    virtual ~CHBDmsAdministrationProxy();

private:
    int m_100;
    int m_104;
    int m_108[5];
    int m_128;
    CHBString m_132;
    int m_136;
    CHBAttributeFlag m_140;
    CHBString m_144;
};

CHBDmsAdministrationProxy::CHBDmsAdministrationProxy(int a, int b)
    : CHBClient(a, b, 26, administrationAttributeInfo(), &m_104, &m_108)
{
}
