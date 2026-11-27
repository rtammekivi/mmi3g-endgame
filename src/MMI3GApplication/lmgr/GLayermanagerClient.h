#ifndef GLAYERMANAGERCLIENT_H
#define GLAYERMANAGERCLIENT_H

#ifndef NULL
#define NULL 0
#endif
#define FALSE 0
#define TRUE 1

#define LMGR_OK 0
#define LMGR_ERR_OPEN 1
#define LMGR_ERR_CLOSE 2
#define LMGR_ERR_COMMUNICATION 3
#define LMGR_ERR_NOT_CONNECTED 4
#define LMGR_ERR_VERSION 5
#define LMGR_ERR_NO_MEMORY 6
#define LMGR_ERR_FAILED 7

#define LMGR_FLAG_VIDEO 1

#define LMGR_MAJOR_VERSION 1
#define LMGR_MINOR_VERSION 1

#define DCMD_LMGR_REGISTER_DISPLAYABLE 0xc0140500
#define DCMD_LMGR_UNREGISTER_DISPLAYABLE 0x80040501
#define DCMD_LMGR_RESIZE_DISPLAYABLE 0x800c0502
#define DCMD_LMGR_GET_VFB 0xc0100503
#define DCMD_LMGR_UPDATE_VFB 0x80040504
#define DCMD_LMGR_SHOW_DISPLAYABLES 0x800c0505
#define DCMD_LMGR_GET_VERSION 0xc00c0506
#define DCMD_LMGR_LOCK_DISPLAY 0x80040507
#define DCMD_LMGR_UNLOCK_DISPLAY 0x80040508
#define DCMD_LMGR_SET_OPACITY 0x800c0509
#define DCMD_LMGR_SET_DESTINATION_VIEWPORT 0x8018050a
#define DCMD_LMGR_SET_SOURCE_VIEWPORT 0x8014050b
#define DCMD_LMGR_GET_DIMENSION 0xc00c050c
#define DCMD_LMGR_SCREENSHOT 0x8008050d
#define DCMD_LMGR_UPDATE_VFB_RECT 0x8014050e

typedef struct {
    int sid;
    int alpha_sid;
    int uniqueId;
} tLmgrSurfaceData;

typedef struct {
    int w;
    int h;
} tLmgrDisplayableData;

#ifdef __cplusplus
extern "C" {
#endif

int lmgrComponentConnect(void) __asm__("FUN_08513330");
int lmgrComponentDisconnect(void) __asm__("FUN_08513344");
int lmgrHMIConnect(void) __asm__("FUN_08513358");
int lmgrHMIDisconnect(void) __asm__("FUN_0851336c");
int lmgrRegisterDisplayable(int cid, int w, int h, unsigned int flags) __asm__("FUN_08513380");
int lmgrShowDisplayables(const int *cids, unsigned int size, unsigned int displayNumber) __asm__("FUN_085133f8");
int lmgrUnregisterDisplayable(int cid) __asm__("FUN_085134c4");
int lmgrResizeDisplayable(int cid, int w, int h) __asm__("FUN_08513514");
int lmgrGetVfb(int cid, tLmgrSurfaceData *pSurfaceData) __asm__("FUN_08513578");
int lmgrUpdateVfb(int cid) __asm__("FUN_085135f0");
int lmgrLockDisplay(unsigned int displayNumber) __asm__("FUN_08513640");
int lmgrUnlockDisplay(unsigned int displayNumber) __asm__("FUN_08513690");
int lmgrSetOpacity(int cid, unsigned int opacity, unsigned int displayNumber) __asm__("FUN_085136e0");
int lmgrSetDestinationViewport(int cid, int dvx, int dvy, int dvw, int dvh, unsigned int displayNumber)
    __asm__("FUN_08513750");
int lmgrSetSourceViewport(int cid, int svx, int svy, int svw, int svh) __asm__("FUN_085137c4");
int lmgrGetDimension(int cid, tLmgrDisplayableData *pDisplayableData) __asm__("FUN_08513834");
int lmgrScreenshot(unsigned int displayNumber, const char *const filename) __asm__("FUN_085138a4");
int lmgrUpdateVfbRect(int cid, int x, int y, int w, int h);

int openCtrl(const char *deviceName) __asm__("FUN_0851394c");
int closeCtrl(int fileDescriptor) __asm__("FUN_08513990");
int sendReceiveCtrl(int fileDescriptor, int dcmd, void *devData, unsigned int nBytes) __asm__("FUN_085139d0");

#ifdef __cplusplus
}
#endif

#endif
