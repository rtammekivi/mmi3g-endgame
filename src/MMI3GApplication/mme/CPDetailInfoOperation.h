#ifndef CPDETAILINFOOPERATION_H
#define CPDETAILINFOOPERATION_H

#pragma interface

#include "CPMMEBaseDBLCtrl.h"

struct SMetadataValue {
    unsigned type;
    int m_4;
    CHBString text;
    unsigned long long number;
};

class CMetadataValueList {
public:
    const SMetadataValue &operator[](int i) const __asm__("FUN_083fea48");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[8];
};

struct SMetadata {
    int track;
    CMetadataValueList values;
};

class CMetadataList {
public:
    const SMetadata &operator[](int i) const __asm__("FUN_083fea10");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[11];
};

class CPDetailInfoOperation;

class CPDetailInfoPlayer {
public:
    int requestMetadata(CPDetailInfoOperation *owner, const unsigned long long &mediumID, const CHBString &path, const int &mask) __asm__("FUN_08462718");
    int requestMetadata(CPDetailInfoOperation *owner, int track, const int &mask) __asm__("FUN_0846279c");
    const CMetadataList &metadata() const { return m_metadata; }
    int metadataError() const { return m_metadataError; }

private:
    char m_0[0x1d8];
    CMetadataList m_metadata;
    int m_metadataError;
};

class CPDetailInfoResponses {
public:
    virtual void responseSlot0();
    virtual void responseSlot1();
    virtual void responseSlot2();
    virtual void responseSlot3();
    virtual void responseSlot4();
    virtual void responseSlot5();
    virtual void responseSlot6();
    virtual void responseSlot7();
    virtual void responseSlot8();
    virtual void responseSlot9();
    virtual void responseSlot10();
    virtual void responseSlot11();
    virtual void responseSlot12();
    virtual void responseSlot13();
    virtual void responseSlot14();
    virtual void responseDetailInfo(const SDetailInfo &info);
    virtual void responseSlot16();
    virtual void responseSlot17();
    virtual void responseError(unsigned error);
};

class CPDetailInfoListener {
public:
    virtual void onDetailInfo(const SDetailInfo &info);
};

struct SMetadataEvent {
    int m_0[7];
    unsigned id;
};

class CPDetailInfoOperation {
public:
    void requestDetailInfo(const unsigned long long &entryID, const int &pathLength, const CHBString &path,
                           const unsigned long long &mediumID) __asm__("FUN_087877a0");
    void processMetadataEvent(const SMetadataEvent &event) __asm__("FUN_08787968");

private:
    int m_0[4];
    CPDetailInfoResponses *m_responses;
    CPDetailInfoPlayer *m_player;
    SDetailInfo m_info;
    int m_isQueued;
    unsigned long long m_queuedEntryID;
    CHBString m_queuedPath;
    int m_isQueuedByPath;
    unsigned long long m_queuedMediumID;
    CPDetailInfoListener *m_listener;
};

#endif
