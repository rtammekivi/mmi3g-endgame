/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "CNavDatabaseAccess.h"
#include "CWhereAmI.h"

class CWhereAmIListener {
public:
    void finish(int result) __asm__("FUN_0820db34");
};

class CWhereAmIServer {
public:
    void execute(const CWhereAmIRequest &request, CWhereAmIListener *listener) __asm__("FUN_0820db44");

private:
    int m_0;
    CWhereAmI m_whereAmI;
    int m_6620[14];
    CNavDatabaseAccess m_access;
};

void CWhereAmIServer::execute(const CWhereAmIRequest &request, CWhereAmIListener *listener)
{
    CNavDatabaseAccess *access = &m_access;
    if (access->acquire()) {
        lowerCalculationPriority();
        m_whereAmI.compute((CEngineControl *)access, request, listener);
    } else {
        listener->finish(-1);
    }
}
