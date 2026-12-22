/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0997cff4");

struct CSGPersistencyAdminValue100 {
    int m_0;
};

struct CSGPersistencyAdminValue104 {
    int m_0;
};

struct CSGPersistencyAdminValue108 {
    int m_0;
};

struct CSGPersistencyAdminValue160 {
    int m_0;
};

struct CSGPersistencyAdminValue166 {
    short m_0[3];
};

struct CSGPersistencyAdminValue172 {
    int m_0[6];
};

enum CSGPersistencyAdminState {
    cSGPersistencyAdminStateMax = 0x7fffffff
};

class CSGPersistencyAdminClientBaseBroker {
public:
    int m_0[25];
    CSGPersistencyAdminValue100 m_100;
    CSGPersistencyAdminValue104 m_104;
    CSGPersistencyAdminValue108 m_108;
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
    CSGPersistencyAdminValue160 m_160;
    unsigned char m_164;
    unsigned char m_165;
    CSGPersistencyAdminValue166 m_166;
    CSGPersistencyAdminValue172 m_172;
    int m_196;
    signed char m_200;
};

class CSGPersistencyAdminClientBase {
public:
    virtual ~CSGPersistencyAdminClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0902ffd8");
    virtual void vf3(const CSGPersistencyAdminValue100 &value100, const CSGPersistencyAdminState &state);
    virtual void vf4(const CSGPersistencyAdminValue104 &value104, const CSGPersistencyAdminState &state);
    virtual void vf5(const CSGPersistencyAdminValue108 &value108, const CSGPersistencyAdminState &state);
    virtual void vf6(int id);
    virtual void vf7(int id);
    virtual void vf8(int value156);
    virtual void vf9(int id);
    virtual void vf10(int value156);
    virtual void vf11(int id);
    virtual void vf12(const CSGPersistencyAdminValue160 &value160, unsigned char value164, unsigned char value165, const CSGPersistencyAdminValue166 &value166, const CSGPersistencyAdminValue172 &value172);
    virtual void vf13(int id);
    virtual void vf14(const CSGPersistencyAdminValue160 &value160, unsigned char value164, unsigned char value165, int value156);
    virtual void vf15(int id);
    virtual void vf16(const CSGPersistencyAdminValue160 &value160, unsigned char value165, const CSGPersistencyAdminValue166 &value166, const CSGPersistencyAdminValue172 &value172);
    virtual void vf17(int id);
    virtual void vf18(const CSGPersistencyAdminValue160 &value160, unsigned char value165, int value156);
    virtual void vf19(int id);
    virtual void vf20(int value156);
    virtual void vf21(int id);
    virtual void vf22(int value156);
    virtual void vf23(int value196);
    virtual void vf24(int id);
    virtual void vf25(signed char value200);
    virtual void vf26(int id);

private:
    int m_4[4];
    CSGPersistencyAdminClientBaseBroker *m_broker;
    int m_24;
};

void CSGPersistencyAdminClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(252, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGPersistencyAdminState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000001:
            value = (CSGPersistencyAdminState)m_broker->m_116;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000000:
            value = (CSGPersistencyAdminState)m_broker->m_112;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000002:
            value = (CSGPersistencyAdminState)m_broker->m_120;
            vf5(m_broker->m_108, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x9:
            vf24(id);
            break;
        case 0x2:
            vf19(id);
            break;
        case 0x7:
            vf15(id);
            break;
        case 0x5:
            vf11(id);
            break;
        case 0x3:
            vf21(id);
            break;
        case 0x4:
            vf6(id);
            break;
        case 0x8:
            vf17(id);
            break;
        case 0x0:
            vf7(id);
            break;
        case 0x6:
            vf13(id);
            break;
        case 0x1:
            vf9(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_152;
                const signed char &first = m_broker->m_200;
                valid = valid && firstState == 2;
                if (valid) {
                    vf25(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_156;
                valid = valid && firstState == 2;
                if (valid) {
                    vf20(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_140;
                const CSGPersistencyAdminValue160 &first = m_broker->m_160;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_144;
                const unsigned char &second = m_broker->m_165;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_132;
                const CSGPersistencyAdminValue166 &third = m_broker->m_166;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_136;
                const CSGPersistencyAdminValue172 &fourth = m_broker->m_172;
                valid = valid && fourthState == 2;
                if (valid) {
                    vf16(first, second, third, fourth);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_140;
                const CSGPersistencyAdminValue160 &first = m_broker->m_160;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_128;
                const unsigned char &second = m_broker->m_164;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_144;
                const unsigned char &third = m_broker->m_165;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_132;
                const CSGPersistencyAdminValue166 &fourth = m_broker->m_166;
                valid = valid && fourthState == 2;
                int fifthState = m_broker->m_136;
                const CSGPersistencyAdminValue172 &fifth = m_broker->m_172;
                valid = valid && fifthState == 2;
                if (valid) {
                    vf12(first, second, third, fourth, fifth);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_156;
                valid = valid && firstState == 2;
                if (valid) {
                    vf22(first);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_148;
                const int &first = m_broker->m_196;
                valid = valid && firstState == 2;
                if (valid) {
                    vf23(first);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_140;
                const CSGPersistencyAdminValue160 &first = m_broker->m_160;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_144;
                const unsigned char &second = m_broker->m_165;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_124;
                const int &third = m_broker->m_156;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf18(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_156;
                valid = valid && firstState == 2;
                if (valid) {
                    vf8(first);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_140;
                const CSGPersistencyAdminValue160 &first = m_broker->m_160;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_128;
                const unsigned char &second = m_broker->m_164;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_144;
                const unsigned char &third = m_broker->m_165;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_124;
                const int &fourth = m_broker->m_156;
                valid = valid && fourthState == 2;
                if (valid) {
                    vf14(first, second, third, fourth);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_156;
                valid = valid && firstState == 2;
                if (valid) {
                    vf10(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf26(code);
        break;
    }
}
