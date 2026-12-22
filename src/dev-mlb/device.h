#ifndef MLB_DEVICE_H
#define MLB_DEVICE_H

#include <sys/iofunc.h>
#include "hal.h"
#include "list.h"
#include "queue.h"

#define DEVICE_MODULE_COMMON	0xffff
#define DEVICE_MODULE_DEBUG		0xfffe

struct DEVICE {
	iofunc_attr_t			attr;
	char					path[100];
	unsigned				mod;
	unsigned				channel;
	unsigned char			type;
	unsigned				buffer_count;
	unsigned				buffer_size;
	unsigned				version;
	int						pulse;
	LIST					*ocbs;
	QUEUE					*queue;
	int						id;
	unsigned				time;
	unsigned				max_size;
	unsigned				max_len;
	unsigned				msg_count;
	unsigned				error_count;
	unsigned				trigger_count;
	unsigned				int_count;
	unsigned char			trace;
	char					trace_buf[100];
};

typedef struct {
	unsigned				len;
	int						wait;
	int						rcvid;
	unsigned				delay;
	unsigned char			data[4];
} MESSAGE;

int deviceInit(void);
void deviceDestroy(void);
void deviceNotify(DEVICE *dev);
int deviceReply(int wait, int rcvid, unsigned len);
int deviceRun(void);

#endif
