#ifndef CGAUDIOMANAGEMENTFILES_H
#define CGAUDIOMANAGEMENTFILES_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

class CHBMessageStream;

struct CMediaFile {
    bool isSame(const CMediaFile &other) const { return m_id == other.m_id; }

    CMediaFile();
    ~CMediaFile();
    CMediaFile &operator=(const CMediaFile &other) __asm__("FUN_085d4408");

    int m_length;
    int m_id;
    CHBString m_title;
    CHBString m_name;
    CHBString m_album;
    CHBString m_artist;
    CHBString m_genre;
    CHBString m_composer;
    CHBString m_releaseDate;
    CHBString m_publisher;
    CHBString m_comment;
};

class CMediaFileList {
public:
    CMediaFileList();
    void append(const CMediaFile &file) __asm__("FUN_085d6638");
    ~CMediaFileList();
    int count() const { return m_count; }
    CMediaFile &operator[](int index) __asm__("FUN_085d58c0");
    CMediaFile &at(int index) __asm__("FUN_085d4a0c");

private:
    int m_count;
    int m_4[13];
};

struct CMediaFileGroup {
    CMediaFileGroup(const CMediaFileGroup &other);
    ~CMediaFileGroup();

    int m_folderId;
    CMediaFileList m_files;
};

class CMediaFileMap {
public:
    void removeAll() __asm__("FUN_085da480");
    int insert(const int &folderID, const CMediaFileList &files) __asm__("FUN_085d9a44");
    int count() const { return m_count; }
    CMediaFileGroup &operator[](int index) __asm__("FUN_085d6120");
    int indexOf(const int &folderID) const __asm__("FUN_085d7ddc");
    CMediaFileList &value(int index) __asm__("FUN_085d6158");

private:
    int m_count;
    int m_4[19];
};

struct CMediaFolder {
    CMediaFolder();

    CHBString m_name;
    int m_id;
    unsigned short m_countFiles;
};

class CMediaFolderList {
public:
    CMediaFolderList();
    ~CMediaFolderList();
    void append(const CMediaFolder &folder) __asm__("FUN_085d7bdc");
    int count() const { return m_count; }
    CMediaFolder &operator[](int index) __asm__("FUN_085d5888");
    CMediaFolder &at(int index) __asm__("FUN_085d49d4");

private:
    int m_count;
    int m_4[5];
};

struct CMediaFolderGroup {
    CMediaFolderGroup(const CMediaFolderGroup &other);
    ~CMediaFolderGroup();

    int m_folderId;
    CMediaFolderList m_folders;
};

class CMediaFolderMap {
public:
    void removeAll() __asm__("FUN_085dace0");
    int insert(const int &folderID, const CMediaFolderList &folders) __asm__("FUN_085da7ac");
    int indexOf(const int &folderID) const __asm__("FUN_085d9338");
    int count() const { return m_count; }
    const int &key(int index) __asm__("FUN_085d5d60");
    CMediaFolderGroup &operator[](int index) __asm__("FUN_085d5d60");
    CMediaFolderList &value(int index) __asm__("FUN_085d5d74");

private:
    int m_count;
    int m_4[11];
};

struct CMediaPathReply {
    int m_id;
    int m_type;
    unsigned m_size;
    char m_path[604];
};

struct CMediaTextReply {
    int m_id;
    int m_4;
    int m_status;
    char m_text[604];
};

struct CMediaDateReply {
    int m_id;
    int m_4;
    int m_status;
    char m_text[44];
};

class CMediaFileReplies {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void posixFolderEntry(const CMediaPathReply &reply, int status);
    virtual void posixPath(const CMediaPathReply &reply, int status);
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void title(const CMediaTextReply &reply, int status);
    virtual void album(const CMediaTextReply &reply, int status);
    virtual void artist(const CMediaTextReply &reply, int status);
    virtual void genre(const CMediaTextReply &reply, int status);
    virtual void composer(const CMediaTextReply &reply, int status);
    virtual void releaseDate(const CMediaDateReply &reply, int status);
    virtual void publisher(const CMediaTextReply &reply, int status);
    virtual void comment(const CMediaTextReply &reply, int status);
};

enum { ROOT_FOLDER = 0x10000, END_OF_LIST = 0xffff, REPLY_OK = 0, REPLY_NOT_FOUND = 2 };

enum { DISCONNECTED = 0x7fff };

struct CMediaPlayerEvent {
    int m_0[5];
    int m_reason;
    unsigned short m_24;
    unsigned short m_functionId;
};

class CAudioChangerInfo {
public:
    int getByte(const void *parameter, int index) const __asm__("FUN_08c625b0");
    const CHBString &getString(const void *parameter, int index) const __asm__("FUN_08c62308");
    int status(int index) const { return getByte(m_status, index); }
    const CHBString &title(int index) const { return getString(m_titles, index); }
    int type(int index) const { return getByte(m_types, index); }

