#ifndef GLAYERMANAGERHMI_H
#define GLAYERMANAGERHMI_H
































typedef struct {
    int w;



    int h;
} tLmgrDisplayableData;

int lmgrHMIConnect(void);
int lmgrHMIDisconnect(void);
int lmgrShowDisplayables(const int *cids, unsigned int size, unsigned int displayNumber);
int lmgrLockDisplay(unsigned int displayNumber);
int lmgrUnlockDisplay(unsigned int displayNumber);
int lmgrSetOpacity(int cid, unsigned int opacity, unsigned int displayNumber);
int lmgrSetDestinationViewport(int cid, int dvx, int dvy, int dvw, int dvh, unsigned int displayNumber);
int lmgrSetSourceViewport(int cid, int svx, int svy, int svw, int svh);
int lmgrGetDimension(int cid, tLmgrDisplayableData *pDisplayableData);
int lmgrScreenshot(unsigned int displayNumber, const char *const filename);

#endif
