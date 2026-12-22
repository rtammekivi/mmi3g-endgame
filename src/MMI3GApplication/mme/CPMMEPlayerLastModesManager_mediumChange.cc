/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CPMMEPresCtrlParts.h"

extern const CHBTraceInfo traceMediumChange __asm__("d_09cf9c54");
extern const char sMediumInserted[] __asm__("s_0960cba0");
extern const char sMediumRemoved[] __asm__("s_0960cbfc");

struct SMediaUpdate {
    char m_0[28];
    int id;
};

struct SMediumChange {
    unsigned long long mediumID;
    unsigned change;
};

class CMediumChangeList {
public:
    void append(const SMediumChange &change) __asm__("FUN_087b41c8");

private:
    int m_count;
};

class CMediumChangeSource {
public:
    const unsigned &change() const { return m_change; }
    const unsigned long long &mediumID() const { return m_mediumID; }

private:
    char m_0[232];
    unsigned m_change;
    unsigned long long m_mediumID;
};

class CPMMEPlayerLastModesManager {
public:
    void remove(const unsigned long long &deviceID, const unsigned long long &mediumID, const CHBString &serialNumber,
                int slotType) __asm__("FUN_087b3478");
    void onMediumChange(const SMediaUpdate *update) __asm__("FUN_087b41f0");

private:
    char m_0[224];
    CPMMEMediaBaseModel *m_model;
    CMediumChangeSource *m_changes;
    CMediumChangeList m_pendingChanges;
};

void CPMMEPlayerLastModesManager::onMediumChange(const SMediaUpdate *update)
{
    CHBTrace trace(&traceMediumChange);
    if (update->id == (int)0x80000001) {
        const unsigned long long &mediumID = m_changes->mediumID();
        SMediumChange pending;
        pending.mediumID = mediumID;
        unsigned change = m_changes->change();
        if (change == 0 || change == 1) {
            switch (change) {
            case 0:
                if (m_model->startupState() == 2 && m_model->dmsState() == 1) {
                    if (trace.isEnabled(64)) {
                        trace.debug(sMediumInserted, mediumID);
                    }
                    pending.change = change;
                    m_pendingChanges.append(pending);
                }
                break;
            case 1:
                if (m_model->startupState() == 2 && m_model->dmsState() == 1) {
                    if (trace.isEnabled(64)) {
                        trace.debug(sMediumRemoved, mediumID);
                    }
                    int state = m_model->mediaState();
                    const CMediaEntryList &media = m_model->media();
                    if (state != 2) {
                        return;
                    }
                    for (int i = 0; i < media.size(); i++) {
                        const SMediaEntry &entry = media[i];
                        if (entry.mediaID == mediumID) {
                            remove(entry.deviceID, entry.mediaID, entry.name, entry.slotType);
                        }
                    }
                }
                break;
            }
        }
    }
}
