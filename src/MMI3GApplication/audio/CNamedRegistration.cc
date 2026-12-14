/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CNamedRegistrationD1Ev=0x083897b0 _ZN18CNamedRegistrationD0Ev=0x083897ec _ZTV18CNamedRegistration=0x094e51dc _ZdlPv=0x0807e414 _ZN8CRegNameD1Ev=0x08077774 */
#pragma interface

struct CRegName {
    char *m_data;
    ~CRegName();
};

void unregisterName(char *name) __asm__("FUN_0838dbb8");

class CNamedRegistration {
public:
    virtual ~CNamedRegistration();

    int m_registered;
    CRegName m_name;
};

CNamedRegistration::~CNamedRegistration()
{
    if (m_registered)
        unregisterName(m_name.m_data + 17);
}
