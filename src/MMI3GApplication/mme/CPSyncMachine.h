#ifndef CPSYNCMACHINE_H
#define CPSYNCMACHINE_H

#include "CHBList.h"
#include "CHBString.h"

struct CSyncJob {
    CSyncJob(const CSyncJob &job);
    ~CSyncJob();

    int m_id;
    long long m_msid;
    int m_options;
    int m_passes;
    int m_resumable;
    int m_fileSync;
    CHBString m_path;
    int m_instance;
    int m_syncId;
    unsigned long long m_time;
};

template <> CSyncJob &CHBList<CSyncJob>::operator[](int i);
template <> void CHBList<CSyncJob>::append(const CSyncJob &job);
template <> void CHBList<CSyncJob>::insert(int index, int n, const CSyncJob *jobs);
template <> void CHBList<CSyncJob>::remove(int first, int last);

struct SPlayerModelEvent;
struct SMediastoreModel;

const char *instanceName(int instance) __asm__("FUN_0879eaac");

class CPSyncMachine {
public:
    void doSync(const CSyncJob &job) __asm__("FUN_0879f468");
    void enqueue(const CSyncJob &job) __asm__("FUN_0879f200");
    void startSync(const CSyncJob &job) __asm__("FUN_0879eb2c");
    void abortSync() __asm__("FUN_0879ec4c");
    const char *stateName() __asm__("FUN_0879ea54");
    void onMediastoreModel(const SPlayerModelEvent &event) __asm__("FUN_087a0318");
    void processQueue() __asm__("FUN_0879fa2c");
    void notifySync(int reason, const long long &msid) __asm__("FUN_087a008c");

private:
    enum State {
        IDLE,
        STARTING_SYNC,
        STARTING_SYNC_NEED_TO_SUSPEND,
        SYNCING,
        ABORTING
    };

    int m_0[4];
    int m_lastJobID;
    int m_enabled;
    unsigned m_state;
    CSyncJob m_current;
    CHBList<CSyncJob> m_queue;
    SMediastoreModel *m_mediastore;
};

#endif
