#ifndef CPROFILEMANAGERINSERTPHONEDATA_H
#define CPROFILEMANAGERINSERTPHONEDATA_H

#include "CProfileManagerCommand.h"

#pragma interface

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    bool operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

struct CHBTimerEvent {
    int m_0[5];
    const CHBTimer *m_timer;
};

class CProfileManagerInsertPhoneData : public CProfileManagerCommand, public CHBTimerListener {
public:
    CProfileManagerInsertPhoneData();
    virtual ~CProfileManagerInsertPhoneData();
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_0889c894");
    virtual void performCommand() __asm__("FUN_0889c998");
    virtual void processEvent(const CHBTimerEvent *event) __asm__("FUN_0889ca0c");

private:
    typedef void (CProfileManagerInsertPhoneData::*Step)();

    void insertEntries() __asm__("FUN_0889c93c");
    void executeNextTransaction() __asm__("FUN_0889c7b8");
    void retryTransaction() __asm__("FUN_0889c754");
    void insertPersons() __asm__("FUN_0889cec4");
    void insertPhones() __asm__("FUN_0889cdec");
    void insertAddresses() __asm__("FUN_0889cc10");

    static Step s_steps[3] __asm__("d_09a50230");

    unsigned m_step;
    int m_32;
    CHBDmsSqlTransaction *m_transaction;
    CHBTimer *m_timer;
    int m_retries;
    int m_48;
    unsigned m_meStorageId;
    unsigned m_simStorageId;
    unsigned m_limit;
    CHBString m_meHashcode;
    CHBString m_simHashcode;
};

#endif
