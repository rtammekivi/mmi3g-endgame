/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 */
#include "CHBString.h"

extern const char sCloseDatabase[] __asm__("s_09681134");

struct SAddressBookDatabaseListener {
    int m_0[5];
};

class CAddressBookDatabaseClient {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int execute(SAddressBookDatabaseListener *listener, const CHBString &statement, int a, int b, int c);
};

class CAddressBookDatabase {
public:
    void closeDatabase(const CHBString &name) __asm__("FUN_0887c544");

    char m_0[0x168];
    SAddressBookDatabaseListener m_listener;
    char m_17c[0x1a0 - 0x17c];
    CAddressBookDatabaseClient *m_client;
    char m_1a4[0x1b8 - 0x1a4];
    int m_request;
    char m_1bc[0x56c - 0x1bc];
    CHBString m_name;
};

void CAddressBookDatabase::closeDatabase(const CHBString &name)
{
    m_name = name;
    m_request = m_client->execute(&m_listener, CHBString(sCloseDatabase), 0, 0, 0);
}
