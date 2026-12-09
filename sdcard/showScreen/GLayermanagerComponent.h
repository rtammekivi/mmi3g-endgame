#ifndef GLAYERMANAGERCOMPONENT_H
#define GLAYERMANAGERCOMPONENT_H

#define LMGR_OK 0
#define LMGR_ERR_OPEN 1
#define LMGR_ERR_CLOSE 2
#define LMGR_ERR_COMMUNICATION 3
#define LMGR_ERR_NOT_CONNECTED 4
#define LMGR_ERR_VERSION 5
#define LMGR_ERR_NO_MEMORY 6
#define LMGR_ERR_FAILED 7
#define LMGR_ERR_REFRESH_RATE 9

typedef struct {
    int sid;

    int alpha_sid;

    int uniqueId;
} tLmgrSurfaceData;

int lmgrComponentConnect(void);
int lmgrComponentDisconnect(void);
int lmgrRegisterDisplayable(int cid, int w, int h, unsigned int flags);
int lmgrUnregisterDisplayable(int cid);
int lmgrResizeDisplayable(int cid, int w, int h);
int lmgrGetVfb(int cid, tLmgrSurfaceData *pSurfaceData);
int lmgrUpdateVfb(int cid);
int lmgrUpdateVfbRect(int cid, int x, int y, int w, int h);
int lmgrDebugUpdateVFB(int cid);
int lmgrSetChroma(int cid, unsigned int mode, unsigned int color0, unsigned int color1);
int lmgrSetRefreshRate(unsigned int refresh, unsigned int displayNumber);

#endif
