/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d19c8");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPHAddressbookValue100 {
    int m_0;
};

struct CSPHAddressbookValue104 {
    int m_0;
};

struct CSPHAddressbookValue108 {
    int m_0;
};

struct CSPHAddressbookValue112 {
    int m_0;
};

struct CSPHAddressbookValue116 {
    int m_0;
};

struct CSPHAddressbookValue196 {
    int m_0;
};

struct CSPHAddressbookValue200 {
    int m_0[84];
};

struct CSPHAddressbookValue536 {
    int m_0[12];
};

struct CSPHAddressbookValue584 {
    int m_0;
};

struct CSPHAddressbookValue592 {
    int m_0;
};

struct CSPHAddressbookValue596 {
    int m_0;
};

struct CSPHAddressbookValue604 {
    int m_0[4];
};

struct CSPHAddressbookValue620 {
    int m_0[10];
};

struct CSPHAddressbookValue660 {
    int m_0;
};

struct CSPHAddressbookValue668 {
    int m_0[5];
};

struct CSPHAddressbookValue688 {
    int m_0;
};

enum CSPHAddressbookState {
    cSPHAddressbookStateMax = 0x7fffffff
};

class CSPHAddressbookClientBaseBroker {
public:
    int m_0[25];
    CSPHAddressbookValue100 m_100;
    CSPHAddressbookValue104 m_104;
    CSPHAddressbookValue108 m_108;
    CSPHAddressbookValue112 m_112;
    CSPHAddressbookValue116 m_116;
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
    CSPHAddressbookValue196 m_196;
    CSPHAddressbookValue200 m_200;
    CSPHAddressbookValue536 m_536;
    CSPHAddressbookValue584 m_584;
    int m_588;
    CSPHAddressbookValue592 m_592;
    CSPHAddressbookValue596 m_596;
    int m_600;
    CSPHAddressbookValue604 m_604;
    CSPHAddressbookValue620 m_620;
    CSPHAddressbookValue660 m_660;
    int m_664;
    CSPHAddressbookValue668 m_668;
    CSPHAddressbookValue688 m_688;
};

class CSPHAddressbookClientBase {
public:
    virtual ~CSPHAddressbookClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09122f78");
    virtual void vf3(const CSPHAddressbookValue100 &value1, const CSPHAddressbookState &state);
    virtual void vf4(const CSPHAddressbookValue104 &value1, const CSPHAddressbookState &state);
    virtual void vf5(const CSPHAddressbookValue108 &value1, const CSPHAddressbookState &state);
    virtual void vf6(const CSPHAddressbookValue112 &value1, const CSPHAddressbookState &state);
    virtual void vf7(const CSPHAddressbookValue116 &value1, const CSPHAddressbookState &state);
    virtual void vf8(int id);
    virtual void vf9(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue200 &value2);
    virtual void vf10(int id);
    virtual void vf11(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue200 &value2);
    virtual void vf12(int id);
    virtual void vf13(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue200 &value2);
    virtual void vf14(int id);
    virtual void vf15(const CSPHAddressbookValue196 &value1);
    virtual void vf16(int id);
    virtual void vf17(const CSPHAddressbookValue196 &value1);
    virtual void vf18(int id);
    virtual void vf19(int id);
    virtual void vf20(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue536 &value2);
    virtual void vf21(const CSPHAddressbookValue584 &value1);
    virtual void vf22(int id);
    virtual void vf23(int id);
    virtual void vf24(int id);
    virtual void vf25(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue536 &value2, int value3, const CSPHAddressbookValue592 &value4, const CSPHAddressbookValue596 &value5, int value6);
    virtual void vf26(int id);
    virtual void vf27(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue604 &value2);
    virtual void vf28(int id);
    virtual void vf29(const CSPHAddressbookValue196 &value1);
    virtual void vf30(int id);
    virtual void vf31(const CSPHAddressbookValue196 &value1);
    virtual void vf32(int id);
    virtual void vf33(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue536 &value2);
    virtual void vf34(int id);
    virtual void vf35(const CSPHAddressbookValue620 &value1, const CSPHAddressbookValue196 &value2);
    virtual void vf36(int id);
    virtual void vf37(int id);
    virtual void vf38(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue536 &value2);
    virtual void vf39(int id);
    virtual void vf40(int id);
    virtual void vf41(int id);
    virtual void vf42(const CSPHAddressbookValue196 &value1, const CSPHAddressbookValue536 &value2, int value3, const CSPHAddressbookValue592 &value4, const CSPHAddressbookValue596 &value5, int value6);
    virtual void vf43(int id);
    virtual void vf44(const CSPHAddressbookValue196 &value1);
    virtual void vf45(int id);
    virtual void vf46(const CSPHAddressbookValue196 &value1);
    virtual void vf47(int id);
    virtual void vf48(const CSPHAddressbookValue196 &value1);
    virtual void vf49(int id);
    virtual void vf50(const CSPHAddressbookValue660 &value1, int value2);
    virtual void vf51(int id);
    virtual void vf52(const CSPHAddressbookValue660 &value1, int value2);
    virtual void vf53(int id);
    virtual void vf54(int id);
    virtual void vf55(const CSPHAddressbookValue668 &value1);
    virtual void vf56(int id);
    virtual void vf57(const CSPHAddressbookValue688 &value1);
    virtual void vf58(int id);
    virtual void vf59(const CSPHAddressbookValue196 &value1);
    virtual void vf60(int id);

private:
    int m_4[4];
    CSPHAddressbookClientBaseBroker *m_broker;
    int m_24;
};

void CSPHAddressbookClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(458, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHAddressbookState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHAddressbookState)m_broker->m_120;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSPHAddressbookState)m_broker->m_124;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000002:
            value = (CSPHAddressbookState)m_broker->m_128;
            vf5(m_broker->m_108, value);
            break;
        case 0xc0000003:
            value = (CSPHAddressbookState)m_broker->m_132;
            vf6(m_broker->m_112, value);
            break;
        case 0xc0000004:
            value = (CSPHAddressbookState)m_broker->m_136;
            vf7(m_broker->m_116, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf16(id);
            break;
        case 0x4:
            vf14(id);
            break;
        case 0x2:
            vf10(id);
            break;
        case 0x1:
            vf8(id);
            break;
        case 0xe:
            vf34(id);
            break;
        case 0x7:
            vf23(id);
            break;
        case 0x12:
            vf40(id);
            break;
        case 0x8:
            vf24(id);
            break;
        case 0x13:
            vf41(id);
            break;
        case 0x6:
            vf22(id);
            break;
        case 0x11:
            vf39(id);
            break;
        case 0x9:
            vf18(id);
            break;
        case 0xf:
            vf36(id);
            break;
        case 0x3:
            vf12(id);
            break;
        case 0x5:
            vf19(id);
            break;
        case 0x10:
            vf37(id);
            break;
        case 0x17:
            vf49(id);
            break;
        case 0x1c:
            vf58(id);
            break;
        case 0x14:
            vf43(id);
            break;
        case 0xb:
            vf28(id);
            break;
        case 0xa:
            vf26(id);
            break;
        case 0x1b:
            vf56(id);
            break;
        case 0xd:
            vf32(id);
            break;
        case 0x1a:
            vf54(id);
            break;
        case 0x18:
            vf51(id);
            break;
        case 0xc:
            vf30(id);
            break;
        case 0x15:
            vf45(id);
            break;
        case 0x19:
            vf53(id);
            break;
        case 0x16:
            vf47(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf17(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf15(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_160;
                const CSPHAddressbookValue200 &second = m_broker->m_200;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf11(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_160;
                const CSPHAddressbookValue200 &second = m_broker->m_200;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf9(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_164;
                const CSPHAddressbookValue584 &first = m_broker->m_584;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf21(first);
                    handled = true;
                }
            }
            break;
        case 0x8000000c:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_172;
                const CSPHAddressbookValue620 &first = m_broker->m_620;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_192;
                const CSPHAddressbookValue196 &second = m_broker->m_196;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf35(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_140;
                const CSPHAddressbookValue536 &second = m_broker->m_536;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_144;
                const int &third = m_broker->m_588;
                valid = valid && isValid(thirdState);
                int fourthState = m_broker->m_148;
                const CSPHAddressbookValue592 &fourth = m_broker->m_592;
                valid = valid && isValid(fourthState);
                int fifthState = m_broker->m_152;
                const CSPHAddressbookValue596 &fifth = m_broker->m_596;
                valid = valid && isValid(fifthState);
                int sixthState = m_broker->m_156;
                const int &sixth = m_broker->m_600;
                valid = valid && isValid(sixthState);
                if (valid) {
                    vf25(first, second, third, fourth, fifth, sixth);
                    handled = true;
                }
            }
            break;
        case 0x8000000e:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_140;
                const CSPHAddressbookValue536 &second = m_broker->m_536;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_144;
                const int &third = m_broker->m_588;
                valid = valid && isValid(thirdState);
                int fourthState = m_broker->m_148;
                const CSPHAddressbookValue592 &fourth = m_broker->m_592;
                valid = valid && isValid(fourthState);
                int fifthState = m_broker->m_152;
                const CSPHAddressbookValue596 &fifth = m_broker->m_596;
                valid = valid && isValid(fifthState);
                int sixthState = m_broker->m_156;
                const int &sixth = m_broker->m_600;
                valid = valid && isValid(sixthState);
                if (valid) {
                    vf42(first, second, third, fourth, fifth, sixth);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_160;
                const CSPHAddressbookValue200 &second = m_broker->m_200;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf13(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_140;
                const CSPHAddressbookValue536 &second = m_broker->m_536;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf20(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000d:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_140;
                const CSPHAddressbookValue536 &second = m_broker->m_536;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf38(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000012:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_176;
                const CSPHAddressbookValue660 &first = m_broker->m_660;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_180;
                const int &second = m_broker->m_664;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf50(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000016:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf59(first);
                    handled = true;
                }
            }
            break;
        case 0x8000000f:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf44(first);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf29(first);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_168;
                const CSPHAddressbookValue604 &second = m_broker->m_604;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf27(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000015:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_188;
                const CSPHAddressbookValue688 &first = m_broker->m_688;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf57(first);
                    handled = true;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_140;
                const CSPHAddressbookValue536 &second = m_broker->m_536;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf33(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000014:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_184;
                const CSPHAddressbookValue668 &first = m_broker->m_668;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf55(first);
                    handled = true;
                }
            }
            break;
        case 0x80000013:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_176;
                const CSPHAddressbookValue660 &first = m_broker->m_660;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_180;
                const int &second = m_broker->m_664;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf52(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf31(first);
                    handled = true;
                }
            }
            break;
        case 0x80000010:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf46(first);
                    handled = true;
                }
            }
            break;
        case 0x80000011:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_192;
                const CSPHAddressbookValue196 &first = m_broker->m_196;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf48(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf60(code);
        break;
    }
}