    char m_0[434];
    unsigned char m_countMedia;
    char m_435[5];
    char m_titles[16];
    char m_status[16];
    char m_types[16];
};

class CAudioContentsInfo {
public:
    int getContents(const void *parameter, int index) const __asm__("FUN_08c63968");
    int contents(int index) const { return getContents(m_contents, index); }

    char m_0[428];
    int m_count;
    char m_432[152];
    char m_contents[16];
};

class CMostNumber {
public:
    unsigned short value() __asm__("FUN_0809d2a8");

private:
    int m_0[18];
};

class CMostRecordData {
public:
    const CHBMessageStream &stream() __asm__("FUN_0809baa4");

private:
    int m_0[12];
};

class CMediaFileInfo {
public:
    CMostNumber &folderId() { return m_folderId; }
    CMostRecordData &data() { return m_data; }

private:
    char m_0[424];
    CMostNumber m_folderId;
    CMostRecordData m_data;
};

class CMediaTagInfo {
public:
    CMostNumber &folderId() { return m_folderId; }
    CMostRecordData &data() { return m_data; }

private:
    char m_0[472];
    CMostNumber m_folderId;
    CMostRecordData m_data;
};

class CMediaFolderInfo {
public:
    CMostRecordData &data() { return m_data; }

private:
    char m_0[496];
    CMostRecordData m_data;
};

class CMostState {
public:
    int value() __asm__("FUN_0809d03c");

private:
    int m_0[6];
};

class CMediaDeckInfo {
public:
    int state() { return m_state.value(); }

private:
    char m_0[424];
    CMostState m_state;
};

class CMediaSourceInfo {
public:
    int setSourceNumber(int number) __asm__("FUN_085d1e5c");
    int requestName(int isNotified) __asm__("FUN_08c5ae20");
};

class CMediaDiskInfo {
public:
    const CHBString &getString(const void *parameter, int index) const __asm__("FUN_08c62308");
    int getShort(const void *parameter, int index) const __asm__("FUN_08c624e0");
    int getLong(const void *parameter, int index) const __asm__("FUN_08c62368");
    const CHBString &title(int index) const { return getString(m_titles, index); }
    const CHBString &name(int index) const { return getString(m_names, index); }
    int fileId(int index) const { return getShort(m_fileIds, index); }
    int length(int index) const { return getLong(m_lengths, index); }
    unsigned char countTracks() const { return m_countTracks; }

private:
    char m_0[434];
    unsigned char m_countTracks;
    char m_435[5];
    char m_titles[16];
    char m_lengths[16];
    char m_fileIds[16];
    char m_names[16];
};

struct CMediaPlayerInfo {
    CMediaDiskInfo *diskInfo() __asm__("FUN_0874fe4e");
    CMediaSourceInfo *sourceInfo() __asm__("FUN_0874fdd8");
    CMediaDeckInfo *deckInfo() __asm__("FUN_0874fdea");
    CMediaFileInfo *fileInfo() __asm__("FUN_0874ff02");
    CMediaTagInfo *tagInfo() __asm__("FUN_0874ff16");
    CMediaFolderInfo *folderInfo() __asm__("FUN_0874feee");
    CAudioChangerInfo *changer() __asm__("FUN_0874fe3a");
    CAudioContentsInfo *contents() __asm__("FUN_0874feda");
    int isConnected() const { return m_connection != DISCONNECTED; }

    int m_0;
    unsigned short m_4;
    unsigned short m_connection;
};

struct CAudioMedium {
    CAudioMedium();

    int m_number;
    int m_state;
    int m_contents;
    CHBString m_name;
    int m_type;
};

class CAudioMediumList {
public:
    CAudioMediumList(const CAudioMediumList &other);
    ~CAudioMediumList();
    int count() const { return m_count; }
    CAudioMedium &operator[](int index) __asm__("FUN_085d4a44");
    void append(const CAudioMedium &medium) __asm__("FUN_085d67c4");
    void removeAll() __asm__("FUN_085d6420");

private:
    int m_count;
    int m_4[7];
};

struct CMediaPathChange {
    int m_medium;
    int m_4;
    char m_path[601];
};

class CSlotStatusList {
public:
    CSlotStatusList();
    ~CSlotStatusList();
    CSlotStatusList &operator=(const CSlotStatusList &other) __asm__("FUN_0844bb40");
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_083c9e78");
    int append(const int &status) __asm__("FUN_083cf2c4");
    void add(const int &status) __asm__("FUN_083cf2c4");

private:
    int m_count;
    int m_4[3];
};

struct CSlotName {
    CSlotName();
    ~CSlotName();
    CSlotName &operator=(const CHBString &name) __asm__("FUN_080641d0");

