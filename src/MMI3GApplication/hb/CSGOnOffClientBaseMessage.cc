/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095e560c");

struct CSGOnOffValue100 {
    int m_0;
};

struct CSGOnOffValue104 {
    int m_0;
};

struct CSGOnOffValue108 {
    int m_0;
};

struct CSGOnOffValue112 {
    int m_0;
};

struct CSGOnOffValue116 {
    int m_0;
};

struct CSGOnOffValue120 {
    int m_0;
};

struct CSGOnOffValue124 {
    char m_0;
};

struct CSGOnOffValue125 {
    char m_0[3];
};

struct CSGOnOffValue128 {
    int m_0;
};

struct CSGOnOffValue132 {
    int m_0;
};

struct CSGOnOffValue136 {
    int m_0;
};

struct CSGOnOffValue140 {
    int m_0;
};

struct CSGOnOffValue144 {
    int m_0;
};

struct CSGOnOffValue148 {
    int m_0;
};

struct CSGOnOffValue152 {
    char m_0;
};

struct CSGOnOffValue153 {
    char m_0[3];
};

enum CSGOnOffState {
    cSGOnOffStateMax = 0x7fffffff
};

class CSGOnOffClientBaseBroker {
public:
    int m_0[25];
    CSGOnOffValue100 m_100;
    CSGOnOffValue104 m_104;
    CSGOnOffValue108 m_108;
    CSGOnOffValue112 m_112;
    CSGOnOffValue116 m_116;
    CSGOnOffValue120 m_120;
    CSGOnOffValue124 m_124;
    CSGOnOffValue125 m_125;
    CSGOnOffValue128 m_128;
    CSGOnOffValue132 m_132;
    CSGOnOffValue136 m_136;
    CSGOnOffValue140 m_140;
    CSGOnOffValue144 m_144;
    CSGOnOffValue148 m_148;
    CSGOnOffValue152 m_152;
    CSGOnOffValue153 m_153;
    int m_156;
    int m_160;
    int m_164;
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
};

class CSGOnOffClientBase {
public:
    virtual ~CSGOnOffClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0876a0e8");
    virtual void vf3(const CSGOnOffValue100 &value100, const CSGOnOffState &state);
    virtual void vf4(const CSGOnOffValue104 &value104, const CSGOnOffState &state);
    virtual void vf5(const CSGOnOffValue108 &value108, const CSGOnOffState &state);
    virtual void vf6(const CSGOnOffValue112 &value112, const CSGOnOffState &state);
    virtual void vf7(const CSGOnOffValue116 &value116, const CSGOnOffState &state);
    virtual void vf8(const CSGOnOffValue120 &value120, const CSGOnOffState &state);
    virtual void vf9(const CSGOnOffValue124 &value124, const CSGOnOffState &state);
    virtual void vf10(const CSGOnOffValue125 &value125, const CSGOnOffState &state);
    virtual void vf11(const CSGOnOffValue128 &value128, const CSGOnOffState &state);
    virtual void vf12(const CSGOnOffValue132 &value132, const CSGOnOffState &state);
    virtual void vf13(const CSGOnOffValue136 &value136, const CSGOnOffState &state);
    virtual void vf14(const CSGOnOffValue140 &value140, const CSGOnOffState &state);
    virtual void vf15(const CSGOnOffValue144 &value144, const CSGOnOffState &state);
    virtual void vf16(const CSGOnOffValue148 &value148, const CSGOnOffState &state);
    virtual void vf17(const CSGOnOffValue152 &value152, const CSGOnOffState &state);
    virtual void vf18(const CSGOnOffValue153 &value153, const CSGOnOffState &state);
    virtual void vf19(int id);
    virtual void vf20(int id);
    virtual void vf21(int id);
    virtual void vf22(int id);
    virtual void vf23(int id);
    virtual void vf24(int id);
    virtual void vf25(int id);
    virtual void vf26(int id);
    virtual void vf27(int id);
    virtual void vf28(int id);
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

private:
    int m_4[4];
    CSGOnOffClientBaseBroker *m_broker;
    int m_24;
};

void CSGOnOffClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(385, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGOnOffState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSGOnOffState)m_broker->m_156;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSGOnOffState)m_broker->m_160;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000002:
            value = (CSGOnOffState)m_broker->m_164;
            vf5(m_broker->m_108, value);
            break;
        case 0xc0000003:
            value = (CSGOnOffState)m_broker->m_168;
            vf6(m_broker->m_112, value);
            break;
        case 0xc0000004:
            value = (CSGOnOffState)m_broker->m_172;
            vf7(m_broker->m_116, value);
            break;
        case 0xc0000005:
            value = (CSGOnOffState)m_broker->m_176;
            vf8(m_broker->m_120, value);
            break;
        case 0xc0000006:
            value = (CSGOnOffState)m_broker->m_180;
            vf9(m_broker->m_124, value);
            break;
        case 0xc0000007:
            value = (CSGOnOffState)m_broker->m_184;
            vf10(m_broker->m_125, value);
            break;
        case 0xc0000008:
            value = (CSGOnOffState)m_broker->m_188;
            vf11(m_broker->m_128, value);
            break;
        case 0xc0000009:
            value = (CSGOnOffState)m_broker->m_192;
            vf12(m_broker->m_132, value);
            break;
        case 0xc000000a:
            value = (CSGOnOffState)m_broker->m_196;
            vf13(m_broker->m_136, value);
            break;
        case 0xc000000b:
            value = (CSGOnOffState)m_broker->m_200;
            vf14(m_broker->m_140, value);
            break;
        case 0xc000000c:
            value = (CSGOnOffState)m_broker->m_204;
            vf15(m_broker->m_144, value);
            break;
        case 0xc000000d:
            value = (CSGOnOffState)m_broker->m_208;
            vf16(m_broker->m_148, value);
            break;
        case 0xc000000e:
            value = (CSGOnOffState)m_broker->m_212;
            vf17(m_broker->m_152, value);
            break;
        case 0xc000000f:
            value = (CSGOnOffState)m_broker->m_216;
            vf18(m_broker->m_153, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0xd:
            vf32(id);
            break;
        case 0xb:
            vf29(id);
            break;
        case 0x2:
            vf20(id);
            break;
        case 0x1a:
            vf45(id);
            break;
        case 0x13:
            vf38(id);
            break;
        case 0x1:
            vf19(id);
            break;
        case 0x5:
            vf23(id);
            break;
        case 0xa:
            vf28(id);
            break;
        case 0x4:
            vf22(id);
            break;
        case 0x3:
            vf21(id);
            break;
        case 0x9:
            vf27(id);
            break;
        case 0x16:
            vf41(id);
            break;
        case 0x8:
            vf26(id);
            break;
        case 0x18:
            vf42(id);
            break;
        case 0x15:
            vf40(id);
            break;
        case 0xf:
            vf35(id);
            break;
        case 0x14:
            vf39(id);
            break;
        case 0x7:
            vf25(id);
            break;
        case 0x0:
            vf30(id);
            break;
        case 0x11:
            vf34(id);
            break;
        case 0xc:
            vf31(id);
            break;
        case 0x17:
            vf43(id);
            break;
        case 0x6:
            vf24(id);
            break;
        case 0x19:
            vf44(id);
            break;
        case 0xe:
            vf33(id);
            break;
        case 0x10:
            vf36(id);
            break;
        case 0x12:
            vf37(id);
            break;
        }
        break;
    }
}
