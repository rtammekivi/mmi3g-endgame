/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGNavDevLogDev.h"

class CGNavDevMostHandler {
public:
    CGNavDevMostHandler();
    virtual ~CGNavDevMostHandler();
    virtual void processEvent(const CGNavDevMostEvent &event);

private:
    int m_4[3];
};

class CGNavDevLogDevListener : public CGNavDevMostHandler {
public:
    void start() __asm__("FUN_08da15a4");
    virtual void processEvent(const CGNavDevMostEvent &event) __asm__("FUN_08da15dc");

private:
    CGNavDevLogDev *m_logDev;
    int m_isConnected;
};

void CGNavDevLogDevListener::start()
{
    m_logDev->devices().most()->connect();
    m_logDev->devices().most()->attach(this);
}
