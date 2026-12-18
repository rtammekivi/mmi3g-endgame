/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CHBProcessC1ERKS_=0x0804c38e _ZN10CHBProcessC1Ev=0x0804c32c _ZN11CHBDriveKeyC1EiiRK10CHBProcess=0x0806291c _ZN13CHBDriveStateD1Ev=0x0805b37e _ZN19CSGDriveHandlerImpl8onNotifyEP21CSGDriveHandlerNotify=0x080688b8 */
struct CHBProcess {
    CHBProcess();
    CHBProcess(const CHBProcess &other);
    char m_0[8];
};

struct CHBDriveKey {
    CHBDriveKey(int id, int flag, const CHBProcess &process);
    int m_0[4];
};

struct CHBDriveState {
    ~CHBDriveState();
    int m_0[2];
};

enum CHBDriveId {
    driveIdMax = 0x7fffffff
};

struct CSGDriveHandlerNotify {
    char m_0[20];
    CHBProcess m_process;
    char m_28[16];
    int m_kind;
    int m_id;

    CHBProcess process() const { return m_process; }
    CHBDriveId driveId() const { return (CHBDriveId)m_id; }
};

struct CHBDriveKeyList {
    int indexOf(const CHBDriveKey &key) const __asm__("FUN_08062ca4");
    void remove(const CHBDriveKey &key) __asm__("FUN_08063280");
    int insert(const CHBDriveKey &key) __asm__("FUN_08063194");
    int m_0[8];
};

struct CSGDriveHandlerInfo;
CSGDriveHandlerInfo *newDriveHandlerInfo(void *self, const CHBDriveKey *key) __asm__("FUN_08068878");
void setInfoState(CSGDriveHandlerInfo *info, const CHBDriveState *state) __asm__("FUN_080711d8");

class CSGDriveHandlerImpl {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBDriveState state();
    virtual void vf4();
    virtual void vf5();
    virtual void driveAdded(const CHBDriveId &id);
    virtual void driveRemoved(const CHBDriveId &id);

    void onNotify(CSGDriveHandlerNotify *msg);
    void getDrives(const CHBProcess &process, int *ids, int *count) __asm__("FUN_08071958");
    void post(CSGDriveHandlerInfo *info) __asm__("FUN_080714a4");

    char m_4[12];
    CHBDriveKeyList m_list;
};

void CSGDriveHandlerImpl::onNotify(CSGDriveHandlerNotify *msg)
{
    int kind = msg->m_kind;
    if (kind == 0x104) {
        int ids[4];
        int count = 4;
        getDrives(msg->m_process, ids, &count);
        for (int i = 0; i < count; i++) {
            CHBDriveKey key(ids[i], -1, CHBProcess());
            if (m_list.indexOf(key) < 0)
                driveRemoved((CHBDriveId)ids[i]);
        }
        return;
    }
    CHBDriveKey key(msg->m_id, 0, msg->process());
    CHBDriveKey any(msg->m_id, -1, CHBProcess());
    if (kind == 0x102) {
        if (m_list.indexOf(key) >= 0) {
            m_list.remove(key);
            if (m_list.indexOf(any) < 0)
                driveRemoved(msg->driveId());
        }
    }
    if (kind == 0x101) {
        if (m_list.indexOf(any) < 0)
            driveAdded(msg->driveId());
        m_list.insert(key);
        if (msg->m_id == -2) {
            CSGDriveHandlerInfo *info = newDriveHandlerInfo(this, &key);
            setInfoState(info, &state());
            if (info)
                post(info);
        }
    }
}
