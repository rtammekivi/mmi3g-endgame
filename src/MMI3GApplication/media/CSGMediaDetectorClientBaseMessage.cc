/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09952280");

enum CSGMediaDetectorState {
    MediaDetectorStateMax = 0x7fffffff
};

struct CMediaDetectorDevices {
    int m_0[8];
};

struct CMediaDetectorSlots {
    int m_0[6];
};

struct CMediaDetectorValue176 {
    int m_0;
};

struct CMediaDetectorValue180 {
    int m_0;
};

struct CMediaDetectorValue184 {
    int m_0;
};

class CSGMediaDetectorBroker {
public:
    int m_0[25];
    CMediaDetectorDevices m_devices;
    CMediaDetectorSlots m_slots;
    int m_slotState;
    int m_deviceState;
    int m_164;
    int m_168;
    int m_172;
    CMediaDetectorValue176 m_176;
    CMediaDetectorValue180 m_180;
    CMediaDetectorValue184 m_184;
};

class CSGMediaDetectorClientBase {
public:
    virtual ~CSGMediaDetectorClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fb72a8");
    virtual void onDevices(const CMediaDetectorDevices &devices, const CSGMediaDetectorState &state);
    virtual void onSlots(const CMediaDetectorSlots &slots, const CSGMediaDetectorState &state);
    virtual void onResponse(const CMediaDetectorValue176 &first, const CMediaDetectorValue180 &second,
                            const CMediaDetectorValue184 &third);
    virtual void onError(int code);

private:
    int m_4[4];
    CSGMediaDetectorBroker *m_broker;
    int m_24;
};

void CSGMediaDetectorClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(131, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGMediaDetectorState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000001:
            value = (CSGMediaDetectorState)m_broker->m_deviceState;
            onDevices(m_broker->m_devices, value);
            break;
        case 0xc0000000:
            value = (CSGMediaDetectorState)m_broker->m_slotState;
            onSlots(m_broker->m_slots, value);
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
                int firstState = m_broker->m_168;
                const CMediaDetectorValue176 &first = m_broker->m_176;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_164;
                const CMediaDetectorValue180 &second = m_broker->m_180;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_172;
                const CMediaDetectorValue184 &third = m_broker->m_184;
                valid = valid && thirdState == 2;
                if (valid) {
                    onResponse(first, second, third);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            onError(code);
        break;
    }
}
