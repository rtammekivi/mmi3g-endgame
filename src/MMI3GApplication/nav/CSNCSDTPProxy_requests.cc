/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBProxy.h"

struct CSNCSDTPRequestValues {
    void setChannel(const unsigned short &channel) { m_channel = channel; }
    void setFirst(const unsigned short &first) { m_first = first; }
    void setSecond(const unsigned short &second) { m_second = second; }

    char m_0[6];
    unsigned short m_channel;
    int m_8[8];
    unsigned short m_first;
    unsigned short m_second;
};

class CSNCSDTPRequest : public CHBProxyMessage {
public:
    CSNCSDTPRequestValues m_values;
};

class CSNCSDTPProxy : public CHBProxy {
public:
    void requestRange(unsigned short channel, unsigned short first, unsigned short second) __asm__("FUN_08e4bca8");

private:
    CSNCSDTPRequest *createRequest(int kind) __asm__("FUN_08e4bbec");
    void send(CSNCSDTPRequest *request) __asm__("FUN_08093164");
};

void CSNCSDTPProxy::requestRange(const unsigned short channel, const unsigned short first, const unsigned short second)
{
    CSNCSDTPRequest *request = createRequest(3);
    request->m_values.setChannel(channel);
    request->m_values.setFirst(first);
    request->m_values.setSecond(second);
    send(request);
}
