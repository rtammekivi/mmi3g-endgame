/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d9048");

struct CSPHSwdlProgressValue100 {
    int m_0[2];
};

struct CSPHSwdlProgressValue108 {
    int m_0[5];
};

struct CSPHSwdlProgressValue128 {
    int m_0;
};

struct CSPHSwdlProgressValue132 {
    int m_0[4];
};

struct CSPHSwdlProgressValue148 {
    int m_0;
};

struct CSPHSwdlProgressValue152 {
    int m_0[4];
};

struct CSPHSwdlProgressValue256 {
    int m_0;
};

struct CSPHSwdlProgressValue260 {
    int m_0;
};

struct CSPHSwdlProgressValue268 {
    int m_0;
};

struct CSPHSwdlProgressValue272 {
    int m_0;
};

struct CSPHSwdlProgressValue276 {
    int m_0;
};

struct CSPHSwdlProgressValue292 {
    int m_0;
};

enum CSPHSwdlProgressState {
    cSPHSwdlProgressStateMax = 0x7fffffff
};

class CSPHSwdlProgressClientBaseBroker {
public:
    int m_0[25];
    CSPHSwdlProgressValue100 m_100;
    CSPHSwdlProgressValue108 m_108;
    CSPHSwdlProgressValue128 m_128;
    CSPHSwdlProgressValue132 m_132;
    CSPHSwdlProgressValue148 m_148;
    CSPHSwdlProgressValue152 m_152;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    int m_200;
    int m_204;
    int m_208;
    int m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    int m_232;
    int m_236;
    int m_240;
    int m_244;
    int m_248;
    unsigned char m_252;
    char m_253[3];
    CSPHSwdlProgressValue256 m_256;
    CSPHSwdlProgressValue260 m_260;
    char m_264;
    char m_265[3];
    CSPHSwdlProgressValue268 m_268;
    CSPHSwdlProgressValue272 m_272;
    CSPHSwdlProgressValue276 m_276;
    char m_280;
    char m_281[3];
    int m_284;
    int m_288;
    CSPHSwdlProgressValue292 m_292;
};

class CSPHSwdlProgressClientBase {
public:
    virtual ~CSPHSwdlProgressClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_087258e0");
    virtual void vf3(const CSPHSwdlProgressValue100 &value100, const CSPHSwdlProgressState &state);
    virtual void vf4(const CSPHSwdlProgressValue108 &value108, const CSPHSwdlProgressState &state);
    virtual void vf5(const CSPHSwdlProgressValue128 &value128, const CSPHSwdlProgressState &state);
    virtual void vf6(const CSPHSwdlProgressValue132 &value132, const CSPHSwdlProgressState &state);
    virtual void vf7(const CSPHSwdlProgressValue148 &value148, const CSPHSwdlProgressState &state);
    virtual void vf8(const CSPHSwdlProgressValue152 &value152, const CSPHSwdlProgressState &state);
    virtual void vf9(int id);
    virtual void vf10(int value244, int value248, unsigned char value252, const CSPHSwdlProgressValue256 &value256);
    virtual void vf11(const CSPHSwdlProgressValue260 &value260, char value264, const CSPHSwdlProgressValue268 &value268);
    virtual void vf12(const CSPHSwdlProgressValue272 &value272, const CSPHSwdlProgressValue276 &value276, char value280, int value284, int value288, const CSPHSwdlProgressValue292 &value292);
    virtual void vf13(const CSPHSwdlProgressValue272 &value272, const CSPHSwdlProgressValue276 &value276);
    virtual void vf14(int id);
    virtual void vf15(int id);

private:
    int m_4[4];
    CSPHSwdlProgressClientBaseBroker *m_broker;
    int m_24;
};

void CSPHSwdlProgressClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(189, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHSwdlProgressState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHSwdlProgressState)m_broker->m_168;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSPHSwdlProgressState)m_broker->m_172;
            vf4(m_broker->m_108, value);
            break;
        case 0xc0000002:
            value = (CSPHSwdlProgressState)m_broker->m_176;
            vf5(m_broker->m_128, value);
            break;
        case 0xc0000003:
            value = (CSPHSwdlProgressState)m_broker->m_180;
            vf6(m_broker->m_132, value);
            break;
        case 0xc0000004:
            value = (CSPHSwdlProgressState)m_broker->m_184;
            vf7(m_broker->m_148, value);
            break;
        case 0xc0000005:
            value = (CSPHSwdlProgressState)m_broker->m_188;
            vf8(m_broker->m_152, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf9(id);
            break;
        case 0x1:
            vf14(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_208;
                const CSPHSwdlProgressValue260 &first = m_broker->m_260;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_212;
                const char &second = m_broker->m_264;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_240;
                const CSPHSwdlProgressValue268 &third = m_broker->m_268;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf11(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const int &first = m_broker->m_244;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_196;
                const int &second = m_broker->m_248;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_200;
                const unsigned char &third = m_broker->m_252;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_204;
                const CSPHSwdlProgressValue256 &fourth = m_broker->m_256;
                valid = valid && fourthState == 2;
                if (valid) {
                    vf10(first, second, third, fourth);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_232;
                const CSPHSwdlProgressValue272 &first = m_broker->m_272;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_236;
                const CSPHSwdlProgressValue276 &second = m_broker->m_276;
                valid = valid && secondState == 2;
                if (valid) {
                    vf13(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_232;
                const CSPHSwdlProgressValue272 &first = m_broker->m_272;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_236;
                const CSPHSwdlProgressValue276 &second = m_broker->m_276;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_216;
                const char &third = m_broker->m_280;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_220;
                const int &fourth = m_broker->m_284;
                valid = valid && fourthState == 2;
                int fifthState = m_broker->m_224;
                const int &fifth = m_broker->m_288;
                valid = valid && fifthState == 2;
                int sixthState = m_broker->m_228;
                const CSPHSwdlProgressValue292 &sixth = m_broker->m_292;
                valid = valid && sixthState == 2;
                if (valid) {
                    vf12(first, second, third, fourth, fifth, sixth);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf15(code);
        break;
    }
}
