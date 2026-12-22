/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class StreamValueA {
public:
    StreamValueA &operator=(const StreamValueA &other) __asm__("FUN_0807d6b4");

private:
    int m_0;
};

class StreamMessage {
public:
    const int &v56() const { return m_56; }
    const StreamValueA &v60() const { return m_60; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    StreamValueA m_60;
};

class CPStreamProxy {
public:
    void handleMessage(const StreamMessage &message) __asm__("FUN_08706bdc");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[108];
    int m_108;
    StreamValueA m_112;
};

void CPStreamProxy::handleMessage(const StreamMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000) {
                m_108 = message.v56();
                m_112 = message.v60();
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
