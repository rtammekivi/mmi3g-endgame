/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0997d538");

struct CHddMgrIntValue100 {
    int m_0;
};

struct CHddMgrIntValue104 {
    int m_0;
};

struct CHddMgrIntValue108 {
    int m_0[2];
};

struct CHddMgrIntValue116 {
    int m_0[2];
};

struct CHddMgrIntValue124 {
    int m_0[73];
};

struct CHddMgrIntValue416 {
    int m_0;
};

struct CHddMgrIntValue420 {
    int m_0;
};

struct CHddMgrIntValue424 {
    int m_0[5];
};

struct CHddMgrIntValue548 {
    int m_0;
};

struct CHddMgrIntValue552 {
    int m_0;
};

struct CHddMgrIntValue556 {
    int m_0[13];
};

struct CHddMgrIntValue608 {
    int m_0[3];
};

struct CHddMgrIntValue620 {
    int m_0;
};

struct CHddMgrIntValue624 {
    int m_0[6];
};

struct CHddMgrIntValue648 {
    int m_0;
};

struct CHddMgrIntValue656 {
    int m_0;
};

struct CHddMgrIntValue660 {
    int m_0;
};

struct CHddMgrIntValue664 {
    int m_0[7];
};

struct CHddMgrIntValue692 {
    int m_0[7];
};

struct CHddMgrIntValue720 {
    int m_0[7];
};

struct CHddMgrIntValue748 {
    int m_0;
};

struct CHddMgrIntValue756 {
    int m_0;
};

struct CHddMgrIntValue764 {
    int m_0;
};

enum CHddMgrIntState {
    cHddMgrIntStateMax = 0x7fffffff
};

class CHddMgrIntClientBaseBroker {
public:
    int m_0[25];
    CHddMgrIntValue100 m_100;
    CHddMgrIntValue104 m_104;
    CHddMgrIntValue108 m_108;
    CHddMgrIntValue116 m_116;
    CHddMgrIntValue124 m_124;
    CHddMgrIntValue416 m_416;
    CHddMgrIntValue420 m_420;
    CHddMgrIntValue424 m_424;
    int m_444;
    int m_448;
    int m_452;
    int m_456;
    int m_460;
    int m_464;
    int m_468;
    int m_472;
    int m_476;
    int m_480;
    int m_484;
    int m_488;
    int m_492;
    int m_496;
    int m_500;
    int m_504;
    int m_508;
    int m_512;
    int m_516;
    int m_520;
    int m_524;
    int m_528;
    int m_532;
    int m_536;
    int m_540;
    int m_544;
    CHddMgrIntValue548 m_548;
    CHddMgrIntValue552 m_552;
    CHddMgrIntValue556 m_556;
    CHddMgrIntValue608 m_608;
    CHddMgrIntValue620 m_620;
    CHddMgrIntValue624 m_624;
    CHddMgrIntValue648 m_648;
    int m_652;
    CHddMgrIntValue656 m_656;
    CHddMgrIntValue660 m_660;
    CHddMgrIntValue664 m_664;
    CHddMgrIntValue692 m_692;
    CHddMgrIntValue720 m_720;
    CHddMgrIntValue748 m_748;
    int m_752;
    CHddMgrIntValue756 m_756;
    int m_760;
    CHddMgrIntValue764 m_764;
};

class CHddMgrIntClientBase {
public:
    virtual ~CHddMgrIntClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09033134");
    virtual void vf3(const CHddMgrIntValue100 &value100, const CHddMgrIntState &state);
    virtual void vf4(const CHddMgrIntValue104 &value104, const CHddMgrIntState &state);
    virtual void vf5(const CHddMgrIntValue108 &value108, const CHddMgrIntState &state);
    virtual void vf6(const CHddMgrIntValue116 &value116, const CHddMgrIntState &state);
    virtual void vf7(const CHddMgrIntValue124 &value124, const CHddMgrIntState &state);
    virtual void vf8(const CHddMgrIntValue416 &value416, const CHddMgrIntState &state);
    virtual void vf9(const CHddMgrIntValue420 &value420, const CHddMgrIntState &state);
    virtual void vf10(const CHddMgrIntValue424 &value424, const CHddMgrIntState &state);
    virtual void vf11(int id);
    virtual void vf12(const CHddMgrIntValue548 &value548, const CHddMgrIntValue552 &value552);
    virtual void vf13(int id);
    virtual void vf14(const CHddMgrIntValue556 &value556, const CHddMgrIntValue552 &value552);
    virtual void vf15(int id);
    virtual void vf16(const CHddMgrIntValue608 &value608, const CHddMgrIntValue552 &value552);
    virtual void vf17(int id);
    virtual void vf18(const CHddMgrIntValue620 &value620, const CHddMgrIntValue552 &value552);
    virtual void vf19(int id);
    virtual void vf20(const CHddMgrIntValue624 &value624, const CHddMgrIntValue552 &value552);
    virtual void vf21(int id);
    virtual void vf22(const CHddMgrIntValue648 &value648, const CHddMgrIntValue552 &value552);
    virtual void vf23(int id);
    virtual void vf24(int value652, const CHddMgrIntValue552 &value552);
    virtual void vf25(int id);
    virtual void vf26(const CHddMgrIntValue656 &value656, const CHddMgrIntValue552 &value552);
    virtual void vf27(int id);
    virtual void vf28(const CHddMgrIntValue660 &value660, const CHddMgrIntValue552 &value552);
    virtual void vf29(int id);
    virtual void vf30(const CHddMgrIntValue664 &value664, const CHddMgrIntValue552 &value552);
    virtual void vf31(int id);
    virtual void vf32(const CHddMgrIntValue692 &value692, const CHddMgrIntValue552 &value552);
    virtual void vf33(int id);
    virtual void vf34(const CHddMgrIntValue720 &value720, const CHddMgrIntValue552 &value552);
    virtual void vf35(int id);
    virtual void vf36(const CHddMgrIntValue748 &value748, const CHddMgrIntValue552 &value552);
    virtual void vf37(int id);
    virtual void vf38(const CHddMgrIntValue552 &value552);
    virtual void vf39(int id);
    virtual void vf40(const CHddMgrIntValue552 &value552);
    virtual void vf41(int value752, const CHddMgrIntValue552 &value552);
    virtual void vf42(int id);
    virtual void vf43(const CHddMgrIntValue756 &value756, int value760, const CHddMgrIntValue552 &value552);
    virtual void vf44(int id);
    virtual void vf45(const CHddMgrIntValue756 &value756, int value760, const CHddMgrIntValue552 &value552);
    virtual void vf46(int id);
    virtual void vf47(int id);
    virtual void vf48(const CHddMgrIntValue764 &value764, const CHddMgrIntValue552 &value552);
    virtual void vf49(int id);

private:
    int m_4[4];
    CHddMgrIntClientBaseBroker *m_broker;
    int m_24;
};

void CHddMgrIntClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(395, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CHddMgrIntState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000002:
            value = (CHddMgrIntState)m_broker->m_452;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000000:
            value = (CHddMgrIntState)m_broker->m_444;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000003:
            value = (CHddMgrIntState)m_broker->m_456;
            vf5(m_broker->m_108, value);
            break;
        case 0xc0000001:
            value = (CHddMgrIntState)m_broker->m_448;
            vf6(m_broker->m_116, value);
            break;
        case 0xc0000004:
            value = (CHddMgrIntState)m_broker->m_460;
            vf7(m_broker->m_124, value);
            break;
        case 0xc0000005:
            value = (CHddMgrIntState)m_broker->m_464;
            vf8(m_broker->m_416, value);
            break;
        case 0xc0000006:
            value = (CHddMgrIntState)m_broker->m_468;
            vf9(m_broker->m_420, value);
            break;
        case 0xc0000007:
            value = (CHddMgrIntState)m_broker->m_472;
            vf10(m_broker->m_424, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x7:
            vf25(id);
            break;
        case 0x8:
            vf27(id);
            break;
        case 0x4:
            vf15(id);
            break;
        case 0xd:
            vf37(id);
            break;
        case 0x6:
            vf19(id);
            break;
        case 0x1:
            vf23(id);
            break;
        case 0x3:
            vf13(id);
            break;
        case 0x12:
            vf47(id);
            break;
        case 0xf:
            vf42(id);
            break;
        case 0xb:
            vf33(id);
            break;
        case 0xc:
            vf35(id);
            break;
        case 0xa:
            vf31(id);
            break;
        case 0x9:
            vf29(id);
            break;
        case 0x11:
            vf46(id);
            break;
        case 0x5:
            vf17(id);
            break;
        case 0x2:
            vf11(id);
            break;
        case 0x0:
            vf21(id);
            break;
        case 0x10:
            vf44(id);
            break;
        case 0xe:
            vf39(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_504;
                const CHddMgrIntValue656 &first = m_broker->m_656;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf26(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_508;
                const CHddMgrIntValue660 &first = m_broker->m_660;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf28(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000f:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_528;
                const int &first = m_broker->m_752;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf41(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_492;
                const CHddMgrIntValue608 &first = m_broker->m_608;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf16(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000d:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_544;
                const CHddMgrIntValue552 &first = m_broker->m_552;
                valid = valid && firstState == 2;
                if (valid) {
                    vf38(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_500;
                const CHddMgrIntValue624 &first = m_broker->m_624;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf20(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_480;
                const int &first = m_broker->m_652;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf24(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_488;
                const CHddMgrIntValue556 &first = m_broker->m_556;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf14(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000012:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_540;
                const CHddMgrIntValue764 &first = m_broker->m_764;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf48(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000010:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_532;
                const CHddMgrIntValue756 &first = m_broker->m_756;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_536;
                const int &second = m_broker->m_760;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_544;
                const CHddMgrIntValue552 &third = m_broker->m_552;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf43(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_524;
                const CHddMgrIntValue720 &first = m_broker->m_720;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf34(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000c:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_512;
                const CHddMgrIntValue748 &first = m_broker->m_748;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf36(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_520;
                const CHddMgrIntValue692 &first = m_broker->m_692;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf32(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_516;
                const CHddMgrIntValue664 &first = m_broker->m_664;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf30(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_496;
                const CHddMgrIntValue620 &first = m_broker->m_620;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf18(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_484;
                const CHddMgrIntValue548 &first = m_broker->m_548;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf12(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_476;
                const CHddMgrIntValue648 &first = m_broker->m_648;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_544;
                const CHddMgrIntValue552 &second = m_broker->m_552;
                valid = valid && secondState == 2;
                if (valid) {
                    vf22(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000011:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_532;
                const CHddMgrIntValue756 &first = m_broker->m_756;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_536;
                const int &second = m_broker->m_760;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_544;
                const CHddMgrIntValue552 &third = m_broker->m_552;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf45(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x8000000e:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_544;
                const CHddMgrIntValue552 &first = m_broker->m_552;
                valid = valid && firstState == 2;
                if (valid) {
                    vf40(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf49(code);
        break;
    }
}
