/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0998e8d0");

static inline bool isValid(const int &state) { return state == 2; }

struct CSGDisplayManagementValue140 {
    int m_0;
};

struct CSGDisplayManagementValue160 {
    int m_0;
};

class CSGDisplayManagementClientBaseBroker {
public:
    int m_0[25];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    CSGDisplayManagementValue140 m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    CSGDisplayManagementValue160 m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
};

class CSGDisplayManagementClientBase {
public:
    virtual ~CSGDisplayManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_090817ac");
    virtual void vf3(int id);
    virtual void vf4(int id);
    virtual void vf5(int id);
    virtual void vf6(int id);
    virtual void vf7(int id);
    virtual void vf8(int id);
    virtual void vf9(const CSGDisplayManagementValue140 &value1, int value2, int value3);
    virtual void vf10(int id);
    virtual void vf11(int id);
    virtual void vf12(int id);
    virtual void vf13(int value1, int value2);
    virtual void vf14(const CSGDisplayManagementValue140 &value1, int value2);
    virtual void vf15(const CSGDisplayManagementValue140 &value1, int value2);
    virtual void vf16(int id);
    virtual void vf17(int id);
    virtual void vf18(int value1, const CSGDisplayManagementValue160 &value2);
    virtual void vf19(int id);
    virtual void vf20(int id);
    virtual void vf21(int id);
    virtual void vf22(const CSGDisplayManagementValue140 &value1, int value2, int value3);
    virtual void vf23(int id);
    virtual void vf24(int id);
    virtual void vf25(const CSGDisplayManagementValue140 &value1, int value2, int value3);
    virtual void vf26(int id);
    virtual void vf27(int id);
    virtual void vf28(const CSGDisplayManagementValue140 &value1, int value2, int value3);
    virtual void vf29(int id);
    virtual void vf30(int id);
    virtual void vf31(const CSGDisplayManagementValue140 &value1, int value2, int value3);
    virtual void vf32(int id);
    virtual void vf33(int id);
    virtual void vf34(int id);

private:
    int m_4[4];
    CSGDisplayManagementClientBaseBroker *m_broker;
    int m_24;
};

void CSGDisplayManagementClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(297, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    bool handled;
    switch (id) {
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf3(id);
            break;
        case 0x3:
            vf6(id);
            break;
        case 0xe:
            vf21(id);
            break;
        case 0x10:
            vf27(id);
            break;
        case 0xf:
            vf24(id);
            break;
        case 0x8:
            vf17(id);
            break;
        case 0x5:
            vf8(id);
            break;
        case 0x11:
            vf30(id);
            break;
        case 0x12:
            vf11(id);
            break;
        case 0x15:
            vf33(id);
            break;
        case 0xa:
            vf20(id);
            break;
        case 0xc:
            vf26(id);
            break;
        case 0xb:
            vf23(id);
            break;
        case 0x9:
            vf19(id);
            break;
        case 0x2:
            vf5(id);
            break;
        case 0x4:
            vf7(id);
            break;
        case 0xd:
            vf29(id);
            break;
        case 0x14:
            vf32(id);
            break;
        case 0x1:
            vf4(id);
            break;
        case 0x7:
            vf16(id);
            break;
        case 0x6:
            vf10(id);
            break;
        case 0x13:
            vf12(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_108;
                const int &first = m_broker->m_152;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_136;
                const int &second = m_broker->m_156;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf13(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSGDisplayManagementValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_136;
                const int &second = m_broker->m_156;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf15(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSGDisplayManagementValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_136;
                const int &second = m_broker->m_156;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf14(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSGDisplayManagementValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_136;
                const int &second = m_broker->m_156;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_116;
                const int &third = m_broker->m_164;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf22(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSGDisplayManagementValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_136;
                const int &second = m_broker->m_156;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_124;
                const int &third = m_broker->m_172;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf28(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSGDisplayManagementValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_136;
                const int &second = m_broker->m_156;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_120;
                const int &third = m_broker->m_168;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf25(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_136;
                const int &first = m_broker->m_156;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_112;
                const CSGDisplayManagementValue160 &second = m_broker->m_160;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf18(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSGDisplayManagementValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_100;
                const int &second = m_broker->m_144;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_104;
                const int &third = m_broker->m_148;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf9(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_128;
                const CSGDisplayManagementValue140 &first = m_broker->m_140;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_136;
                const int &second = m_broker->m_156;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_132;
                const int &third = m_broker->m_176;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf31(first, second, third);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf34(code);
        break;
    }
}
