/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#pragma interface

struct CHBMessage {
    enum { Response = 0x200, RequestError, Attribute, AttributeError, RequestRejected, RequestCancelled };

    char m_0[24];
    int m_type;
    unsigned m_id;
    int m_sequence;
};

extern const char sourceFile[] __asm__("s_0951b5e4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum { Valid = 2 };

class CSGDriveControlProxy {
public:
    const int &discType() const { return m_discType; }
    int discTypeState() const { return m_discTypeState; }
    const int &discState() const { return m_discState; }
    int discStateState() const { return m_discStateState; }
    const int &region() const { return m_region; }
    int regionState() const { return m_regionState; }
    const int &mediaState() const { return m_mediaState; }
    int mediaStateState() const { return m_mediaStateState; }
    const int &drive() const { return m_drive; }
    int driveState() const { return m_driveState; }
    const int &slot() const { return m_slot; }
    int slotState() const { return m_slotState; }
    const int &loader() const { return m_loader; }
    int loaderState() const { return m_loaderState; }
    const int &lockState() const { return m_lockState; }
    int lockStateState() const { return m_lockStateState; }
    const int &version() const { return m_version; }
    int versionState() const { return m_versionState; }

private:
    char m_0[100];
    int m_lockStateState;
    int m_versionState;
    int m_driveState;
    int m_discTypeState;
    int m_discStateState;
    int m_regionState;
    int m_mediaStateState;
    int m_slotState;
    int m_loaderState;
    int m_discType;
    int m_discState;
    int m_region;
    int m_mediaState;
    char m_152[36];
    int m_drive;
    int m_slot;
    int m_loader;
    int m_lockState;
    char m_204[40];
    int m_version;
};

class CSGDriveControlClientBase {
public:
    virtual ~CSGDriveControlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0844946c");
    virtual void onDriveRejected(int reason);
    virtual void onResetDone();
    virtual void onResetRejected(int reason);
    virtual void onLoadRejected(int reason);
    virtual void onEjectRejected(int reason);
    virtual void onLockRejected(int reason);
    virtual void onStatusRejected(int reason);
    virtual void onVersionRejected(int reason);
    virtual void onStatus(const int &discType, const int &discState, const int &region, const int &mediaState);
    virtual void onSlotRejected(int reason);
    virtual void onSlot(const int &drive, int slot, const int &loader);
    virtual void onLoaderRejected(int reason);
    virtual void onLockState(const int &lockState);
    virtual void onRegionRejected(int reason);
    virtual void onVersion(const int &version);
    virtual void onLoader(const int &loader);
    virtual void onPowerRejected(int reason);
    virtual void onSpeedRejected(int reason);
    virtual void onModeRejected(int reason);
    virtual void onRequestFailed(unsigned id);

private:
    void onRequestRejected(int type, unsigned id);
    void onResponse(int type, unsigned id);

    char m_4[16];
    CSGDriveControlProxy *m_proxy;
    int m_sequence;
};

inline void CSGDriveControlClientBase::onRequestRejected(int type, unsigned id)
{
    switch (id) {
    case 4:
        onStatusRejected(type);
        break;
    case 5:
        onSlotRejected(type);
        break;
    case 12:
        onModeRejected(type);
        break;
    case 7:
        onRegionRejected(type);
        break;
    case 6:
        onLoaderRejected(type);
        break;
    case 2:
        onEjectRejected(type);
        break;
    case 11:
        onSpeedRejected(type);
        break;
    case 9:
        onDriveRejected(type);
        break;
    case 0:
        onResetRejected(type);
        break;
    case 1:
        onLoadRejected(type);
        break;
    case 8:
        onVersionRejected(type);
        break;
    case 3:
        onLockRejected(type);
        break;
    case 10:
        onPowerRejected(type);
        break;
    }
}

inline void CSGDriveControlClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case 0x80000000:
        if (type == CHBMessage::Response) {
            int driveState = m_proxy->driveState();
            const int &drive = m_proxy->drive();
            bool driveValid = false;
            if (driveState == Valid)
                driveValid = true;
            int slotState = m_proxy->slotState();
            const int &slot = m_proxy->slot();
            bool slotValid = false;
            if (driveValid && slotState == Valid)
                slotValid = true;
            int loaderState = m_proxy->loaderState();
            const int &loader = m_proxy->loader();
            if (slotValid && loaderState == Valid) {
                onSlot(drive, slot, loader);
                return;
            }
        }
        break;
    case 0x80000002:
        if (type == CHBMessage::Response) {
            int versionState = m_proxy->versionState();
            const int &version = m_proxy->version();
            if (versionState == Valid) {
                onVersion(version);
                return;
            }
        }
        break;
    case 0x80000001:
        if (type == CHBMessage::Response) {
            int lockStateState = m_proxy->lockStateState();
            const int &lockState = m_proxy->lockState();
            if (lockStateState == Valid) {
                onLockState(lockState);
                return;
            }
        }
        break;
    case 0x80000004:
        if (type == CHBMessage::Response) {
            int loaderState = m_proxy->loaderState();
            const int &loader = m_proxy->loader();
            if (loaderState == Valid) {
                onLoader(loader);
                return;
            }
        }
        break;
    case 0x80000005:
        if (type == CHBMessage::Response) {
            onResetDone();
            return;
        }
        break;
    case 0x80000003:
        if (type == CHBMessage::Response) {
            int discTypeState = m_proxy->discTypeState();
            const int &discType = m_proxy->discType();
            bool discTypeValid = false;
            if (discTypeState == Valid)
                discTypeValid = true;
            int discStateState = m_proxy->discStateState();
            const int &discState = m_proxy->discState();
            bool discStateValid = false;
            if (discTypeValid && discStateState == Valid)
                discStateValid = true;
            int regionState = m_proxy->regionState();
            const int &region = m_proxy->region();
            bool regionValid = false;
            if (discStateValid && regionState == Valid)
                regionValid = true;
            int mediaStateState = m_proxy->mediaStateState();
            const int &mediaState = m_proxy->mediaState();
            if (regionValid && mediaStateState == Valid) {
                onStatus(discType, discState, region, mediaState);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CSGDriveControlClientBase::onMessage(CHBMessage *msg)
{
    if (m_proxy == 0) {
        hbAssertFailed(225, sourceFile);
        return;
    }
    int type = msg->m_type;
    unsigned id = msg->m_id;
    m_sequence = msg->m_sequence;
    switch (type) {
    case CHBMessage::RequestRejected:
    case CHBMessage::RequestCancelled:
        onRequestRejected(type, id);
        break;
    case CHBMessage::Response:
    case CHBMessage::RequestError:
        onResponse(type, id);
        break;
    }
}
