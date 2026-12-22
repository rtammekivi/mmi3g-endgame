/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d9b10");

struct CSPHTelephonyValue100 {
    int m_0[4];
};

struct CSPHTelephonyValue116 {
    int m_0;
};

struct CSPHTelephonyValue120 {
    int m_0[2];
};

struct CSPHTelephonyValue128 {
    int m_0[2];
};

struct CSPHTelephonyValue136 {
    int m_0;
};

struct CSPHTelephonyValue140 {
    int m_0[4];
};

struct CSPHTelephonyValue156 {
    int m_0[3];
};

struct CSPHTelephonyValue168 {
    int m_0;
};

struct CSPHTelephonyValue172 {
    int m_0[10];
};

struct CSPHTelephonyValue212 {
    int m_0[11];
};

struct CSPHTelephonyValue256 {
    int m_0[5];
};

struct CSPHTelephonyValue276 {
    int m_0;
};

struct CSPHTelephonyValue280 {
    int m_0;
};

struct CSPHTelephonyValue284 {
    int m_0;
};

struct CSPHTelephonyValue288 {
    int m_0;
};

struct CSPHTelephonyValue292 {
    int m_0[22];
};

struct CSPHTelephonyValue380 {
    int m_0[3];
};

struct CSPHTelephonyValue392 {
    int m_0;
};

struct CSPHTelephonyValue396 {
    int m_0;
};

struct CSPHTelephonyValue400 {
    int m_0[4];
};

struct CSPHTelephonyValue416 {
    int m_0;
};

struct CSPHTelephonyValue544 {
    int m_0;
};

struct CSPHTelephonyValue548 {
    int m_0[6];
};

struct CSPHTelephonyValue572 {
    int m_0[22];
};

struct CSPHTelephonyValue660 {
    int m_0;
};

struct CSPHTelephonyValue664 {
    int m_0[5];
};

struct CSPHTelephonyValue684 {
    int m_0[7];
};

struct CSPHTelephonyValue712 {
    int m_0[6];
};

struct CSPHTelephonyValue736 {
    int m_0;
};

struct CSPHTelephonyValue740 {
    int m_0;
};

struct CSPHTelephonyValue744 {
    int m_0;
};

enum CSPHTelephonyState {
    cSPHTelephonyStateMax = 0x7fffffff
};

class CSPHTelephonyClientBaseBroker {
public:
    int m_0[25];
    CSPHTelephonyValue100 m_100;
    CSPHTelephonyValue116 m_116;
    CSPHTelephonyValue120 m_120;
    CSPHTelephonyValue128 m_128;
    CSPHTelephonyValue136 m_136;
    CSPHTelephonyValue140 m_140;
    CSPHTelephonyValue156 m_156;
    CSPHTelephonyValue168 m_168;
    CSPHTelephonyValue172 m_172;
    CSPHTelephonyValue212 m_212;
    CSPHTelephonyValue256 m_256;
    CSPHTelephonyValue276 m_276;
    CSPHTelephonyValue280 m_280;
    CSPHTelephonyValue284 m_284;
    CSPHTelephonyValue288 m_288;
    CSPHTelephonyValue292 m_292;
    CSPHTelephonyValue380 m_380;
    CSPHTelephonyValue392 m_392;
    CSPHTelephonyValue396 m_396;
    CSPHTelephonyValue400 m_400;
    CSPHTelephonyValue416 m_416;
    int m_420;
    int m_424;
    int m_428;
    int m_432;
    int m_436;
    int m_440;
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
    CSPHTelephonyValue544 m_544;
    CSPHTelephonyValue548 m_548;
    CSPHTelephonyValue572 m_572;
    CSPHTelephonyValue660 m_660;
    CSPHTelephonyValue664 m_664;
    CSPHTelephonyValue684 m_684;
    CSPHTelephonyValue712 m_712;
    CSPHTelephonyValue736 m_736;
    CSPHTelephonyValue740 m_740;
    CSPHTelephonyValue744 m_744;
};

