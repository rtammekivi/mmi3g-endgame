/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d8560");

struct CSPHSDARSTunerValue100 {
    int m_0;
};

struct CSPHSDARSTunerValue104 {
    int m_0;
};

struct CSPHSDARSTunerValue108 {
    int m_0;
};

struct CSPHSDARSTunerValue112 {
    int m_0[5];
};

struct CSPHSDARSTunerValue132 {
    int m_0[7];
};

struct CSPHSDARSTunerValue160 {
    int m_0[8];
};

struct CSPHSDARSTunerValue192 {
    int m_0[3];
};

struct CSPHSDARSTunerValue204 {
    int m_0[5];
};

struct CSPHSDARSTunerValue224 {
    int m_0[8];
};

struct CSPHSDARSTunerValue256 {
    int m_0[6];
};

struct CSPHSDARSTunerValue280 {
    int m_0[8];
};

struct CSPHSDARSTunerValue312 {
    int m_0;
};

struct CSPHSDARSTunerValue368 {
    int m_0;
};

enum CSPHSDARSTunerState {
    cSPHSDARSTunerStateMax = 0x7fffffff
};

class CSPHSDARSTunerClientBaseBroker {
public:
    int m_0[25];
    CSPHSDARSTunerValue100 m_100;
    CSPHSDARSTunerValue104 m_104;
    CSPHSDARSTunerValue108 m_108;
    CSPHSDARSTunerValue112 m_112;
    CSPHSDARSTunerValue132 m_132;
    CSPHSDARSTunerValue160 m_160;
    CSPHSDARSTunerValue192 m_192;
    CSPHSDARSTunerValue204 m_204;
    CSPHSDARSTunerValue224 m_224;
    CSPHSDARSTunerValue256 m_256;
    CSPHSDARSTunerValue280 m_280;
    CSPHSDARSTunerValue312 m_312;
    int m_316;
    int m_320;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    int m_344;
    int m_348;
    int m_352;
    int m_356;
    int m_360;
    int m_364;
    CSPHSDARSTunerValue368 m_368;
};

class CSPHSDARSTunerClientBase {
public:
    virtual ~CSPHSDARSTunerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0871b4f0");
    virtual void vf3(const CSPHSDARSTunerValue100 &value100, const CSPHSDARSTunerState &state);
    virtual void vf4(const CSPHSDARSTunerValue104 &value104, const CSPHSDARSTunerState &state);
    virtual void vf5(const CSPHSDARSTunerValue108 &value108, const CSPHSDARSTunerState &state);
    virtual void vf6(const CSPHSDARSTunerValue112 &value112, const CSPHSDARSTunerState &state);
    virtual void vf7(const CSPHSDARSTunerValue132 &value132, const CSPHSDARSTunerState &state);
    virtual void vf8(const CSPHSDARSTunerValue160 &value160, const CSPHSDARSTunerState &state);
    virtual void vf9(const CSPHSDARSTunerValue192 &value192, const CSPHSDARSTunerState &state);
    virtual void vf10(const CSPHSDARSTunerValue204 &value204, const CSPHSDARSTunerState &state);
    virtual void vf11(const CSPHSDARSTunerValue224 &value224, const CSPHSDARSTunerState &state);
    virtual void vf12(const CSPHSDARSTunerValue256 &value256, const CSPHSDARSTunerState &state);
    virtual void vf13(const CSPHSDARSTunerValue280 &value280, const CSPHSDARSTunerState &state);
    virtual void vf14(const CSPHSDARSTunerValue312 &value312, const CSPHSDARSTunerState &state);
    virtual void vf15(int id);
    virtual void vf16(int id);
    virtual void vf17(const CSPHSDARSTunerValue368 &value368);
    virtual void vf18(int id);

private:
    int m_4[4];
    CSPHSDARSTunerClientBaseBroker *m_broker;
    int m_24;
};

void CSPHSDARSTunerClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(213, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHSDARSTunerState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHSDARSTunerState)m_broker->m_316;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSPHSDARSTunerState)m_broker->m_320;
            vf4(m_broker->m_104, value);
            break;
        case 0xc000000b:
            value = (CSPHSDARSTunerState)m_broker->m_360;
            vf5(m_broker->m_108, value);
            break;
        case 0xc0000002:
            value = (CSPHSDARSTunerState)m_broker->m_324;
            vf6(m_broker->m_112, value);
            break;
        case 0xc0000009:
            value = (CSPHSDARSTunerState)m_broker->m_352;
            vf7(m_broker->m_132, value);
            break;
        case 0xc000000a:
            value = (CSPHSDARSTunerState)m_broker->m_356;
            vf8(m_broker->m_160, value);
            break;
        case 0xc0000008:
            value = (CSPHSDARSTunerState)m_broker->m_348;
            vf9(m_broker->m_192, value);
            break;
        case 0xc0000003:
            value = (CSPHSDARSTunerState)m_broker->m_328;
            vf10(m_broker->m_204, value);
            break;
        case 0xc0000004:
            value = (CSPHSDARSTunerState)m_broker->m_332;
            vf11(m_broker->m_224, value);
            break;
        case 0xc0000005:
            value = (CSPHSDARSTunerState)m_broker->m_336;
            vf12(m_broker->m_256, value);
            break;
        case 0xc0000006:
            value = (CSPHSDARSTunerState)m_broker->m_340;
            vf13(m_broker->m_280, value);
            break;
        case 0xc0000007:
            value = (CSPHSDARSTunerState)m_broker->m_344;
            vf14(m_broker->m_312, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x1:
            vf16(id);
            break;
        case 0x0:
            vf15(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_364;
                const CSPHSDARSTunerValue368 &first = m_broker->m_368;
                valid = valid && firstState == 2;
                if (valid) {
                    vf17(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf18(code);
        break;
    }
}
