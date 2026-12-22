/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d8d44");

struct CSPHSwdlLoggingValue184 {
    int m_0[4];
};

struct CSPHSwdlLoggingValue200 {
    int m_0[4];
};

struct CSPHSwdlLoggingValue224 {
    int m_0;
};

struct CSPHSwdlLoggingValue228 {
    int m_0;
};

struct CSPHSwdlLoggingValue236 {
    int m_0;
};

struct CSPHSwdlLoggingValue244 {
    int m_0[4];
};

struct CSPHSwdlLoggingValue268 {
    int m_0[4];
};

struct CSPHSwdlLoggingValue284 {
    int m_0[4];
};

struct CSPHSwdlLoggingValue300 {
    int m_0[4];
};

struct CSPHSwdlLoggingValue320 {
    int m_0;
};

struct CSPHSwdlLoggingValue324 {
    int m_0;
};

struct CSPHSwdlLoggingValue328 {
    int m_0;
};

class CSPHSwdlLoggingClientBaseBroker {
public:
    int m_0[25];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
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
    int m_180;
    CSPHSwdlLoggingValue184 m_184;
    CSPHSwdlLoggingValue200 m_200;
    unsigned short m_216;
    char m_218[2];
    int m_220;
    CSPHSwdlLoggingValue224 m_224;
    CSPHSwdlLoggingValue228 m_228;
    int m_232;
    CSPHSwdlLoggingValue236 m_236;
    int m_240;
    CSPHSwdlLoggingValue244 m_244;
    int m_260;
    unsigned short m_264;
    char m_266[2];
    CSPHSwdlLoggingValue268 m_268;
    CSPHSwdlLoggingValue284 m_284;
    CSPHSwdlLoggingValue300 m_300;
    int m_316;
    CSPHSwdlLoggingValue320 m_320;
    CSPHSwdlLoggingValue324 m_324;
    CSPHSwdlLoggingValue328 m_328;
    char m_332;
    char m_333[3];
    int m_336;
};

class CSPHSwdlLoggingClientBase {
public:
    virtual ~CSPHSwdlLoggingClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08722cc8");
    virtual void vf3(int id);
    virtual void vf4(const CSPHSwdlLoggingValue184 &value184, const CSPHSwdlLoggingValue200 &value200);
    virtual void vf5(int id);
    virtual void vf6(unsigned short value216);
    virtual void vf7(int id);
    virtual void vf8(int id);
    virtual void vf9(int value220, const CSPHSwdlLoggingValue224 &value224, const CSPHSwdlLoggingValue228 &value228, int value232, const CSPHSwdlLoggingValue236 &value236, int value240, const CSPHSwdlLoggingValue244 &value244, int value260, unsigned short value264, const CSPHSwdlLoggingValue268 &value268);
    virtual void vf10(int id);
    virtual void vf11(const CSPHSwdlLoggingValue284 &value284, const CSPHSwdlLoggingValue300 &value300);
    virtual void vf12(int id);
    virtual void vf13(int value316, const CSPHSwdlLoggingValue320 &value320, const CSPHSwdlLoggingValue324 &value324, const CSPHSwdlLoggingValue328 &value328, char value332, int value336);
    virtual void vf14(int id);

private:
    int m_4[4];
    CSPHSwdlLoggingClientBaseBroker *m_broker;
    int m_24;
};

void CSPHSwdlLoggingClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(177, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    switch (id) {
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x3:
            vf8(id);
            break;
        case 0x1:
            vf3(id);
            break;
        case 0x5:
            vf12(id);
            break;
        case 0x4:
            vf10(id);
            break;
        case 0x2:
            vf7(id);
            break;
        case 0x0:
            vf5(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_112;
                const int &first = m_broker->m_220;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_116;
                const CSPHSwdlLoggingValue224 &second = m_broker->m_224;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_120;
                const CSPHSwdlLoggingValue228 &third = m_broker->m_228;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_124;
                const int &fourth = m_broker->m_232;
                valid = valid && fourthState == 2;
                int fifthState = m_broker->m_128;
                const CSPHSwdlLoggingValue236 &fifth = m_broker->m_236;
                valid = valid && fifthState == 2;
                int sixthState = m_broker->m_132;
                const int &sixth = m_broker->m_240;
                valid = valid && sixthState == 2;
                int seventhState = m_broker->m_136;
                const CSPHSwdlLoggingValue244 &seventh = m_broker->m_244;
                valid = valid && seventhState == 2;
                int eighthState = m_broker->m_140;
                const int &eighth = m_broker->m_260;
                valid = valid && eighthState == 2;
                int ninthState = m_broker->m_176;
                const unsigned short &ninth = m_broker->m_264;
                valid = valid && ninthState == 2;
                int tenthState = m_broker->m_180;
                const CSPHSwdlLoggingValue268 &tenth = m_broker->m_268;
                valid = valid && tenthState == 2;
                if (valid) {
                    vf9(first, second, third, fourth, fifth, sixth, seventh, eighth, ninth, tenth);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const CSPHSwdlLoggingValue184 &first = m_broker->m_184;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_104;
                const CSPHSwdlLoggingValue200 &second = m_broker->m_200;
                valid = valid && secondState == 2;
                if (valid) {
                    vf4(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_152;
                const int &first = m_broker->m_316;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_156;
                const CSPHSwdlLoggingValue320 &second = m_broker->m_320;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_160;
                const CSPHSwdlLoggingValue324 &third = m_broker->m_324;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_164;
                const CSPHSwdlLoggingValue328 &fourth = m_broker->m_328;
                valid = valid && fourthState == 2;
                int fifthState = m_broker->m_168;
                const char &fifth = m_broker->m_332;
                valid = valid && fifthState == 2;
                int sixthState = m_broker->m_172;
                const int &sixth = m_broker->m_336;
                valid = valid && sixthState == 2;
                if (valid) {
                    vf13(first, second, third, fourth, fifth, sixth);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_148;
                const CSPHSwdlLoggingValue284 &first = m_broker->m_284;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_144;
                const CSPHSwdlLoggingValue300 &second = m_broker->m_300;
                valid = valid && secondState == 2;
                if (valid) {
                    vf11(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_108;
                const unsigned short &first = m_broker->m_216;
                valid = valid && firstState == 2;
                if (valid) {
                    vf6(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf14(code);
        break;
    }
}
