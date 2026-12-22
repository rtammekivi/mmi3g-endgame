/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct VCardReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern VCardReplyMap replyMap __asm__("d_09d8147c");

class VCardMessage {
public:
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    int m_60;
};

class CSPVCardProxy {
public:
    void handleMessage(const VCardMessage &message) __asm__("FUN_091c8520");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[108];
    int m_108;
    int m_112;
};

void CSPVCardProxy::handleMessage(const VCardMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    unsigned request = id;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_108 = message.v56();
                m_112 = message.v60();
                break;
            case 0x80000001:
                m_112 = message.v60();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = replyMap.m_ids[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_40);
}
