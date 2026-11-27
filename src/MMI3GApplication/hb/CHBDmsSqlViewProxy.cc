/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBDmsStatementInfo.h"

class CHBDmsSqlClientView;

struct CHBDmsSelectRequest {
    char m_0[52];
    int m_id;
    char m_56[40];
    CHBDmsStatementInfo m_info;
};

struct CHBProcess;

class CHBDmsSqlViewProxy {
public:
    int select(CHBDmsSqlClientView *client, CHBDmsStatementInfo &info) __asm__("FUN_08f5f594");

private:
    void attach(unsigned event, int id, void *owner) __asm__("FUN_08094130");
    CHBDmsSelectRequest *createRequest(int id) __asm__("FUN_08f5f284");
    void send(CHBDmsSelectRequest *request) __asm__("FUN_08093164");

    char m_0[16];
    int m_requestId;
};

typedef CHBDmsSqlViewProxy *(*CHBDmsSqlViewProxyCreate)(const char *key, const CHBProcess &process);

extern const char interfaceDmsSql[] __asm__("s_099305dc");
CHBDmsSqlViewProxy *createDmsSqlViewProxy(const char *key, const CHBProcess &process) __asm__("FUN_08f5fc6c");
CHBDmsSqlViewProxy *hbGetProxy(const char *interface, const char *name, CHBDmsSqlViewProxyCreate create, int fatal,
                               int persistent) __asm__("FUN_0809323c");
CHBDmsSqlViewProxy *hbDmsSqlViewProxy(const char *name) __asm__("FUN_08f5f1cc");

CHBDmsSqlViewProxy *hbDmsSqlViewProxy(const char *name)
{
    return hbGetProxy(interfaceDmsSql, name, createDmsSqlViewProxy, 1, 1);
}

int CHBDmsSqlViewProxy::select(CHBDmsSqlClientView *client, CHBDmsStatementInfo &info)
{
    attach(0x80000000, ++m_requestId, client);
    CHBDmsSelectRequest *request = createRequest(2);
    request->m_info = info;
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}
