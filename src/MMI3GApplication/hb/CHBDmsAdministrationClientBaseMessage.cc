/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0992ff44");

enum CHBDmsAdministrationState {
    cDmsAdministrationStateMax = 0x7fffffff
};

class CHBDmsAdministrationClientBaseBroker {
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
    CHBString m_132;
    int m_136;
    int m_140;
    CHBString m_144;
};

class CHBDmsAdministrationClientBase {
public:
    virtual ~CHBDmsAdministrationClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08f59fa4");
    virtual void vf3(const int &value, const CHBDmsAdministrationState &state);
    virtual void vf4(int id);
    virtual void vf5(int id);
    virtual void vf6(const int &value128);
    virtual void vf7(int id);
    virtual void vf8(const int &value128);
    virtual void vf9(int id);
    virtual void vf10(const int &value128);
    virtual void vf11(const CHBString &value132, int value136, const int &value140);
    virtual void vf12(int id);
    virtual void vf13(int id);
    virtual void vf14(int id);
    virtual void vf15(const int &value140);
    virtual void vf16(int id);
    virtual void vf17(int id);
    virtual void vf18(const int &value140, const CHBString &value144);
    virtual void vf19(int id);
    virtual void vf20(const int &value140, const CHBString &value144);
    virtual void vf21(int id);
    virtual void vf22(const int &value140);
    virtual void vf23(int id);
    virtual void vf24(int id);
    virtual void vf25(const int &value140);
    virtual void vf26(const int &value140);
    virtual void vf27(int id);
    virtual void vf28(int id);
    virtual void vf29(int code);

private:
    int m_4[4];
    CHBDmsAdministrationClientBaseBroker *m_broker;
    int m_24;
};

void CHBDmsAdministrationClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(268, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CHBDmsAdministrationState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CHBDmsAdministrationState)m_broker->m_104;
            vf3(m_broker->m_100, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x1:
            vf5(id);
            break;
        case 0x2:
            vf7(id);
            break;
        case 0x0:
            vf4(id);
            break;
        case 0x7:
            vf16(id);
            break;
        case 0x6:
            vf14(id);
            break;
        case 0x3:
            vf9(id);
            break;
        case 0xe:
            vf28(id);
            break;
        case 0x5:
            vf13(id);
            break;
        case 0xd:
            vf27(id);
            break;
        case 0x4:
            vf12(id);
            break;
        case 0xc:
            vf24(id);
            break;
        case 0x9:
            vf19(id);
            break;
        case 0xa:
            vf21(id);
            break;
        case 0x8:
            vf17(id);
            break;
        case 0xb:
            vf23(id);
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
                int firstState = m_broker->m_108;
                const int &first = m_broker->m_128;
                valid = valid && firstState == 2;
                if (valid) {
                    vf6(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_108;
                const int &first = m_broker->m_128;
                valid = valid && firstState == 2;
                if (valid) {
                    vf8(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_112;
                const CHBString &first = m_broker->m_132;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_116;
                const int &second = m_broker->m_136;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_124;
                const int &third = m_broker->m_140;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf11(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_140;
                valid = valid && firstState == 2;
                if (valid) {
                    vf26(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_140;
                valid = valid && firstState == 2;
                if (valid) {
                    vf15(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_108;
                const int &first = m_broker->m_128;
                valid = valid && firstState == 2;
                if (valid) {
                    vf10(first);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_140;
                valid = valid && firstState == 2;
                if (valid) {
                    vf22(first);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_140;
                valid = valid && firstState == 2;
                if (valid) {
                    vf25(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_140;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_120;
                const CHBString &second = m_broker->m_144;
                valid = valid && secondState == 2;
                if (valid) {
                    vf20(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_124;
                const int &first = m_broker->m_140;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_120;
                const CHBString &second = m_broker->m_144;
                valid = valid && secondState == 2;
                if (valid) {
                    vf18(first, second);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf29(code);
        break;
    }
}
