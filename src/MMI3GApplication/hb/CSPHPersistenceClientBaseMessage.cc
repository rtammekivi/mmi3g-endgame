/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d81e0");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPHPersistenceValue100 { int m_0; };
struct CSPHPersistenceValue160 { int m_0; };
struct CSPHPersistenceValue168 { int m_0[4]; };
struct CSPHPersistenceValue184 { int m_0; };
struct CSPHPersistenceValue188 { int m_0[4]; };
struct CSPHPersistenceValue204 { int m_0[4]; };
struct CSPHPersistenceValue220 { int m_0[4]; };
struct CSPHPersistenceValue236 { int m_0; };

enum CSPHPersistenceState {
    cSPHPersistenceStateMax = 0x7fffffff
};

class CSPHPersistenceClientBaseBroker {
public:
    int m_0[25];
    CSPHPersistenceValue100 m_100;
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
    long long m_152;
    CSPHPersistenceValue160 m_160;
    int m_164;
    CSPHPersistenceValue168 m_168;
    CSPHPersistenceValue184 m_184;
    CSPHPersistenceValue188 m_188;
    CSPHPersistenceValue204 m_204;
    CSPHPersistenceValue220 m_220;
    CSPHPersistenceValue236 m_236;
};

class CSPHPersistenceClientBase {
public:
    virtual ~CSPHPersistenceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08718e44");
    virtual void vf3(const CSPHPersistenceValue100 &v, const CSPHPersistenceState &s);
    virtual void vf4(int id);
    virtual void vf5(int v0, long long v1, const CSPHPersistenceValue160 &v2);
    virtual void vf6(int id);
    virtual void vf7(int v0, long long v1, int v2, const CSPHPersistenceValue160 &v3);
    virtual void vf8(int id);
    virtual void vf9(int v0, long long v1, const CSPHPersistenceValue160 &v2);
    virtual void vf10(int id);
    virtual void vf11(int v0, long long v1, const CSPHPersistenceValue168 &v2, const CSPHPersistenceValue160 &v3);
    virtual void vf12(int id);
    virtual void vf13(int v0, long long v1, const CSPHPersistenceValue160 &v2);
    virtual void vf14(int id);
    virtual void vf15(int v0, long long v1, const CSPHPersistenceValue184 &v2, const CSPHPersistenceValue160 &v3);
    virtual void vf16(int id);
    virtual void vf17(int v0, long long v1, const CSPHPersistenceValue160 &v2);
    virtual void vf18(int id);
    virtual void vf19(int v0, long long v1, const CSPHPersistenceValue188 &v2, const CSPHPersistenceValue160 &v3);
    virtual void vf20(int id);
    virtual void vf21(int v0, long long v1, const CSPHPersistenceValue160 &v2);
    virtual void vf22(int id);
    virtual void vf23(int v0, long long v1, const CSPHPersistenceValue204 &v2, const CSPHPersistenceValue160 &v3);
    virtual void vf24(int id);
    virtual void vf25(int v0, long long v1, const CSPHPersistenceValue160 &v2);
    virtual void vf26(int id);
    virtual void vf27(int v0, long long v1, const CSPHPersistenceValue220 &v2, const CSPHPersistenceValue160 &v3);
    virtual void vf28(int id);
    virtual void vf29(int id);
    virtual void vf30(int id);
    virtual void vf31(const CSPHPersistenceValue236 &v0);
    virtual void vf32(int id);
    virtual void vf33(const CSPHPersistenceValue160 &v0);
    virtual void vf34(int id);
    virtual void vf35(int code);

private:
    int m_4[4];
    CSPHPersistenceClientBaseBroker *m_broker;
    int m_24;
};

void CSPHPersistenceClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(304, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHPersistenceState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHPersistenceState)m_broker->m_104;
            vf3(m_broker->m_100, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0xc:
            vf28(id);
            break;
        case 0xd:
            vf29(id);
            break;
        case 0xf:
            vf32(id);
            break;
        case 0xe:
            vf30(id);
            break;
        case 0x7:
            vf18(id);
            break;
        case 0x3:
            vf10(id);
            break;
        case 0x1:
            vf6(id);
            break;
        case 0x9:
            vf22(id);
            break;
        case 0x5:
            vf14(id);
            break;
        case 0xb:
            vf26(id);
            break;
        case 0x10:
            vf34(id);
            break;
        case 0x6:
            vf16(id);
            break;
        case 0x2:
            vf8(id);
            break;
        case 0x0:
            vf4(id);
            break;
        case 0x8:
            vf20(id);
            break;
        case 0x4:
            vf12(id);
            break;
        case 0xa:
            vf24(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x8000000d:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_144;
                const CSPHPersistenceValue160 &v0 = m_broker->m_160;
                valid = valid && isValid(s0);
                if (valid) {
                    vf33(v0);
                    handled = true;
                }
            }
            break;
        case 0x8000000c:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_140;
                const CSPHPersistenceValue236 &v0 = m_broker->m_236;
                valid = valid && isValid(s0);
                if (valid) {
                    vf31(v0);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_120;
                const CSPHPersistenceValue188 &v2 = m_broker->m_188;
                valid = valid && isValid(s2);
                int s3 = m_broker->m_144;
                const CSPHPersistenceValue160 &v3 = m_broker->m_160;
                valid = valid && isValid(s3);
                if (valid) {
                    vf19(v0, v1, v2, v3);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_112;
                const CSPHPersistenceValue168 &v2 = m_broker->m_168;
                valid = valid && isValid(s2);
                int s3 = m_broker->m_144;
                const CSPHPersistenceValue160 &v3 = m_broker->m_160;
                valid = valid && isValid(s3);
                if (valid) {
                    vf11(v0, v1, v2, v3);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_108;
                const int &v2 = m_broker->m_164;
                valid = valid && isValid(s2);
                const CSPHPersistenceValue160 *v3;
                int s3 = m_broker->m_144;
                v3 = &m_broker->m_160;
                valid = valid && isValid(s3);
                if (valid) {
                    vf7(v0, v1, v2, *v3);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_124;
                const CSPHPersistenceValue204 &v2 = m_broker->m_204;
                valid = valid && isValid(s2);
                int s3 = m_broker->m_144;
                const CSPHPersistenceValue160 &v3 = m_broker->m_160;
                valid = valid && isValid(s3);
                if (valid) {
                    vf23(v0, v1, v2, v3);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_116;
                const CSPHPersistenceValue184 &v2 = m_broker->m_184;
                valid = valid && isValid(s2);
                int s3 = m_broker->m_144;
                const CSPHPersistenceValue160 &v3 = m_broker->m_160;
                valid = valid && isValid(s3);
                if (valid) {
                    vf15(v0, v1, v2, v3);
                    handled = true;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_136;
                const CSPHPersistenceValue220 &v2 = m_broker->m_220;
                valid = valid && isValid(s2);
                int s3 = m_broker->m_144;
                const CSPHPersistenceValue160 &v3 = m_broker->m_160;
                valid = valid && isValid(s3);
                if (valid) {
                    vf27(v0, v1, v2, v3);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_144;
                const CSPHPersistenceValue160 &v2 = m_broker->m_160;
                valid = valid && isValid(s2);
                if (valid) {
                    vf17(v0, v1, v2);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_144;
                const CSPHPersistenceValue160 &v2 = m_broker->m_160;
                valid = valid && isValid(s2);
                if (valid) {
                    vf9(v0, v1, v2);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_144;
                const CSPHPersistenceValue160 &v2 = m_broker->m_160;
                valid = valid && isValid(s2);
                if (valid) {
                    vf5(v0, v1, v2);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_144;
                const CSPHPersistenceValue160 &v2 = m_broker->m_160;
                valid = valid && isValid(s2);
                if (valid) {
                    vf21(v0, v1, v2);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_144;
                const CSPHPersistenceValue160 &v2 = m_broker->m_160;
                valid = valid && isValid(s2);
                if (valid) {
                    vf13(v0, v1, v2);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int s0 = m_broker->m_128;
                const int &v0 = m_broker->m_148;
                valid = valid && isValid(s0);
                int s1 = m_broker->m_132;
                const long long &v1 = m_broker->m_152;
                valid = valid && isValid(s1);
                int s2 = m_broker->m_144;
                const CSPHPersistenceValue160 &v2 = m_broker->m_160;
                valid = valid && isValid(s2);
                if (valid) {
                    vf25(v0, v1, v2);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf35(code);
        break;
    }
}
