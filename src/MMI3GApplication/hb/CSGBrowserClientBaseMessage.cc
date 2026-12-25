/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09930ddc");

static inline bool isValid(const int &state) { return state == 2; }

struct CSGBrowserValue100 { int m_0[2]; };
struct CSGBrowserValue108 { int m_0[2]; };

struct CSGBrowserValue180 { int m_0; };
struct CSGBrowserValue184 { int m_0; };
struct CSGBrowserValue196 { int m_0; };
struct CSGBrowserValue204 { int m_0; };
struct CSGBrowserValue208 { int m_0; };
struct CSGBrowserValue212 { int m_0; };
struct CSGBrowserValue232 { int m_0; };

enum CSGBrowserState {
    cSGBrowserStateMax = 0x7fffffff
};

class CSGBrowserClientBaseBroker {
public:
    int m_0[25];
    CSGBrowserValue100 m_100;
    CSGBrowserValue108 m_108;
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
    CSGBrowserValue180 m_180;
    CSGBrowserValue184 m_184;
    int m_188;
    int m_192;
    CSGBrowserValue196 m_196;
    int m_200;
    CSGBrowserValue204 m_204;
    CSGBrowserValue208 m_208;
    CSGBrowserValue212 m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    CSGBrowserValue232 m_232;
};

class CSGBrowserClientBase {
public:
    virtual ~CSGBrowserClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08f68374");
    virtual void vf3(const CSGBrowserValue100 &v, const CSGBrowserState &s);
    virtual void vf4(const CSGBrowserValue108 &v, const CSGBrowserState &s);
    virtual void vf5(int id);
    virtual void vf6(const CSGBrowserValue180 &v0);
    virtual void vf7(int id);
    virtual void vf8(const CSGBrowserValue184 &v0);
    virtual void vf9(int id);
    virtual void vf10();
    virtual void vf11(int id);
    virtual void vf12();
    virtual void vf13(int id);
    virtual void vf14(int id);
    virtual void vf15(int v0);
    virtual void vf16(int id);
    virtual void vf17();
    virtual void vf18(int id);
    virtual void vf19(int v0);
    virtual void vf20(int id);
    virtual void vf21(int id);
    virtual void vf22(int id);
    virtual void vf23(int id);
    virtual void vf24(int id);
    virtual void vf25(const CSGBrowserValue196 &v0, int v1, const CSGBrowserValue204 &v2);
    virtual void vf26(int id);
    virtual void vf27(const CSGBrowserValue208 &v0);
    virtual void vf28(int id);
    virtual void vf29(int id);
    virtual void vf30(int id);
    virtual void vf31(int id);
    virtual void vf32(int id);
    virtual void vf33(const CSGBrowserValue212 &v0);
    virtual void vf34(int id);
    virtual void vf35(int id);
    virtual void vf36(int v0);
    virtual void vf37(int id);
    virtual void vf38(int id);
    virtual void vf39(int id);
    virtual void vf40(int id);
    virtual void vf41(int id);
    virtual void vf42(int v0);
    virtual void vf43(int id);
    virtual void vf44(int id);
    virtual void vf45(int id);
    virtual void vf46(int id);
    virtual void vf47(int id);
    virtual void vf48(int v0);
    virtual void vf49(int id);
    virtual void vf50(int id);
    virtual void vf51(int id);
    virtual void vf52(int id);
    virtual void vf53(int id);
    virtual void vf54(int v0);
    virtual void vf55(int id);
    virtual void vf56(int id);
    virtual void vf57(const CSGBrowserValue232 &v0);
    virtual void vf58(int id);
    virtual void vf59(int id);
    virtual void vf60(int id);
    virtual void vf61(int code);

private:
    int m_4[4];
    CSGBrowserClientBaseBroker *m_broker;
    int m_24;
};

void CSGBrowserClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(461, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGBrowserState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSGBrowserState)m_broker->m_116;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSGBrowserState)m_broker->m_120;
            vf4(m_broker->m_108, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x1c:
            vf9(id);
            break;
        case 0x21:
            vf5(id);
            break;
        case 0x1e:
            vf7(id);
            break;
        case 0xf:
            vf11(id);
            break;
        case 0x10:
            vf13(id);
            break;
        case 0x1b:
            vf14(id);
            break;
        case 0x1d:
            vf20(id);
            break;
        case 0x12:
            vf16(id);
            break;
        case 0x20:
            vf18(id);
            break;
        case 0x14:
            vf21(id);
            break;
        case 0x13:
            vf22(id);
            break;
        case 0x26:
            vf23(id);
            break;
        case 0x23:
            vf24(id);
            break;
        case 0xe:
            vf26(id);
            break;
        case 0x19:
            vf28(id);
            break;
        case 0x15:
            vf29(id);
            break;
        case 0x16:
            vf30(id);
            break;
        case 0x3:
            vf31(id);
            break;
        case 0xd:
            vf32(id);
            break;
        case 0x0:
            vf34(id);
            break;
        case 0x1f:
            vf35(id);
            break;
        case 0x7:
            vf37(id);
            break;
        case 0x5:
            vf38(id);
            break;
        case 0x4:
            vf39(id);
            break;
        case 0x6:
            vf40(id);
            break;
        case 0xb:
            vf41(id);
            break;
        case 0x17:
            vf43(id);
            break;
        case 0xc:
            vf44(id);
            break;
        case 0x18:
            vf45(id);
            break;
        case 0x1:
            vf46(id);
            break;
        case 0x22:
            vf47(id);
            break;
        case 0x25:
            vf49(id);
            break;
        case 0x1a:
            vf50(id);
            break;
        case 0x9:
            vf51(id);
            break;
        case 0xa:
            vf52(id);
            break;
        case 0x27:
            vf53(id);
            break;
        case 0x24:
            vf55(id);
            break;
        case 0x8:
            vf56(id);
            break;
        case 0x28:
            vf60(id);
            break;
        case 0x2:
            vf58(id);
            break;
        case 0x11:
            vf59(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_156;
                const CSGBrowserValue180 &v0 = m_broker->m_180;
                valid = valid && isValid(s0);
                if (valid) {
                    vf6(v0);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_148;
                const CSGBrowserValue184 &v0 = m_broker->m_184;
                valid = valid && isValid(s0);
                if (valid) {
                    vf8(v0);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                vf10();
                handled = true;
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                vf12();
                handled = true;
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_140;
                const int &v0 = m_broker->m_188;
                valid = valid && isValid(s0);
                if (valid) {
                    vf15(v0);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                vf17();
                handled = true;
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_144;
                const int &v0 = m_broker->m_192;
                valid = valid && isValid(s0);
                if (valid) {
                    vf19(v0);
                    handled = true;
                }
            }
            break;
        case 0x8000000d:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_164;
                const CSGBrowserValue196 &v0 = m_broker->m_196;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_168;
                const int &v1 = m_broker->m_200;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_172;
                const CSGBrowserValue204 &v2 = m_broker->m_204;
                valid = valid && isValid(s2);
                if (valid) {
                    vf25(v0, v1, v2);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_132;
                const CSGBrowserValue208 &v0 = m_broker->m_208;
                valid = valid && isValid(s0);
                if (valid) {
                    vf27(v0);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const CSGBrowserValue212 &v0 = m_broker->m_212;
                valid = valid && isValid(s0);
                if (valid) {
                    vf33(v0);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_152;
                const int &v0 = m_broker->m_216;
                valid = valid && isValid(s0);
                if (valid) {
                    vf36(v0);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_124;
                const int &v0 = m_broker->m_220;
                valid = valid && isValid(s0);
                if (valid) {
                    vf42(v0);
                    handled = true;
                }
            }
            break;
        case 0x8000000c:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_160;
                const int &v0 = m_broker->m_224;
                valid = valid && isValid(s0);
                if (valid) {
                    vf48(v0);
                    handled = true;
                }
            }
            break;
        case 0x8000000e:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_176;
                const int &v0 = m_broker->m_228;
                valid = valid && isValid(s0);
                if (valid) {
                    vf54(v0);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_136;
                const CSGBrowserValue232 &v0 = m_broker->m_232;
                valid = valid && isValid(s0);
                if (valid) {
                    vf57(v0);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf61(code);
        break;
    }
}
