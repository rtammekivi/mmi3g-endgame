/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class ProfMgrBTHSValueA {
public:
    ProfMgrBTHSValueA &operator=(const ProfMgrBTHSValueA &other) __asm__("FUN_091d137c");

private:
    int m_0;
};

struct ProfMgrBTHSReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern ProfMgrBTHSReplyMap replyMap __asm__("d_09d8160c");

class ProfMgrBTHSMessage {
public:
    const int &v56() const { return m_56; }
    const ProfMgrBTHSValueA &v60() const { return m_60; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    ProfMgrBTHSValueA m_60;
};

class CSPProfMgrBTHSProxy {
public:
    void handleMessage(const ProfMgrBTHSMessage &message) __asm__("FUN_091d1a38");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[108];
    int m_108;
    ProfMgrBTHSValueA m_112;
};

void CSPProfMgrBTHSProxy::handleMessage(const ProfMgrBTHSMessage &message)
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
            if (id == 0x80000000) {
                m_108 = message.v56();
                m_112 = message.v60();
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
