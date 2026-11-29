#ifndef MEDIABT_H
#define MEDIABT_H

#include <pthread.h>
#include <semaphore.h>
#include <time.h>

struct mediabt {
	char					_pad0[0x870];
	pthread_mutex_t			mutex;
};

struct mediabt_dev {
	char					_pad0[0x80];
	struct mediabt			*bt;
};

extern int fildes;
extern int startActivated;
extern void *devctlData;
extern int devctlNBytes;
extern int currentCallId;
extern struct timespec tm;
extern sem_t gSemaResponse;

int sss_write(int fd, const char *buf, int len);
int StarRec_PAL_strlen(const char *s);

int send_Msg(char *msg);
int create_GCFCommand_CALL(struct mediabt_dev *dev, int cmd);
int waitResponse(int sec);
int send_CMD(struct mediabt_dev *dev, int cmd, void *data, int nbytes, int wait);

#endif
