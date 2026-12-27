#ifndef CSGEXTERNALMEDIAPLAYERDEVCTRL_H
#define CSGEXTERNALMEDIAPLAYERDEVCTRL_H

#include "CHBString.h"

#pragma interface

struct CRequestId {
    long long m_id;
    int m_client;
};

struct CDevctlCommand {
    unsigned m_code;
    int m_maxWrite;
    int m_maxRead;
};

struct CPlayPosition {
    int m_position;
    int m_unit;
};

struct CSlotInfo {
    int m_data[153];
};

struct CEntryRequest {
    int m_data[154];
};

struct CPublisherRequest {
    int m_data[14];
};

struct CAttributeRequest {
    int m_tag;
    int m_index;
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CExternalMediaPlayerNotification {
public:
    CExternalMediaPlayerNotification();
    virtual ~CExternalMediaPlayerNotification();
    virtual void base08();
    virtual void base0c();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void base44();
    virtual void base48();
    virtual void base4c();
    virtual void base50();
    virtual void base54();
    virtual void base58();
    virtual void base5c();
    virtual void base60();

private:
    int m_4[26];
};

class CDevctlHandler {
public:
    CDevctlHandler();
    virtual ~CDevctlHandler();
    virtual void handler08();
    virtual void handler0c();
    virtual void handler10();
    virtual void handler14();
    virtual void devctl(void *context, const CRequestId &id, const CDevctlCommand *command);
    virtual void release(void *context, const CRequestId &id);
    virtual void handler20();
};

class CExternalMediaPlayerResult {
public:
    CExternalMediaPlayerResult();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void selectedSlotResult(const int *slot, int error);
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual ~CExternalMediaPlayerResult();
};

class CExternalMediaPlayerConsumer {
public:
    virtual ~CExternalMediaPlayerConsumer();
    virtual void start(int configuration);
    virtual void stopConsumer();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual int play();
    virtual int pause();
    virtual int resume();
    virtual int stop();
    virtual int nextTrack();
    virtual int previousTrack();
    virtual int fastForward();
    virtual int fastRewind();
    virtual int setTrackPosition(const CPlayPosition &value);
    virtual int setTimePosition(const CPlayPosition &value);
    virtual int selectSlot(const int &value);
    virtual void requestStatus();
    virtual void requestPlayTime();
    virtual void requestTrackPosition();
    virtual void requestTimePosition();
    virtual void requestMediaType();
    virtual void requestSelectedSlot();
    virtual void requestSlotInfo(const CSlotInfo &request);
    virtual void requestFolderEntry(const CEntryRequest &request);
    virtual void requestPath(const CEntryRequest &request);
    virtual void requestAttribute(const CAttributeRequest &request);
    virtual void requestRandomMode();
    virtual void requestScanMode();
    virtual void requestRepeatMode();
    virtual void requestSong(const CEntryRequest &request);
    virtual void requestAlbum(const CEntryRequest &request);
    virtual void requestArtist(const CEntryRequest &request);
    virtual void requestGenre(const CEntryRequest &request);
    virtual void requestComposer(const CEntryRequest &request);
    virtual void requestPublisher(const CPublisherRequest &request);
    virtual void requestFileName(const CEntryRequest &request);
    virtual void requestComment(const CEntryRequest &request);
    virtual int setRandomMode(const int &value);
    virtual int setScanMode(const int &value);
    virtual int setRepeatMode(const int &value);
    virtual void requestCapabilities();
    virtual int eject();
    virtual int load();
};

class CExternalMediaPlayerConfiguration {
public:
    virtual CExternalMediaPlayerConfiguration *instance();
    virtual int configuration();
    virtual void vf08();
    virtual void release();
    virtual CExternalMediaPlayerConsumer *createConsumer(CExternalMediaPlayerNotification *notification,
        CExternalMediaPlayerResult *result);
    virtual const char *deviceName();
};

class CDevctlThread {
public:
    CDevctlThread(const char *name, int priority, CDevctlHandler *handler, const char *description);
    virtual ~CDevctlThread();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    int deliver(const CRequestId &id, const void *data, int size, int error) __asm__("FUN_08c75724");

private:
    int m_4[101];
};

class CExternalMediaPlayerEventList {
public:
    CExternalMediaPlayerEventList();
    ~CExternalMediaPlayerEventList();
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_0806baf8");
    void remove(int first, int last) __asm__("FUN_080dda68");

private:
    int m_count;
    int m_4[3];
};

class CSGExternalMediaPlayerDevCtrl : public CHBObject,
                                      public CExternalMediaPlayerNotification,
                                      public CDevctlHandler,
                                      public CExternalMediaPlayerResult {
public:
    CSGExternalMediaPlayerDevCtrl(CExternalMediaPlayerConfiguration *configuration);
    virtual ~CSGExternalMediaPlayerDevCtrl();
    void operator delete(void *object) __asm__("FUN_0807e414");
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void selectedSlotResult(const int *slot, int error) __asm__("FUN_08f93334");
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void devctl(void *context, const CRequestId &id, const CDevctlCommand *command) __asm__("FUN_08f91080");
    virtual void release(void *context, const CRequestId &id) __asm__("FUN_08f90674");

private:
    CSGExternalMediaPlayerDevCtrl *self() __asm__("FUN_08f90000");
    const char *eventName(int event) __asm__("FUN_08f90010") __attribute__((const));
    void dumpQueue() __asm__("FUN_08f90ff4");
    void enqueue(int event) __asm__("FUN_08f920ec");

    CExternalMediaPlayerConsumer *m_consumer;
    CExternalMediaPlayerConfiguration *m_configuration;
    CDevctlThread *m_worker;
    CDevctlThread *m_signal;
    CRequestId m_statusRequest;
    CRequestId m_playTimeRequest;
    CRequestId m_trackPositionRequest;
    CRequestId m_timePositionRequest;
    CRequestId m_mediaTypeRequest;
    CRequestId m_selectedSlotRequest;
    CRequestId m_slotInfoRequest;
    CRequestId m_notificationRequest;
    CRequestId m_folderEntryRequest;
    CRequestId m_attributeRequest;
    CRequestId m_randomModeRequest;
    CRequestId m_scanModeRequest;
    CRequestId m_repeatModeRequest;
    CRequestId m_selectSlotRequest;
    CRequestId m_songRequest;
    CRequestId m_albumRequest;
    CRequestId m_artistRequest;
    CRequestId m_genreRequest;
    CRequestId m_composerRequest;
    CRequestId m_publisherRequest;
    CRequestId m_fileNameRequest;
    CRequestId m_commentRequest;
    CRequestId m_capabilitiesRequest;
    CRequestId m_pathRequest;
    CExternalMediaPlayerEventList m_queue;
};

extern const CRequestId invalidRequest __asm__("d_09940010");
extern const char externalMediaPlayerFile[] __asm__("s_0994001c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAssertFailed(int line, const char *file, const char *message) __asm__("FUN_0807eea8");

#endif