class CSPHTelephonyClientBase {
public:
    virtual ~CSPHTelephonyClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08730f98");
    virtual void vf3(const CSPHTelephonyValue100 &value100, const CSPHTelephonyState &state);
    virtual void vf4(const CSPHTelephonyValue116 &value116, const CSPHTelephonyState &state);
    virtual void vf5(const CSPHTelephonyValue120 &value120, const CSPHTelephonyState &state);
    virtual void vf6(const CSPHTelephonyValue128 &value128, const CSPHTelephonyState &state);
    virtual void vf7(const CSPHTelephonyValue136 &value136, const CSPHTelephonyState &state);
    virtual void vf8(const CSPHTelephonyValue140 &value140, const CSPHTelephonyState &state);
    virtual void vf9(const CSPHTelephonyValue156 &value156, const CSPHTelephonyState &state);
    virtual void vf10(const CSPHTelephonyValue168 &value168, const CSPHTelephonyState &state);
    virtual void vf11(const CSPHTelephonyValue172 &value172, const CSPHTelephonyState &state);
    virtual void vf12(const CSPHTelephonyValue212 &value212, const CSPHTelephonyState &state);
    virtual void vf13(const CSPHTelephonyValue256 &value256, const CSPHTelephonyState &state);
    virtual void vf14(const CSPHTelephonyValue276 &value276, const CSPHTelephonyState &state);
    virtual void vf15(const CSPHTelephonyValue280 &value280, const CSPHTelephonyState &state);
    virtual void vf16(const CSPHTelephonyValue284 &value284, const CSPHTelephonyState &state);
    virtual void vf17(const CSPHTelephonyValue288 &value288, const CSPHTelephonyState &state);
    virtual void vf18(const CSPHTelephonyValue292 &value292, const CSPHTelephonyState &state);
    virtual void vf19(const CSPHTelephonyValue380 &value380, const CSPHTelephonyState &state);
    virtual void vf20(const CSPHTelephonyValue392 &value392, const CSPHTelephonyState &state);
    virtual void vf21(const CSPHTelephonyValue396 &value396, const CSPHTelephonyState &state);
    virtual void vf22(const CSPHTelephonyValue400 &value400, const CSPHTelephonyState &state);
    virtual void vf23(const CSPHTelephonyValue416 &value416, const CSPHTelephonyState &state);
    virtual void vf24(int id);
    virtual void vf25(const CSPHTelephonyValue544 &value544);
    virtual void vf26(int id);
    virtual void vf27(const CSPHTelephonyValue544 &value544);
    virtual void vf28(int id);
    virtual void vf29(const CSPHTelephonyValue548 &value548, const CSPHTelephonyValue544 &value544);
    virtual void vf30(int id);
    virtual void vf31(const CSPHTelephonyValue544 &value544);
    virtual void vf32(int id);
    virtual void vf33(const CSPHTelephonyValue544 &value544, const CSPHTelephonyValue572 &value572);
    virtual void vf34(int id);
    virtual void vf35(const CSPHTelephonyValue544 &value544);
    virtual void vf36(int id);
    virtual void vf37(const CSPHTelephonyValue544 &value544);
    virtual void vf38(int id);
    virtual void vf39(int id);
    virtual void vf40(int id);
    virtual void vf41(const CSPHTelephonyValue544 &value544);
    virtual void vf42(int id);
    virtual void vf43(const CSPHTelephonyValue544 &value544);
    virtual void vf44(int id);
    virtual void vf45(const CSPHTelephonyValue544 &value544);
    virtual void vf46(int id);
    virtual void vf47(int id);
    virtual void vf48(const CSPHTelephonyValue544 &value544);
    virtual void vf49(int id);
    virtual void vf50(const CSPHTelephonyValue660 &value660, const CSPHTelephonyValue544 &value544);
    virtual void vf51(int id);
    virtual void vf52(int id);
    virtual void vf53(const CSPHTelephonyValue544 &value544);
    virtual void vf54(int id);
    virtual void vf55(const CSPHTelephonyValue664 &value664, const CSPHTelephonyValue544 &value544);
    virtual void vf56(int id);
    virtual void vf57(const CSPHTelephonyValue684 &value684, const CSPHTelephonyValue544 &value544);
    virtual void vf58(int id);
    virtual void vf59(const CSPHTelephonyValue712 &value712, const CSPHTelephonyValue544 &value544);
    virtual void vf60(int id);
    virtual void vf61(const CSPHTelephonyValue736 &value736, const CSPHTelephonyValue740 &value740, const CSPHTelephonyValue544 &value544);
    virtual void vf62(int id);
    virtual void vf63(const CSPHTelephonyValue544 &value544);
    virtual void vf64(int id);
    virtual void vf65(const CSPHTelephonyValue744 &value744, const CSPHTelephonyValue544 &value544);
    virtual void vf66(int id);
    virtual void vf67(const CSPHTelephonyValue544 &value544);
    virtual void vf68(int id);
    virtual void vf69(int id);
    virtual void vf70(int id);

private:
    int m_4[4];
    CSPHTelephonyClientBaseBroker *m_broker;
    int m_24;
};

void CSPHTelephonyClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(534, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHTelephonyState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHTelephonyState)m_broker->m_420;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000009:
            value = (CSPHTelephonyState)m_broker->m_456;
            vf4(m_broker->m_116, value);
            break;
        case 0xc000000f:
            value = (CSPHTelephonyState)m_broker->m_480;
            vf5(m_broker->m_120, value);
            break;
        case 0xc0000001:
            value = (CSPHTelephonyState)m_broker->m_424;
            vf6(m_broker->m_128, value);
            break;
        case 0xc000000a:
            value = (CSPHTelephonyState)m_broker->m_460;
            vf7(m_broker->m_136, value);
            break;
        case 0xc0000002:
            value = (CSPHTelephonyState)m_broker->m_428;
            vf8(m_broker->m_140, value);
            break;
        case 0xc0000004:
            value = (CSPHTelephonyState)m_broker->m_436;
            vf9(m_broker->m_156, value);
            break;
        case 0xc000000b:
            value = (CSPHTelephonyState)m_broker->m_464;
            vf10(m_broker->m_168, value);
            break;
        case 0xc000000c:
            value = (CSPHTelephonyState)m_broker->m_468;
            vf11(m_broker->m_172, value);
            break;
        case 0xc0000007:
            value = (CSPHTelephonyState)m_broker->m_448;
            vf12(m_broker->m_212, value);
            break;
        case 0xc0000008:
            value = (CSPHTelephonyState)m_broker->m_452;
            vf13(m_broker->m_256, value);
            break;
        case 0xc0000003:
            value = (CSPHTelephonyState)m_broker->m_432;
            vf14(m_broker->m_276, value);
            break;
        case 0xc0000005:
            value = (CSPHTelephonyState)m_broker->m_440;
            vf15(m_broker->m_280, value);
            break;
        case 0xc0000006:
            value = (CSPHTelephonyState)m_broker->m_444;
            vf16(m_broker->m_284, value);
            break;
        case 0xc000000e:
            value = (CSPHTelephonyState)m_broker->m_476;
            vf17(m_broker->m_288, value);
            break;
        case 0xc000000d:
            value = (CSPHTelephonyState)m_broker->m_472;
            vf18(m_broker->m_292, value);
            break;
        case 0xc0000010:
            value = (CSPHTelephonyState)m_broker->m_484;
            vf19(m_broker->m_380, value);
            break;
        case 0xc0000011:
            value = (CSPHTelephonyState)m_broker->m_488;
            vf20(m_broker->m_392, value);
            break;
        case 0xc0000012:
            value = (CSPHTelephonyState)m_broker->m_492;
            vf21(m_broker->m_396, value);
            break;
        case 0xc0000013:
            value = (CSPHTelephonyState)m_broker->m_496;
            vf22(m_broker->m_400, value);
            break;
        case 0xc0000014:
            value = (CSPHTelephonyState)m_broker->m_500;
            vf23(m_broker->m_416, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x18:
            vf26(id);
            break;
        case 0xb:
            vf30(id);
            break;
        case 0x3:
            vf34(id);
            break;
        case 0x13:
            vf60(id);
            break;
        case 0x11:
            vf56(id);
            break;
        case 0x10:
            vf54(id);
            break;
        case 0xf:
            vf49(id);
            break;
        case 0x0:
            vf32(id);
            break;
        case 0x15:
            vf64(id);
            break;
        case 0x12:
            vf58(id);
            break;
        case 0x4:
            vf36(id);
            break;
        case 0x6:
            vf42(id);
            break;
        case 0x17:
            vf68(id);
            break;
        case 0x9:
            vf24(id);
            break;
        case 0xa:
            vf28(id);
            break;
        case 0xc:
            vf47(id);
            break;
        case 0xd:
            vf52(id);
            break;
        case 0x8:
            vf46(id);
            break;
        case 0x16:
            vf66(id);
            break;
        case 0x19:
            vf69(id);
            break;
        case 0x7:
            vf44(id);
            break;
        case 0x5:
            vf40(id);
            break;
        case 0xe:
            vf62(id);
            break;
        case 0x1:
            vf38(id);
            break;
        case 0x2:
            vf39(id);
            break;
        case 0x14:
            vf51(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000013:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf27(first);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf31(first);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf35(first);
                    handled = true;
                }
            }
            break;
        case 0x80000010:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_524;
                const CSPHTelephonyValue736 &first = m_broker->m_736;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_528;
                const CSPHTelephonyValue740 &second = m_broker->m_740;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_536;
                const CSPHTelephonyValue544 &third = m_broker->m_544;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf61(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x8000000e:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_516;
                const CSPHTelephonyValue684 &first = m_broker->m_684;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_536;
                const CSPHTelephonyValue544 &second = m_broker->m_544;
                valid = valid && secondState == 2;
                if (valid) {
                    vf57(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000d:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_512;
                const CSPHTelephonyValue664 &first = m_broker->m_664;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_536;
                const CSPHTelephonyValue544 &second = m_broker->m_544;
                valid = valid && secondState == 2;
                if (valid) {
                    vf55(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000c:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_508;
                const CSPHTelephonyValue660 &first = m_broker->m_660;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_536;
                const CSPHTelephonyValue544 &second = m_broker->m_544;
                valid = valid && secondState == 2;
                if (valid) {
                    vf50(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_540;
                const CSPHTelephonyValue572 &second = m_broker->m_572;
                valid = valid && secondState == 2;
                if (valid) {
                    vf33(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000011:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_532;
                const CSPHTelephonyValue744 &first = m_broker->m_744;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_536;
                const CSPHTelephonyValue544 &second = m_broker->m_544;
                valid = valid && secondState == 2;
                if (valid) {
                    vf65(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000f:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_520;
                const CSPHTelephonyValue712 &first = m_broker->m_712;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_536;
                const CSPHTelephonyValue544 &second = m_broker->m_544;
                valid = valid && secondState == 2;
                if (valid) {
                    vf59(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf37(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf43(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf25(first);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_504;
                const CSPHTelephonyValue548 &first = m_broker->m_548;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_536;
                const CSPHTelephonyValue544 &second = m_broker->m_544;
                valid = valid && secondState == 2;
                if (valid) {
                    vf29(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf48(first);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf53(first);
                    handled = true;
                }
            }
            break;
        case 0x80000012:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf67(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf45(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf41(first);
                    handled = true;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_536;
                const CSPHTelephonyValue544 &first = m_broker->m_544;
                valid = valid && firstState == 2;
                if (valid) {
                    vf63(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf70(code);
        break;
    }
}
