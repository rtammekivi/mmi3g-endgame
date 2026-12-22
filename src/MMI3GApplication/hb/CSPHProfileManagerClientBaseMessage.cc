/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d8ba8");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPHProfileManagerValue100 {
    int m_0;
};

struct CSPHProfileManagerValue104 {
    int m_0;
};

struct CSPHProfileManagerValue108 {
    int m_0[10];
};

struct CSPHProfileManagerValue148 {
    int m_0;
};

struct CSPHProfileManagerValue152 {
    int m_0;
};

struct CSPHProfileManagerValue156 {
    int m_0;
};

struct CSPHProfileManagerValue160 {
    int m_0;
};

struct CSPHProfileManagerValue164 {
    int m_0;
};

struct CSPHProfileManagerValue168 {
    int m_0;
};

struct CSPHProfileManagerValue172 {
    int m_0;
};

struct CSPHProfileManagerValue256 {
    int m_0;
};

struct CSPHProfileManagerValue260 {
    int m_0;
};

enum CSPHProfileManagerState {
    cSPHProfileManagerStateMax = 0x7fffffff
};

class CSPHProfileManagerClientBaseBroker {
public:
    int m_0[25];
    CSPHProfileManagerValue100 m_100;
    CSPHProfileManagerValue104 m_104;
    CSPHProfileManagerValue108 m_108;
    CSPHProfileManagerValue148 m_148;
    CSPHProfileManagerValue152 m_152;
    CSPHProfileManagerValue156 m_156;
    CSPHProfileManagerValue160 m_160;
    CSPHProfileManagerValue164 m_164;
    CSPHProfileManagerValue168 m_168;
    CSPHProfileManagerValue172 m_172;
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
    int m_252;
    CSPHProfileManagerValue256 m_256;
    CSPHProfileManagerValue260 m_260;
    int m_264;
    int m_268;
    int m_272;
    int m_276;
    int m_280;
    int m_284;
    int m_288;
    int m_292;
};

class CSPHProfileManagerClientBase {
public:
    virtual ~CSPHProfileManagerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0919e5b4");
    virtual void vf3(const CSPHProfileManagerValue100 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf4(const CSPHProfileManagerValue104 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf5(const CSPHProfileManagerValue108 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf6(const CSPHProfileManagerValue148 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf7(const CSPHProfileManagerValue152 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf8(const CSPHProfileManagerValue156 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf9(const CSPHProfileManagerValue160 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf10(const CSPHProfileManagerValue164 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf11(const CSPHProfileManagerValue168 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf12(const CSPHProfileManagerValue172 &value1, const CSPHProfileManagerState &state, int value3);
    virtual void vf13(const CSPHProfileManagerValue256 &value1);
    virtual void vf14(int id);
    virtual void vf15(const CSPHProfileManagerValue260 &value1, int value2);
    virtual void vf16(int id);
    virtual void vf17(const CSPHProfileManagerValue260 &value1, int value2);
    virtual void vf18(const CSPHProfileManagerValue260 &value1, int value2, int value3, int value4);
    virtual void vf19(int value1, const CSPHProfileManagerValue256 &value2, int value3);
    virtual void vf20(int id);
    virtual void vf21(const CSPHProfileManagerValue260 &value1);
    virtual void vf22(int id);
    virtual void vf23(const CSPHProfileManagerValue260 &value1);
    virtual void vf24(int id);
    virtual void vf25(const CSPHProfileManagerValue260 &value1);
    virtual void vf26(int id);
    virtual void vf27(const CSPHProfileManagerValue260 &value1);
    virtual void vf28(int id);
    virtual void vf29(const CSPHProfileManagerValue260 &value1);
    virtual void vf30(int id);
    virtual void vf31(int id);
    virtual void vf32(int id);
    virtual void vf33(const CSPHProfileManagerValue260 &value1);
    virtual void vf34(int id);
    virtual void vf35(int value1, int value2, int value3);
    virtual void vf36(int id);
    virtual void vf37(int id);

private:
    int m_4[4];
    CSPHProfileManagerClientBaseBroker *m_broker;
    int m_24;
};

void CSPHProfileManagerClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(325, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHProfileManagerState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHProfileManagerState)m_broker->m_176;
            vf3(m_broker->m_100, value, id);
            break;
        case 0xc0000001:
            value = (CSPHProfileManagerState)m_broker->m_180;
            vf4(m_broker->m_104, value, id);
            break;
        case 0xc0000002:
            value = (CSPHProfileManagerState)m_broker->m_184;
            vf5(m_broker->m_108, value, id);
            break;
        case 0xc0000003:
            value = (CSPHProfileManagerState)m_broker->m_188;
            vf6(m_broker->m_148, value, id);
            break;
        case 0xc0000004:
            value = (CSPHProfileManagerState)m_broker->m_192;
            vf7(m_broker->m_152, value, id);
            break;
        case 0xc0000005:
            value = (CSPHProfileManagerState)m_broker->m_196;
            vf8(m_broker->m_156, value, id);
            break;
        case 0xc0000006:
            value = (CSPHProfileManagerState)m_broker->m_200;
            vf9(m_broker->m_160, value, id);
            break;
        case 0xc0000007:
            value = (CSPHProfileManagerState)m_broker->m_204;
            vf10(m_broker->m_164, value, id);
            break;
        case 0xc0000008:
            value = (CSPHProfileManagerState)m_broker->m_208;
            vf11(m_broker->m_168, value, id);
            break;
        case 0xc0000009:
            value = (CSPHProfileManagerState)m_broker->m_212;
            vf12(m_broker->m_172, value, id);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x6:
            vf28(id);
            break;
        case 0x0:
            vf14(id);
            break;
        case 0xb:
            vf36(id);
            break;
        case 0x9:
            vf34(id);
            break;
        case 0x8:
            vf32(id);
            break;
        case 0x7:
            vf16(id);
            break;
        case 0x3:
            vf24(id);
            break;
        case 0x2:
            vf20(id);
            break;
        case 0xa:
            vf31(id);
            break;
        case 0x5:
            vf30(id);
            break;
        case 0x1:
            vf22(id);
            break;
        case 0x4:
            vf26(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf29(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_216;
                const int &first = m_broker->m_280;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_220;
                const CSPHProfileManagerValue256 &second = m_broker->m_256;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_228;
                const int &third = m_broker->m_264;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf19(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_244;
                const int &second = m_broker->m_268;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_248;
                const int &third = m_broker->m_272;
                valid = valid && isValid(thirdState);
                int fourthState = m_broker->m_252;
                const int &fourth = m_broker->m_276;
                valid = valid && isValid(fourthState);
                if (valid) {
                    vf18(first, second, third, fourth);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_228;
                const int &second = m_broker->m_264;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf15(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_232;
                const int &first = m_broker->m_284;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_236;
                const int &second = m_broker->m_288;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_240;
                const int &third = m_broker->m_292;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf35(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf33(first);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_220;
                const CSPHProfileManagerValue256 &first = m_broker->m_256;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf13(first);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_228;
                const int &second = m_broker->m_264;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf17(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf25(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf21(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf23(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_224;
                const CSPHProfileManagerValue260 &first = m_broker->m_260;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf27(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf37(code);
        break;
    }
}
