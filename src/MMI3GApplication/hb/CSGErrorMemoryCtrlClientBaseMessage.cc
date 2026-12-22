/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0997c8e0");

struct CSGErrorMemoryCtrlValue112 {
    int m_0;
};

class CSGErrorMemoryCtrlClientBaseBroker {
public:
    int m_0[25];
    int m_100;
    int m_104;
    int m_108;
    CSGErrorMemoryCtrlValue112 m_112;
};

class CSGErrorMemoryCtrlClientBase {
public:
    virtual ~CSGErrorMemoryCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0902b810");
    virtual void vf3(int id);
    virtual void vf4(int id);
    virtual void vf5(int id);
    virtual void vf6(int value108, const CSGErrorMemoryCtrlValue112 &value112);
    virtual void vf7(int id);
    virtual void vf8(int value108);
    virtual void vf9(int id);
    virtual void vf10(int value108);
    virtual void vf11(int id);
    virtual void vf12(int value108);
    virtual void vf13(int id);
    virtual void vf14(int value108);
    virtual void vf15(int id);
    virtual void vf16(int value108);
    virtual void vf17(int id);
    virtual void vf18(int value108);
    virtual void vf19(int id);
    virtual void vf20(int value108);
    virtual void vf21(int id);

private:
    int m_4[4];
    CSGErrorMemoryCtrlClientBaseBroker *m_broker;
    int m_24;
};

void CSGErrorMemoryCtrlClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(210, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    switch (id) {
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x7:
            vf9(id);
            break;
        case 0x2:
            vf4(id);
            break;
        case 0x6:
            vf15(id);
            break;
        case 0x5:
            vf13(id);
            break;
        case 0x4:
            vf19(id);
            break;
        case 0x1:
            vf5(id);
            break;
        case 0x0:
            vf3(id);
            break;
        case 0x9:
            vf11(id);
            break;
        case 0x8:
            vf7(id);
            break;
        case 0x3:
            vf17(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && firstState == 2;
                if (valid) {
                    vf10(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && firstState == 2;
                if (valid) {
                    vf16(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && firstState == 2;
                if (valid) {
                    vf14(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && firstState == 2;
                if (valid) {
                    vf20(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_104;
                const CSGErrorMemoryCtrlValue112 &second = m_broker->m_112;
                valid = valid && secondState == 2;
                if (valid) {
                    vf6(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && firstState == 2;
                if (valid) {
                    vf12(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && firstState == 2;
                if (valid) {
                    vf8(first);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_100;
                const int &first = m_broker->m_108;
                valid = valid && firstState == 2;
                if (valid) {
                    vf18(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf21(code);
        break;
    }
}
