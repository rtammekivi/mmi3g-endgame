#ifndef CGMEDIADETECTORWORKER_H
#define CGMEDIADETECTORWORKER_H
#pragma interface

#include "../mme/CDMSFacade.h"
#include "CInternalDriveWorker.h"

enum EMediaDetectorState {
    MEDIADETECTORSTATE_DEVICE_ERROR = 1,
    MEDIADETECTORSTATE_MATCHED,
    MEDIADETECTORSTATE_UNMATCHED
};

class CMediaDetectorMountpoint {
public:
    CMediaDetectorMountpoint();
    CMediaDetectorMountpoint(const CHBString &rule, const CHBString &device, const CHBString &mountPath,
                             const int &state);
    virtual ~CMediaDetectorMountpoint();
    CMediaDetectorMountpoint &operator=(const CMediaDetectorMountpoint &other) __asm__("FUN_0846791c");
    int matches(const CHBString &name) const __asm__("FUN_08467a38");
    void send() __asm__("FUN_083d23d4");

    CHBString m_rule;
    CHBString m_device;
    CHBString m_mountPath;
    int m_state;
};

struct CMediaDetectorConfig {
    CMediaDetectorConfig();
    CMediaDetectorConfig(const CMediaDetectorConfig &config);
    virtual ~CMediaDetectorConfig();

    CHBString m_path;
    CDmsStringList m_rules;
    CHBString m_changeRule;
    int m_pollInterval;
    int m_restartDelay;
};

struct CMediaDetectorWatch {
    int m_file;
    CMediaDetectorMountpoint m_mountpoint;
};

class CMediaDetectorWatchList {
public:
    CMediaDetectorWatchList(int capacity);
    ~CMediaDetectorWatchList();
    int count() const { return m_count; }
    CMediaDetectorWatch &operator[](int index) __asm__("FUN_083d1a28");
    void add(const int &file, const CMediaDetectorMountpoint &mountpoint) __asm__("FUN_083d2120");

private:
    int m_count;
    int m_12[10];
};

class CMediaDetectorWorker : public CHBWorkerThread {
public:
    CMediaDetectorWorker(const CMediaDetectorConfig &config);
    virtual ~CMediaDetectorWorker();
    virtual int execute() __asm__("FUN_083d2674");

private:
    int openRules() __asm__("FUN_083d2184");
    void onRulesChanged(const CHBString &device, const CHBString &rule) __asm__("FUN_083d23f4");
    void onRuleMatched(int file, const CMediaDetectorMountpoint &mountpoint, const CHBString &device)
        __asm__("FUN_083d2468");

    CMediaDetectorWatchList m_watches;
    CHBString m_changeRule;
    int m_pollInterval;
    int m_isOpened;
    const CMediaDetectorConfig m_config;
};

#endif
