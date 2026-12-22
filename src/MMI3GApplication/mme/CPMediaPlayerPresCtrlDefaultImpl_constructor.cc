/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct SPlayerTimes {
    long long m_position;
    long long m_duration;
    long long m_stamp;
};

struct CPMediaPlayerPresCtrlDefaultImplRaw {
    char *m_vptr0;
    char m_4[28];
    char *m_vptr32;
    char m_36[12];
    char m_folderCtrl[0x6d0 - 48];
    char m_persistency[0x948 - 0x6d0];
    char m_defaultCtrl[12];
    char m_dblCtrl[0x1044 - 0x954];
    void *m_activeCtrl;
    char m_model[0x1080 - 0x1048];
    int m_videoStandard;
    char m_videoInfo[20];
    char m_position[12];
    SPlayerTimes m_times;
    int m_10bc;
    int m_10c0;
    int m_10c4;
    CHBString m_query;
    int m_10cc;
    int m_10d0;
    int m_10d4;
    int m_10d8;
    int m_10dc;
    int m_10e0;
};

extern char vtblPlayer[] __asm__("d_095fb50c");
extern char vtblPlayer32[] __asm__("d_095fb5c4");
extern const char folderCtrlName[] __asm__("d_096138a4");
extern const char emptyText[] __asm__("s_095fb5d0");

void ctorPlayerBase(CPMediaPlayerPresCtrlDefaultImplRaw *self, const int *config) __asm__("FUN_087ad560");
void ctorDriveListener(void *p) __asm__("FUN_08463170");
void ctorFolderCtrl(void *p, int hub, const int &mode, int a, int b, const char *name) __asm__("FUN_087c1210");
void ctorPersistency(void *p, int hub, int a) __asm__("FUN_087aa3d0");
void ctorDefaultCtrl(void *p, int hub) __asm__("FUN_0879cb68");
void ctorDblCtrl(void *p, int hub, const int &mode) __asm__("FUN_0879a53c");
void ctorModel(void *p) __asm__("FUN_0918c44c");
void ctorVideoInfo(void *p) __asm__("FUN_083f6544");
void ctorPlayPosition(void *p) __asm__("FUN_09182524");
void ctorTimes(SPlayerTimes *p) __asm__("FUN_087974a8");

void ctorPlayer(CPMediaPlayerPresCtrlDefaultImplRaw *self, const int *config, int hub) __asm__("FUN_087974c0");

void ctorPlayer(CPMediaPlayerPresCtrlDefaultImplRaw *self, const int *config, int hub)
{
    ctorPlayerBase(self, config);
    ctorDriveListener(&self->m_vptr32);
    void *folderCtrl = self->m_folderCtrl;
    self->m_vptr0 = vtblPlayer;
    self->m_vptr32 = vtblPlayer32;
    ctorFolderCtrl(folderCtrl, hub, 0, 1, 8, folderCtrlName);
    ctorPersistency(self->m_persistency, hub, 0);
    ctorDefaultCtrl(self->m_defaultCtrl, hub);
    ctorDblCtrl(self->m_dblCtrl, hub, 0);
    self->m_activeCtrl = folderCtrl;
    ctorModel(self->m_model);
    self->m_videoStandard = 0;
    ctorVideoInfo(self->m_videoInfo);
    ctorPlayPosition(self->m_position);
    ctorTimes(&self->m_times);
    self->m_10dc = 0;
    self->m_10e0 = 0;
    self->m_times.m_position = 0;
    self->m_times.m_duration = 0;
    self->m_times.m_stamp = 0;
    self->m_10bc = 0;
    self->m_10c0 = 0;
    self->m_10c4 = 0;
    self->m_query = emptyText;
    self->m_10cc = 0;
    self->m_10d0 = 0;
    self->m_10d8 = 0;
}
