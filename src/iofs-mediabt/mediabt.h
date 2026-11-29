#ifndef MEDIABT_H
#define MEDIABT_H

#include <pthread.h>
#include <semaphore.h>
#include <stddef.h>
#include <time.h>

#define PAL_ASSERT(x) ((x) ? (void)0 : internStarRec_PAL_assert(0, __FILE__, __LINE__, #x))

typedef enum {
	PAL_OK
} pal_result;

struct mediabt {
	char					_pad0[0x54];
	int						browsed;
	char					_pad2[0x60 - 0x58];
	int						connected;
	char					_pad3[0x868 - 0x64];
	pthread_mutex_t			reader;
	pthread_mutex_t			mutex;
	sem_t					ready;
	char					_pad1[0x8a4 - 0x880];
	char					instance[1];
};

struct gcf_fv;

struct gcf_msg {
	int						type;
	int						_unk4;
	int						callId;
	char					**src;
	char					**dest;
	int						_unk14;
	struct gcf_fv			*params;
};

struct gcf_fv {
	struct gcf_fv			*next;
	char					_pad0[0x10 - 4];
	int						type;
	void					*value;
};

struct mediabt_dev {
	char					_pad0[0x80];
	struct mediabt			*bt;
	char					_pad1[0x218 - 0x84];
	int						uid_counter;
};

struct device_info {
	char					name[0x400];
	int						result;
	char					address[0x400];
	int						version;
};

struct player_setting {
	int						attrib;
	int						value;
	int						result;
};

struct setting_list {
	int						attrib;
	int						handle;
};

struct item_ref {
	int						scope;
	char					*uid;
};

struct media_role {
	int						role;
	int						result;
};

struct media_device {
	const char				*name;
	int						type;
	int						_unk8;
	struct media_device		*next;
};

extern int fildes;
extern int startActivated;
extern void *devctlData;
extern int devctlNBytes;
extern int currentCallId;
extern int callIDs;
extern struct timespec tm;
extern sem_t gSemaResponse;
extern sem_t gSemaParseRespReady;
extern char *pRespGcfString;
extern struct gcf_msg *pRespGcfStruct;
extern int MsgLength;
extern struct gcf_fv *devNameList;
extern struct gcf_fv *devTypeList;
extern struct gcf_fv *currNameItem;
extern struct gcf_fv *currTypeItem;
extern char *currNameValue;
extern char *currTypeValue;
extern char *pTempFileNameBuffer;
extern char *resp;
extern struct media_device *lastDevice;
extern struct media_device medialist;
extern int timID;
extern int *timerID;
extern void *timer;
extern pal_result timErr;
extern int tserr;
extern int err_result;
extern pal_result tError;
extern int thread_shutdown;
extern int timeOutFlalg;
extern void *thrd;
extern int ThreadExitCode;
extern char *infoCALLMsg;
extern char *regSMsg;
extern char *regAMsg;
extern char *regFMsg;

int sss_open(const char *path, int flags);
size_t sss_write(int fd, const char *buf, int len);
int sss_close(int fd);
int sss_errorno(int fd, int *err);
int sss_read(int fd, char *buf, int size, int *len);
int GCFParse_Init(void **parser);
int GCFParse_Parse(void *parser, const char *text, struct gcf_msg **msg);
int GCFParse_FreeGCFStruct(void *parser, struct gcf_msg *msg);
int GCFStruct_Init(struct gcf_msg **msg);
int GCFStruct_AddGCFAddr(char ***addr, const char *name);
int GCFStruct_AppendIdentFV(struct gcf_msg *msg, const char *name, const char *value);
int GCFStruct_AppendIntFV(struct gcf_msg *msg, const char *name, int value);
int GCFStruct_AppendStringFV(struct gcf_msg *msg, const char *name, const char *value);
int GCFStruct_FreeGCFStruct(struct gcf_msg *msg);
int GCFCreator_Create(struct gcf_msg *msg, char **text);
int GCFStruct_GetNextFV4Name(struct gcf_fv *fv, const char *name, struct gcf_fv **found);
int GCFStruct_GetIdentifier(struct gcf_msg *msg, const char *name, char **value);
int GCFStruct_GetString(struct gcf_msg *msg, const char *name, char **value);
int GCFStruct_GetInteger(struct gcf_msg *msg, const char *name, int **value);
int str2mediaResult(const char *s);
int str2MediaRole(const char *s);
int addDevice(char *name, int type);
int str2MediaType(const char *s);
int str2ConnState(const char *s);
int str2MediaState(const char *s);
const char *scope2GCF(int scope);
const char *getMEDIACOMMAND_GCFSTR(unsigned command);
char *StarRec_PAL_strcpy(char *dst, const char *src);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcat(char *dst, const char *src);
void *internStarRec_PAL_malloc(int size);
void *internStarRec_PAL_calloc(int n, int size);
void internStarRec_PAL_free(void *p);
void internStarRec_PAL_assert(int cond, const char *file, int line, const char *expr);
pal_result StarRec_PAL_TimerInitializeTiming(void);
pal_result StarRec_PAL_TimerUninitializeTiming(void);
pal_result StarRec_PAL_TimerInit(void **timer, int ms);
pal_result StarRec_PAL_TimerStart(void *timer, int ms, int (*callback)(void), int arg, int *id);
pal_result StarRec_PAL_TimerStop(void *timer, int id);
pal_result StarRec_PAL_ThreadWait(void *thread, int *exitcode);
pal_result StarRec_PAL_ThreadDeInit(void **thread);

void wms_log(void *dev, int level, const char *func, int line, const char *fmt, ...);
int send_Msg(char *msg);
void sendInfoGCF(char *msg);
int IOFSMedia_BT_regS(void);
void startTimer(void);
void stopTimer(void);
int IOFSMedia_BT_init(void);
void IOFSMedia_BT_shutdown(void);
int processMediaCtrl_GetMediaInstances(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetStreamInfo(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetConnectionState(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetMediaState(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetStreamChannelInfo(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_ListPlayerSettingAttributes(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_ListPlayerSettingValues(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_SendCommand(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetMediaPlayers(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetDeviceInfo(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetItemAttributesInfo(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_SetMediaPlayerSettings(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetMediaPlayerSettings(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMediaCtrl_GetRole(struct gcf_msg *msg, struct mediabt_dev *dev);
int handle_SendCmd_RESP(int result);
int processMsgRESP(struct gcf_msg *msg, struct mediabt_dev *dev);
int processMsgEVNT(struct gcf_msg *msg, struct mediabt_dev *dev);
int create_GCFCommand_CALL(struct mediabt_dev *dev, int cmd);
int waitResponse(int sec);
int send_CMD(struct mediabt_dev *dev, int cmd, void *data, int nbytes, int wait);

#endif
