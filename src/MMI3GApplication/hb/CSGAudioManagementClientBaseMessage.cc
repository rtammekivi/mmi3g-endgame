/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09936edc");

static inline bool isValid(const int &state) { return state == 2; }

struct CSGAudioManagementValue100 { int m_0; };
struct CSGAudioManagementValue104 { int m_0[3]; };
struct CSGAudioManagementValue116 { int m_0[3]; };
struct CSGAudioManagementValue128 { int m_0[3]; };
struct CSGAudioManagementValue140 { int m_0[3]; };
struct CSGAudioManagementValue152 { int m_0[3]; };
struct CSGAudioManagementValue164 { int m_0[3]; };
struct CSGAudioManagementValue176 { int m_0[3]; };
struct CSGAudioManagementValue188 { int m_0[7]; };
struct CSGAudioManagementValue280 { int m_0; };
struct CSGAudioManagementValue288 { int m_0; };
struct CSGAudioManagementValue296 { int m_0; };

enum CSGAudioManagementState {
    cSGAudioManagementStateMax = 0x7fffffff
};

class CSGAudioManagementClientBaseBroker {
public:
    int m_0[25];
    CSGAudioManagementValue100 m_100;
    CSGAudioManagementValue104 m_104;
    CSGAudioManagementValue116 m_116;
    CSGAudioManagementValue128 m_128;
    CSGAudioManagementValue140 m_140;
    CSGAudioManagementValue152 m_152;
    CSGAudioManagementValue164 m_164;
    CSGAudioManagementValue176 m_176;
    CSGAudioManagementValue188 m_188;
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
    int m_256;
    int m_260;
    int m_264;
    int m_268;
    int m_272;
    int m_276;
    CSGAudioManagementValue280 m_280;
    unsigned char m_284;
    unsigned char m_285;
    unsigned char m_286;
    unsigned char m_287;
    CSGAudioManagementValue288 m_288;
    unsigned char m_292;
    unsigned char m_293[3];
    CSGAudioManagementValue296 m_296;
};

class CSGAudioManagementClientBase {
public:
    virtual ~CSGAudioManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08f811a8");
    virtual void vf3(const CSGAudioManagementValue100 &v, const CSGAudioManagementState &s);
    virtual void vf4(const CSGAudioManagementValue104 &v, const CSGAudioManagementState &s);
    virtual void vf5(const CSGAudioManagementValue116 &v, const CSGAudioManagementState &s);
    virtual void vf6(const CSGAudioManagementValue128 &v, const CSGAudioManagementState &s);
    virtual void vf7(const CSGAudioManagementValue140 &v, const CSGAudioManagementState &s);
    virtual void vf8(const CSGAudioManagementValue152 &v, const CSGAudioManagementState &s);
    virtual void vf9(const CSGAudioManagementValue164 &v, const CSGAudioManagementState &s);
    virtual void vf10(const CSGAudioManagementValue176 &v, const CSGAudioManagementState &s);
    virtual void vf11(const CSGAudioManagementValue188 &v, const CSGAudioManagementState &s);
    virtual void vf12(int id);
    virtual void vf13(int id);
    virtual void vf14(int id);
    virtual void vf15(int id);
    virtual void vf16(const CSGAudioManagementValue280 &v0, unsigned char v1, unsigned char v2, unsigned char v3);
    virtual void vf17(int id);
    virtual void vf18(int id);
    virtual void vf19(const CSGAudioManagementValue288 &v0, unsigned char v1, unsigned char v2, unsigned char v3);
    virtual void vf20(int id);
    virtual void vf21(int id);
    virtual void vf22(int id);
    virtual void vf23(int id);
    virtual void vf24(const CSGAudioManagementValue280 &v0, const CSGAudioManagementValue288 &v1);
    virtual void vf25(const CSGAudioManagementValue280 &v0, const CSGAudioManagementValue288 &v1);
    virtual void vf26(const CSGAudioManagementValue280 &v0, const CSGAudioManagementValue288 &v1);
    virtual void vf27(const CSGAudioManagementValue280 &v0, const CSGAudioManagementValue288 &v1);
    virtual void vf28(const CSGAudioManagementValue280 &v0, const CSGAudioManagementValue288 &v1, const CSGAudioManagementValue296 &v2);
    virtual void vf29(int id);
    virtual void vf30(int id);
    virtual void vf31(int id);
    virtual void vf32(int id);
    virtual void vf33(int id);
    virtual void vf34(int id);
    virtual void vf35(int id);
    virtual void vf36(int id);
    virtual void vf37(int id);
    virtual void vf38(int id);
    virtual void vf39(int id);
    virtual void vf40(int id);
    virtual void vf41(int id);
    virtual void vf42(int id);
    virtual void vf43(int id);
    virtual void vf44(int id);
    virtual void vf45(int id);
    virtual void vf46(int id);
    virtual void vf47(int id);
    virtual void vf48(int id);
    virtual void vf49(int id);
    virtual void vf50(int id);
    virtual void vf51(int id);
    virtual void vf52(int code);

private:
    int m_4[4];
    CSGAudioManagementClientBaseBroker *m_broker;
    int m_24;
};

void CSGAudioManagementClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(414, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGAudioManagementState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000005:
            value = (CSGAudioManagementState)m_broker->m_236;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000007:
            value = (CSGAudioManagementState)m_broker->m_244;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000000:
            value = (CSGAudioManagementState)m_broker->m_216;
            vf5(m_broker->m_116, value);
            break;
        case 0xc0000001:
            value = (CSGAudioManagementState)m_broker->m_220;
            vf6(m_broker->m_128, value);
            break;
        case 0xc0000002:
            value = (CSGAudioManagementState)m_broker->m_224;
            vf7(m_broker->m_140, value);
            break;
        case 0xc0000003:
            value = (CSGAudioManagementState)m_broker->m_228;
            vf8(m_broker->m_152, value);
            break;
        case 0xc0000004:
            value = (CSGAudioManagementState)m_broker->m_232;
            vf9(m_broker->m_164, value);
            break;
        case 0xc0000006:
            value = (CSGAudioManagementState)m_broker->m_240;
            vf10(m_broker->m_176, value);
            break;
        case 0xc0000008:
            value = (CSGAudioManagementState)m_broker->m_248;
            vf11(m_broker->m_188, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0xd:
            vf44(id);
            break;
        case 0xa:
            vf40(id);
            break;
        case 0x10:
            vf48(id);
            break;
        case 0x7:
            vf36(id);
            break;
        case 0x13:
            vf32(id);
            break;
        case 0xe:
            vf42(id);
            break;
        case 0xb:
            vf38(id);
            break;
        case 0x11:
            vf46(id);
            break;
        case 0x17:
            vf23(id);
            break;
        case 0x20:
            vf18(id);
            break;
        case 0x1f:
            vf15(id);
            break;
        case 0x15:
            vf49(id);
            break;
        case 0x8:
            vf34(id);
            break;
        case 0x5:
            vf30(id);
            break;
        case 0xc:
            vf43(id);
            break;
        case 0x9:
            vf39(id);
            break;
        case 0xf:
            vf47(id);
            break;
        case 0x6:
            vf35(id);
            break;
        case 0x12:
            vf31(id);
            break;
        case 0x4:
            vf22(id);
            break;
        case 0x18:
            vf12(id);
            break;
        case 0x1:
            vf17(id);
            break;
        case 0x0:
            vf14(id);
            break;
        case 0x3:
            vf21(id);
            break;
        case 0x2:
            vf20(id);
            break;
        case 0x16:
            vf51(id);
            break;
        case 0x1d:
            vf41(id);
            break;
        case 0x1c:
            vf37(id);
            break;
        case 0x1e:
            vf45(id);
            break;
        case 0x14:
            vf50(id);
            break;
        case 0x1b:
            vf33(id);
            break;
        case 0x1a:
            vf29(id);
            break;
        case 0x19:
            vf13(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_256;
                const CSGAudioManagementValue288 &v0 = m_broker->m_288;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_268;
                const unsigned char &v1 = m_broker->m_284;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_272;
                const unsigned char &v2 = m_broker->m_285;
                valid = valid && isValid(s2);
                int s3 = m_broker->m_276;
                const unsigned char &v3 = m_broker->m_292;
                valid = valid && isValid(s3);
                if (valid) {
                    vf19(v0, v1, v2, v3);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_252;
                const CSGAudioManagementValue280 &v0 = m_broker->m_280;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_268;
                const unsigned char &v1 = m_broker->m_284;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_272;
                const unsigned char &v2 = m_broker->m_285;
                valid = valid && isValid(s2);
                int s3 = m_broker->m_264;
                const unsigned char &v3 = m_broker->m_286;
                valid = valid && isValid(s3);
                if (valid) {
                    vf16(v0, v1, v2, v3);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_252;
                const CSGAudioManagementValue280 &v0 = m_broker->m_280;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_256;
                const CSGAudioManagementValue288 &v1 = m_broker->m_288;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_260;
                const CSGAudioManagementValue296 &v2 = m_broker->m_296;
                valid = valid && isValid(s2);
                if (valid) {
                    vf28(v0, v1, v2);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_252;
                const CSGAudioManagementValue280 &v0 = m_broker->m_280;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_256;
                const CSGAudioManagementValue288 &v1 = m_broker->m_288;
                valid = valid && isValid(s1);
                if (valid) {
                    vf26(v0, v1);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_252;
                const CSGAudioManagementValue280 &v0 = m_broker->m_280;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_256;
                const CSGAudioManagementValue288 &v1 = m_broker->m_288;
                valid = valid && isValid(s1);
                if (valid) {
                    vf24(v0, v1);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_252;
                const CSGAudioManagementValue280 &v0 = m_broker->m_280;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_256;
                const CSGAudioManagementValue288 &v1 = m_broker->m_288;
                valid = valid && isValid(s1);
                if (valid) {
                    vf25(v0, v1);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_252;
                const CSGAudioManagementValue280 &v0 = m_broker->m_280;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_256;
                const CSGAudioManagementValue288 &v1 = m_broker->m_288;
                valid = valid && isValid(s1);
                if (valid) {
                    vf27(v0, v1);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf52(code);
        break;
    }
}
