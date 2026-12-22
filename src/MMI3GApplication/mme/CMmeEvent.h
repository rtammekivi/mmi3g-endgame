#ifndef CMMEEVENT_H
#define CMMEEVENT_H

#pragma interface

#include "CGMmeIf.h"
#include "CGMmeRipIf.h"
#include "CMmeApi.h"

struct CMmeStoreData {
    unsigned long long m_mediaId;
    int m_syncId;
    CMediaStoreChange m_change;
};

struct CMmeFolderData {
    unsigned long long m_mediaId;
    unsigned long long m_folderId;
    int m_pass;
    int m_files;
    int m_folders;
    char m_28[12];
};

struct CMmeStateData {
    unsigned long long m_mediaId;
    int m_oldState;
    int m_newState;
    int m_slotType;
    int m_storageType;
};

struct CMmeSyncErrorData {
    int m_type;
    unsigned long long m_mediaId;
    int m_syncId;
    int m_param;
};

struct CMmeCopyErrorData {
    int m_type;
    unsigned long long m_copyId;
    unsigned long long m_mediaId;
};

struct CMmeRawData {
    char m_0[48];
};

struct CMmeSyncStatusList {
    CMmeSyncStatus m_entries[8];
};

class CMmeEvent {
public:
    CMmeEvent(int type, unsigned long long data);
    CMmeEvent(int type, const CMmeStoreData &store, const CMmeSyncStatusList &states, unsigned stateCount);
    CMmeEvent(int type, const CMmeFolderData &folder);
    CMmeEvent(const CMmeStateData &state);
    CMmeEvent(const CMmeSyncErrorData &error);
    CMmeEvent(const CMmeEvent &other);
    virtual ~CMmeEvent();

    int type() const { return m_type; }
    unsigned long long data() const { return m_data; }
    CMmeSyncStatusList states() const { return m_states; }
    unsigned stateCount() const { return m_stateCount; }

    int m_type;
    union {
        unsigned long long m_data;
        CMmeStoreData m_store;
        CMmeFolderData m_folder;
        CMmeStateData m_state;
        CMmeSyncErrorData m_syncError;
        CRipEvent m_copy;
        CMmeCopyErrorData m_copyError;
        CMmeRawData m_raw;
    };
    CMmeSyncStatusList m_states;
    unsigned m_stateCount;
    char m_252[4];
};

class CMmeEventMessage;

class CMmeEventReceiver {
public:
    CMmeEventReceiver();
    virtual ~CMmeEventReceiver();
    virtual void onEvent(const CMmeEventMessage &message);

private:
    int m_4[3];
};

class CMmeEventMessage {
public:
    CMmeEventMessage(const CMmeEvent &event);
    virtual ~CMmeEventMessage();
    virtual void vf2();
    virtual void post();
    void setReceiver(CMmeEventReceiver *receiver) { m_receiver = receiver; }
    const CMmeEvent &event() const { return m_event; }
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

    CMmeEventReceiver *m_receiver;
    char m_8[16];
    CMmeEvent m_event;
};

CMmeEventMessage *createMmeEventMessage(const CMmeEvent &event) __asm__("FUN_083d4420");

#endif
