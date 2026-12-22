/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class IconRenderingInformation {
public:
    IconRenderingInformation &operator=(const IconRenderingInformation &other) __asm__("FUN_0905e11a");

private:
    int m_0[5];
};

struct IconrendererReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern IconrendererReplyMap replyMap __asm__("d_09d7dfc8");

struct IconrendererData {
    const int &resourceId() const { return m_resourceId; }
    const IconRenderingInformation &renderingInformation() const { return m_renderingInformation; }

    int m_resourceId;
    IconRenderingInformation m_renderingInformation;
};

class IconrendererMessage {
public:
    const IconrendererData &data() const { return m_data; }

    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_44[12];
    IconrendererData m_data;
};

class CSPHIconrendererProxy {
public:
    void handleMessage(const IconrendererMessage &message) __asm__("FUN_0905f134");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_version;
    char m_42[66];
    int m_resourceId;
    IconRenderingInformation m_renderingInformation;
};

void CSPHIconrendererProxy::handleMessage(const IconrendererMessage &message)
{
    unsigned id = message.m_id;
    unsigned request = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case 0x202:
    case 0x203:
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_resourceId = message.data().resourceId();
                break;
            case 0x80000001:
                m_resourceId = message.data().resourceId();
                break;
            case 0x80000002:
                m_resourceId = message.data().resourceId();
                m_renderingInformation = message.data().renderingInformation();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = replyMap.m_ids[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}
