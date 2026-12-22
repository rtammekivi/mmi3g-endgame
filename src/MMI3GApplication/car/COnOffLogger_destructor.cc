/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV18COnOffClientLogger=0x099e2458 _ZN13CClientLoggerD2Ev=0x08de03c0 _ZN18COnOffClientLoggerD1Ev=0x09210594 _ZN18COnOffClientLoggerD0Ev=0x092105b4 _ZdlPv=0x0807e414 */
#pragma interface

class CClientLogger {
public:
    CClientLogger();
    virtual ~CClientLogger();
};

class COnOffClientLogger : public CClientLogger {
public:
    COnOffClientLogger();
    virtual ~COnOffClientLogger();
};

COnOffClientLogger::~COnOffClientLogger()
{
}