    int m_text;
};

class CSlotNameList {
public:
    CSlotNameList();
    ~CSlotNameList();
    CSlotNameList &operator=(const CSlotNameList &other) __asm__("FUN_0844c22c");
    void append(const CSlotName &name) __asm__("FUN_085d6c64");

private:
    int m_0[4];
};

struct CLoaderSlots {
    CLoaderSlots();
    ~CLoaderSlots();
    int activeSlot() const { return m_activeSlot; }
    const CSlotStatusList &statuses() const { return m_statuses; }
    void setStatuses(const CSlotStatusList &statuses) { m_statuses = statuses; }
    void setNames(const CSlotNameList &names) { m_names = names; }

    int m_0;
    int m_activeSlot;
    CSlotStatusList m_statuses;
    CSlotNameList m_names;
};

struct CAudioDriveInfo {
    CAudioDriveInfo();
    ~CAudioDriveInfo();
    void setMedium(const CHBString &medium) { m_medium = medium; }
    void setVendor(const CHBString &vendor) { m_vendor = vendor; }
    void setDrive(const CHBString &drive) { m_drive = drive; }
    void setTitle(const CHBString &title) { m_title = title; }
    void setArtist(const CHBString &artist) { m_artist = artist; }
    void setSlots(int slots) { m_slots = slots; }
    void setGenre(const CHBString &genre) { m_genre = genre; }
    void setVersion(const CHBString &version) { m_version = version; }
    void setSerial(const CHBString &serial) { m_serial = serial; }
    void setType(int type) { m_type = type; }

    int m_0;
    CHBString m_medium;
    CHBString m_vendor;
    CHBString m_drive;
    CHBString m_title;
    CHBString m_artist;
    int m_slots;
    CHBString m_genre;
    CHBString m_version;
    CHBString m_serial;
    int m_type;
};

class CLoaderInfoListener {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void mediaReady();
    virtual void loaderInfo(const int &mechanicalStatus, const int &discStatus, const int &doorStatus, const CLoaderSlots &slots);
    virtual void slot19();
    virtual void driveInfo(const CAudioDriveInfo &info);
};

class CGAudioManagementDevCtrl {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void requestDeviceState();
    virtual void disconnected();
    virtual void slot12();
    virtual void updateMedium();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void requestLoaderInfo();
    virtual void playbackStateChanged();
    virtual void slot30();
    virtual void slot31();
    virtual void mediaCountChanged();
    virtual void allFilesReceived();
    virtual void mediumPathChanged(const CMediaPathChange &change);
    void updateDeckState() __asm__("FUN_085dad1c");
    void stopDeck() __asm__("FUN_085d4bc0");
    void requestAll() __asm__("FUN_085d3f40");
    void handleUpdate(const CMediaPlayerEvent &event) __asm__("FUN_085db51c");
    void handleError(const CMediaPlayerEvent &event) __asm__("FUN_085db234");
    void processEvent(const CMediaPlayerEvent &event) __asm__("FUN_085db7f0");
    void updateMediaList() __asm__("FUN_085d67e0");
    void sendLoaderInfo() __asm__("FUN_085d6c80");
    void dumpStatus() __asm__("FUN_085d7638");
    CHBString getPath(int id) __asm__("FUN_085d5d8c");
    void handleDiskInfo() __asm__("FUN_085d9f44");
    void handleFileInfo() __asm__("FUN_085d9a80");
    void handleTagInfo() __asm__("FUN_085d7e40");
    void handleFolderInfo() __asm__("FUN_085da7e8");
    void handlePOSIXGetFolderEntry(const int &entry) __asm__("FUN_085d939c");
    void handlePOSIXGetPath(const int &id) __asm__("FUN_085d903c");
    void requestDriveInfo() __asm__("FUN_085d50e0");


private:
    CHBString activeMediumName();
    CLoaderInfoListener *m_loaderListener;
    CMediaFileReplies *m_replies;
    int m_12[8];
    CMediaPlayerInfo *m_player;
    int m_48[2];
    CAudioMediumList m_media;
    unsigned char m_activeMedium;
    int m_playbackState;
    int m_loaderState;
    int m_100[3];
    int m_mediaState;
    int m_oldMediaState;
    unsigned m_playedId;
    unsigned m_timePosition;
    int m_128;
    int m_folderId;
    int m_nextFile;
    int m_nextFolder;
    int m_countListedFiles;
    int m_countFiles;
    int m_countReceivedFiles;
    CMediaFileMap m_files;
    CMediaFolderMap m_folders;
    int m_oldStyleFBlock;
    CHBString m_sourceName;
    int m_status;
    int m_error;
    int m_isInitDelivered;
    int m_isDisconnected;
    int m_308;
    int m_312;
    int m_wasDisconnected;
    int m_isConnected;
};

#endif
