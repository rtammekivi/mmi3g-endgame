/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

inline void *operator new(unsigned, void *p) { return p; }

void *hbMemset(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");

struct SDVDReadyState {
    SDVDReadyState() { hbMemset(this, 0, sizeof(*this)); }

    long long m_stamp;
    long long m_entryID;
    long long m_startPosition;
    int m_state;
    int m_timePos;
    int m_playmode;
    int m_24;
};

struct SDVDTrackInfo {
    long long m_id;
    CHBString m_title;
    int m_12;
    CHBString m_artist;
    long long m_20;
    long long m_28;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
    long long m_64;
    long long m_72;
    long long m_80;
    int m_88;
};

struct CPDVDPlayerPresCtrlRaw {
    char *m_vptr0;
    char m_4[28];
    char *m_vptr32;
    char m_36[12];
    char *m_vptr48;
    char m_52[8];
    char *m_vptr60;
    char m_64[12];
    char *m_vptr76;
    char m_80[12];
    char m_folderCache[0x73c - 92];
    char m_video[40];
    int m_videoStandard;
    char m_videoInfo[20];
    char m_position[12];
    SDVDReadyState m_ready;
    SDVDTrackInfo m_trackInfo;
    char m_language[4];
};

extern char vtblPlayer[] __asm__("d_095f6b38");
extern char vtblPlayer32[] __asm__("d_095f6bfc");
extern char vtblPlayer48[] __asm__("d_095f6c9c");
extern char vtblPlayer60[] __asm__("d_095f6cb4");
extern char vtblPlayer76[] __asm__("d_095f6cc8");
extern const char namePersistence[] __asm__("s_095f6cec");
extern const char emptyText[] __asm__("s_095f6d00");

void ctorPlayerBase(CPDVDPlayerPresCtrlRaw *self, const int *config) __asm__("FUN_087ad560");
void ctorPersistenceClient(void *p, const char *name) __asm__("FUN_08718948");
void ctorPlayerListener(void *p) __asm__("FUN_08459970");
void ctorDriveListener(void *p) __asm__("FUN_08463170");
void ctorFolderCache(void *p, int hub, const int &mode) __asm__("FUN_087c2ff0");
void ctorVideoInfo(void *p) __asm__("FUN_083f6544");
void ctorPlayPosition(void *p) __asm__("FUN_09182524");
void ctorTrackInfo(SDVDTrackInfo *p) __asm__("FUN_0878f5bc");
void ctorLanguage(void *p, int a, int b) __asm__("FUN_083f2ce2");
void persistenceRequest(void *p, unsigned id, int start) __asm__("FUN_08718b30");
void persistenceRead(void *p, int device, int key, int size) __asm__("FUN_0858904c");

void ctorPlayer(CPDVDPlayerPresCtrlRaw *self, const int *config, int hub) __asm__("FUN_0878f638");

void ctorPlayer(CPDVDPlayerPresCtrlRaw *self, const int *config, int hub)
{
    ctorPlayerBase(self, config);
    ctorPersistenceClient(&self->m_vptr32, namePersistence);
    ctorPlayerListener(&self->m_vptr60);
    char **driveListener = &self->m_vptr76;
    ctorDriveListener(driveListener);
    self->m_vptr0 = vtblPlayer;
    self->m_vptr32 = vtblPlayer32;
    self->m_vptr48 = vtblPlayer48;
    self->m_vptr60 = vtblPlayer60;
    *driveListener = vtblPlayer76;
    ctorFolderCache(self->m_folderCache, hub, 0);
    self->m_videoStandard = 0;
    ctorVideoInfo(self->m_videoInfo);
    ctorPlayPosition(self->m_position);
    new (&self->m_ready) SDVDReadyState;
    ctorTrackInfo(&self->m_trackInfo);
    ctorLanguage(self->m_language, 85, 83);
    self->m_ready.m_stamp = 0;
    self->m_ready.m_entryID = 0;
    self->m_ready.m_startPosition = 0;
    self->m_ready.m_state = 0;
    self->m_ready.m_timePos = 0;
    self->m_ready.m_playmode = 0;
    self->m_trackInfo.m_id = 0;
    self->m_trackInfo.m_title = emptyText;
    self->m_trackInfo.m_12 = 0;
    self->m_trackInfo.m_artist = emptyText;
    self->m_trackInfo.m_20 = 0;
    self->m_trackInfo.m_28 = 0;
    self->m_trackInfo.m_36 = emptyText;
    self->m_trackInfo.m_40 = emptyText;
    self->m_trackInfo.m_44 = emptyText;
    self->m_trackInfo.m_48 = emptyText;
    self->m_trackInfo.m_52 = emptyText;
    self->m_trackInfo.m_56 = emptyText;
    self->m_trackInfo.m_60 = emptyText;
    self->m_trackInfo.m_64 = 0;
    self->m_trackInfo.m_72 = 0;
    self->m_trackInfo.m_88 = 0;
    self->m_trackInfo.m_80 = 0;
    persistenceRequest(&self->m_vptr32, 0x80000003, 1);
    persistenceRead(&self->m_vptr32, 3, 0x140031, 0);
}
