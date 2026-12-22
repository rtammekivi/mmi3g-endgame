/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d8994");

struct CSPHSwdlDeviceInfoValue100 {
    int m_0;
};

struct CSPHSwdlDeviceInfoValue200 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue216 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue232 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue248 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue264 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue284 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue300 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue324 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue340 {
    int m_0[4];
};

struct CSPHSwdlDeviceInfoValue356 {
    int m_0;
};

struct CSPHSwdlDeviceInfoValue380 {
    int m_0;
};

struct CSPHSwdlDeviceInfoValue384 {
    int m_0;
};

struct CSPHSwdlDeviceInfoValue388 {
    int m_0;
};

struct CSPHSwdlDeviceInfoValue392 {
    int m_0;
};

struct CSPHSwdlDeviceInfoValue396 {
    int m_0;
};

enum CSPHSwdlDeviceInfoState {
    cSPHSwdlDeviceInfoStateMax = 0x7fffffff
};

class CSPHSwdlDeviceInfoClientBaseBroker {
public:
    int m_0[25];
    CSPHSwdlDeviceInfoValue100 m_100;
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
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    CSPHSwdlDeviceInfoValue200 m_200;
    CSPHSwdlDeviceInfoValue216 m_216;
    CSPHSwdlDeviceInfoValue232 m_232;
    CSPHSwdlDeviceInfoValue248 m_248;
    CSPHSwdlDeviceInfoValue264 m_264;
    unsigned char m_280;
    unsigned char m_281;
    char m_282[2];
    CSPHSwdlDeviceInfoValue284 m_284;
    CSPHSwdlDeviceInfoValue300 m_300;
    int m_316;
    int m_320;
    CSPHSwdlDeviceInfoValue324 m_324;
    CSPHSwdlDeviceInfoValue340 m_340;
    CSPHSwdlDeviceInfoValue356 m_356;
    int m_360;
    int m_364;
    int m_368;
    int m_372;
    int m_376;
    CSPHSwdlDeviceInfoValue380 m_380;
    CSPHSwdlDeviceInfoValue384 m_384;
    CSPHSwdlDeviceInfoValue388 m_388;
    CSPHSwdlDeviceInfoValue392 m_392;
    CSPHSwdlDeviceInfoValue396 m_396;
};

