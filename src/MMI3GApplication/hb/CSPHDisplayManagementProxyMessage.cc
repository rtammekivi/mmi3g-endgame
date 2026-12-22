/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct DisplayManagementReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern DisplayManagementReplyMap replyMap __asm__("d_09d80a80");

class DisplayManagementMessage {
public:
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const int &v76() const { return m_76; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
};

class CSPHDisplayManagementProxy {
public:
    void handleMessage(const DisplayManagementMessage &message) __asm__("FUN_0917bc0c");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[140];
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
};

void CSPHDisplayManagementProxy::handleMessage(const DisplayManagementMessage &message)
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
            case 0x80000002:
                m_140 = message.v56();
                m_144 = message.v60();
                m_148 = message.v64();
                break;
            case 0x80000003:
                m_152 = message.v68();
                m_156 = message.v72();
                break;
            case 0x80000000:
                m_140 = message.v56();
                m_156 = message.v72();
                break;
            case 0x80000001:
                m_140 = message.v56();
                m_156 = message.v72();
                break;
            case 0x80000004:
                m_156 = message.v72();
                m_160 = message.v76();
                break;
            case 0x80000005:
                m_140 = message.v56();
                m_164 = message.v80();
                break;
            case 0x80000006:
                m_140 = message.v56();
                m_168 = message.v84();
                break;
            case 0x80000007:
                m_140 = message.v56();
                m_172 = message.v88();
                break;
            case 0x80000008:
                m_140 = message.v56();
                m_176 = message.v92();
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
