/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class RequestMessage {
public:
    const short &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    short m_56;
    int m_60;
    int m_64;
};

class CPRequestProxy {
public:
    void handleMessage(const RequestMessage &message) __asm__("FUN_08705c94");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[112];
    short m_112;
    int m_116;
    int m_120;
};

void CPRequestProxy::handleMessage(const RequestMessage &message)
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
                m_112 = message.v56();
                m_116 = message.v60();
                m_120 = message.v64();
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