class CSPHSwdlDeviceInfoClientBase {
public:
    virtual ~CSPHSwdlDeviceInfoClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0871f408");
    virtual void vf3(const CSPHSwdlDeviceInfoValue100 &value100, const CSPHSwdlDeviceInfoState &state);
    virtual void vf4(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf5(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf6(const CSPHSwdlDeviceInfoValue200 &value200, const CSPHSwdlDeviceInfoValue216 &value216);
    virtual void vf7(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf8(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf9(const CSPHSwdlDeviceInfoValue232 &value232, const CSPHSwdlDeviceInfoValue216 &value216, const CSPHSwdlDeviceInfoValue248 &value248);
    virtual void vf10(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf11(const CSPHSwdlDeviceInfoValue264 &value264, unsigned char value280, unsigned char value281);
    virtual void vf12(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf13(const CSPHSwdlDeviceInfoValue284 &value284, const CSPHSwdlDeviceInfoValue300 &value300);
    virtual void vf14(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf15(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf16(int value316);
    virtual void vf17(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf18(int value320);
    virtual void vf19(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf20(const CSPHSwdlDeviceInfoValue324 &value324);
    virtual void vf21(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf22(const CSPHSwdlDeviceInfoValue324 &value324);
    virtual void vf23(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf24(const CSPHSwdlDeviceInfoValue216 &value216);
    virtual void vf25(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf26(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf27(const CSPHSwdlDeviceInfoValue340 &value340);
    virtual void vf28(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf29(const CSPHSwdlDeviceInfoValue356 &value356, int value360, int value364, int value368, int value372, int value376, const CSPHSwdlDeviceInfoValue380 &value380, const CSPHSwdlDeviceInfoValue384 &value384);
    virtual void vf30(int id, const CSPHSwdlDeviceInfoValue396 &value396);
    virtual void vf31(const CSPHSwdlDeviceInfoValue388 &value388, const CSPHSwdlDeviceInfoValue392 &value392);
    virtual void vf32(int id);

private:
    int m_4[4];
    CSPHSwdlDeviceInfoClientBaseBroker *m_broker;
    int m_24;
};

void CSPHSwdlDeviceInfoClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(286, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHSwdlDeviceInfoState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHSwdlDeviceInfoState)m_broker->m_104;
            vf3(m_broker->m_100, value);
            break;
        }
        break;
    case 0x204:
    case 0x205: {
        const CSPHSwdlDeviceInfoValue396 &result = m_broker->m_396;
        switch ((unsigned)code) {
        case 0x8:
            vf23(id, result);
            break;
        case 0xb:
            vf5(id, result);
            break;
        case 0xe:
            vf12(id, result);
            break;
        case 0xd:
            vf28(id, result);
            break;
        case 0x9:
            vf26(id, result);
            break;
        case 0xf:
            vf30(id, result);
            break;
        case 0x2:
            vf10(id, result);
            break;
        case 0x1:
            vf8(id, result);
            break;
        case 0x7:
            vf21(id, result);
            break;
        case 0x6:
            vf19(id, result);
            break;
        case 0x4:
            vf15(id, result);
            break;
        case 0x5:
            vf17(id, result);
            break;
        case 0xa:
            vf4(id, result);
            break;
        case 0x0:
            vf7(id, result);
            break;
        case 0x3:
            vf14(id, result);
            break;
        case 0xc:
            vf25(id, result);
            break;
        }
        break;
    }
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_136;
                const CSPHSwdlDeviceInfoValue216 &first = m_broker->m_216;
                valid = valid && firstState == 2;
                if (valid) {
                    vf24(first);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_108;
                const CSPHSwdlDeviceInfoValue200 &first = m_broker->m_200;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_136;
                const CSPHSwdlDeviceInfoValue216 &second = m_broker->m_216;
                valid = valid && secondState == 2;
                if (valid) {
                    vf6(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_180;
                const CSPHSwdlDeviceInfoValue284 &first = m_broker->m_284;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_184;
                const CSPHSwdlDeviceInfoValue300 &second = m_broker->m_300;
                valid = valid && secondState == 2;
                if (valid) {
                    vf13(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_144;
                const CSPHSwdlDeviceInfoValue356 &first = m_broker->m_356;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_152;
                const int &second = m_broker->m_360;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_156;
                const int &third = m_broker->m_364;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_160;
                const int &fourth = m_broker->m_368;
                valid = valid && fourthState == 2;
                int fifthState = m_broker->m_164;
                const int &fifth = m_broker->m_372;
                valid = valid && fifthState == 2;
                int sixthState = m_broker->m_148;
                const int &sixth = m_broker->m_376;
                valid = valid && sixthState == 2;
                int seventhState = m_broker->m_168;
                const CSPHSwdlDeviceInfoValue380 &seventh = m_broker->m_380;
                valid = valid && seventhState == 2;
                int eighthState = m_broker->m_172;
                const CSPHSwdlDeviceInfoValue384 &eighth = m_broker->m_384;
                valid = valid && eighthState == 2;
                if (valid) {
                    vf29(first, second, third, fourth, fifth, sixth, seventh, eighth);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_140;
                const CSPHSwdlDeviceInfoValue340 &first = m_broker->m_340;
                valid = valid && firstState == 2;
                if (valid) {
                    vf27(first);
                    handled = true;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHSwdlDeviceInfoValue388 &first = m_broker->m_388;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_196;
                const CSPHSwdlDeviceInfoValue392 &second = m_broker->m_392;
                valid = valid && secondState == 2;
                if (valid) {
                    vf31(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_116;
                const CSPHSwdlDeviceInfoValue264 &first = m_broker->m_264;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_120;
                const unsigned char &second = m_broker->m_280;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_176;
                const unsigned char &third = m_broker->m_281;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf11(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_112;
                const CSPHSwdlDeviceInfoValue232 &first = m_broker->m_232;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_136;
                const CSPHSwdlDeviceInfoValue216 &second = m_broker->m_216;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_188;
                const CSPHSwdlDeviceInfoValue248 &third = m_broker->m_248;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf9(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_132;
                const CSPHSwdlDeviceInfoValue324 &first = m_broker->m_324;
                valid = valid && firstState == 2;
                if (valid) {
                    vf22(first);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_132;
                const CSPHSwdlDeviceInfoValue324 &first = m_broker->m_324;
                valid = valid && firstState == 2;
                if (valid) {
                    vf20(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_316;
                valid = valid && firstState == 2;
                if (valid) {
                    vf16(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const int &first = m_broker->m_320;
                valid = valid && firstState == 2;
                if (valid) {
                    vf18(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf32(code);
        break;
    }
}
