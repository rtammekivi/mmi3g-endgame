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

struct mediabt_dev;

struct mediabt {
	char					_pad0[4];
	struct mediabt_dev		*devs[4];
	char					addressed[0x40];
	int						browsed;
	char					*device;
	int						x5c;
	int						connected;
	char					device_name[0x400];
	char					address[0x400];
	int						version;
	pthread_mutex_t			reader;
	pthread_mutex_t			mutex;
	sem_t					ready;
	int						poll;
	int						rcount;
	int						track_count;
	int						track_number;
	int						total_number;
	char					_pad5[0x89c - 0x894];
	int						codec_type;
	int						events;
	char					instance[0x8d8 - 0x8a4];
	int						media_state;
	int						batt_state;
	int						conn_state;
	int						track_position;
	int						track_length;
	pthread_t				thread;
	short					verbose;
	char					*mount;
	int						conn_changed;
	int						logged_state;
	int						logged_time;
	int						skipped;
};

struct gcf_fv;

struct gcf_msg {
	int						type;
	int						_unk4;
	int						callId;
	char					**src;
	char					**dest;
	char					*name;
	struct gcf_fv			*params;
};

struct gcf_fv {
	struct gcf_fv			*next;
	char					_pad0[0x10 - 4];
	int						type;
	void					*value;
};

struct _dispatch;

struct mediabt_module {
	char					_pad0[0x18];
	struct _dispatch		*dpp;
	struct mediabt_cfg {
		char				_pad0[8];
		unsigned			flags;
	}						*cfg;
	char					_pad1[0x3bc - 0x20];
	int						coid;
};

struct mediabt_driver {
	char					_pad0[8];
	struct mediabt_module	*module;
	struct {
		const char			*name;
	}						*iofs;
};

struct mediabt_playback {
	char					_pad0[0x7fc];
	void					*events;
};

struct mediabt_dirpos {
	int						_unk0;
	int						offset;
};

struct mediabt_dirent {
	char					*uid;
	int						mode;
	char					*name;
};

struct enum_name {
	int						value;
	const char				*name;
};

struct mediabt_stat {
	char					_pad0[0x14];
	int						mode;
};

struct uid_string {
	struct uid_string		*next;
	int						size;
};

struct item_attributes {
	int						scope;
	const char				*uid;
	char					_pad0[0x105 - 8];
	char					title[0xf9];
	char					artist[0xf9];
	char					album[0xf9];
	char					track_number[0xf9];
	char					total_number[0xf9];
	char					genre[0xf9];
	char					duration[0xf9];
	int						result;
};

struct mediabt_dev {
	char					_pad0[4];
	struct mediabt_driver	*driver;
	const char				*proto;
	unsigned				unit;
	char					_pad1[0x18 - 0x10];
	const char				*mount;
	char					_pad10[0x20 - 0x1c];
	int						x20;
	char					_pad9[0x38 - 0x24];
	unsigned				flags;
	char					_pad2[0x40 - 0x3c];
	struct mediabt_playback	*playback;
	char					_pad3[0x48 - 0x44];
	int						(*stat)();
	char					_pad11[0x58 - 0x4c];
	int						(*readdir)();
	int						(*devctl)();
	int						(*info)();
	char					_pad12[0x68 - 0x64];
	int						(*timer)();
	char					_pad13[0x78 - 0x6c];
	int						(*test)();
	int						(*readnowplaying)();
	struct mediabt			*bt;
	char					mountname[0xc4 - 0x84];
	int						player_num;
	char					player_id[0x40];
	char					player_name[0x40];
	char					_pad8[0x188 - 0x148];
	int						present;
	int						depth;
	unsigned				path[32];
	int						nitems;
	struct uid_string		*uid_strings;
	int						uid_counter;
	struct item_attributes	current;
	int						track_changed;
	int						shuffle_changed;
	char					uid[0x20];
	struct item_attributes	item;
	int						initialized;
	int						pulse_code;
	int						change_count;
	int						position_changed;
	int						nowplaying_changed;
	int						repeat;
	int						shuffle;
	int						settings_changed;
};

struct device_info {
	char					name[0x400];
	int						result;
	char					address[0x400];
	int						version;
};


struct stream_info {
	int						codec;
	int						sample_rate;
	int						num_channels;
	int						result;
	int						interface;
};

struct channel_info {
	char					uri[0x400];
	int						oflag;
	int						result;
};

struct playback_status {
	unsigned				flags;
	int						state;
	int						speed;
	int						total;
	int						track;
	int						length;
	int						position;
	int						_unk1c;
	int						_unk20;
	char					_pad0[0x2c - 0x24];
	int						change_count;
	unsigned char			repeat;
	unsigned char			shuffle;
	char					_pad1[0x40 - 0x32];
};

struct media_event {
	int						type;
	int						size;
	union {
		struct {
			int				index;
			int				duration;
			char			flag;
		}					track;
		struct {
			int				index;
			int				position;
			int				length;
		}					time;
		struct {
			int				attr;
			int				index;
			int				duration;
			char			_pad0[0x44 - 0x14];
			char			text[0x80];
		}					meta;
		char				name[0xc0];
	}						u;
};

struct xml_buffer {
	char					*content;
	unsigned				use;
};

#define DCMD_MEDIA_PLAY				0x00000e0a
#define DCMD_MEDIA_PAUSE			0x00000e0c
#define DCMD_MEDIA_RESUME			0x00000e0d
#define DCMD_MEDIA_NEXT_TRACK		0x00000e0e
#define DCMD_MEDIA_PREV_TRACK		0x00000e0f
#define DCMD_MEDIA_DURATION			0x00000e6b
#define DCMD_MEDIA_FASTFWD			0x80040e10
#define DCMD_MEDIA_FASTRWD			0x80040e11
#define DCMD_MEDIA_SET_SHUFFLE		0x80010e14
#define DCMD_MEDIA_SET_REPEAT		0x80010e16
#define DCMD_MEDIA_SET_XML			0x80010e8a
#define DCMD_MEDIA_GET_SHUFFLE		0x40010e13
#define DCMD_MEDIA_GET_REPEAT		0x40010e15
#define DCMD_MEDIA_READ_EVENTS		0x40010e37
#define DCMD_MEDIA_SONG				0x40010e64
#define DCMD_MEDIA_ALBUM			0x40010e65
#define DCMD_MEDIA_ARTIST			0x40010e66
#define DCMD_MEDIA_GENRE			0x40010e67
#define DCMD_MEDIA_TRACK_NUM		0x40010e6a
#define DCMD_MEDIA_URL				0x40010e6e
#define DCMD_MEDIA_GET_XML			0x40010e8b
#define DCMD_MEDIA_INFO_STREAM		0x40100e72
#define DCMD_MEDIA_PLAYBACK_STATUS	0x40400e19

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
	struct media_device		*next;
	struct media_device		*prev;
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
extern struct media_device *typeRes;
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
int GCFParse_DeInit(void **parser);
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
int str2AInterface(const char *s);
int str2AudioCodec(const char *s);
int str2Oflag(const char *s);
int GCFStruct_CountListElements(struct gcf_fv *list, int *count);
int str2MediaRole(const char *s);
void addDevice(char *name, int type);
int str2MediaType(const char *s);
int str2ConnState(const char *s);
int str2MediaState(const char *s);
int str2battState(const char *s);
int GCFStruct_GetIntList(struct gcf_msg *msg, const char *name, unsigned *count, int **list);
int xmlbuf_del(void *xml, const char *name);
int xmlbuf_add(void *xml, const char *name, const char *value);
int xmlbuf_addf(void *xml, const char *name, const char *fmt, ...);
int device_refresh(struct mediabt_dev *dev, int a, int b, void (*done)(void));
void iofsmediabt_playback_clean(struct mediabt_playback *playback);
void iofsmediabt_completion_callback(void);
void free_uid_strings(struct mediabt_dev *dev);
int mediaBt_GetPlayerList(struct mediabt_dev *dev);
int mediaBt_GetAddressedPlayer(struct mediabt_dev *dev, char *id, int size);
int mediaBt_SetBrowsedPlayer(struct mediabt_dev *dev);
int mediaBt_ChangePath(struct mediabt_dev *dev, int up, const char *uid);
int mediaBt_BrowseFolder(struct mediabt_dev *dev, struct mediabt_dirpos *pos, int scope, int offset, unsigned count,
	int *n, int *more);
int mediaBt_SetAddressedPlayer(struct mediabt_dev *dev, const char *id);
int mediaBt_PlayItem(struct mediabt_dev *dev, int scope, const char *uid);
int mediaBt_GetCapabilities(struct mediabt_dev *dev, void *writer);
int media_event_add(void *events, void *ev, unsigned short size);
int media_event_getnextlen(void *events);
int media_event_readbuf(void *events, void *buf, int size);
void iofsmediabt_control_notify(struct mediabt_playback *playback);
int StarRec_PAL_getCurrentTime(void);
struct xml_buffer *xmlBufferCreate(void);
void xmlBufferFree(struct xml_buffer *buf);
void *xmlNewTextWriterMemory(struct xml_buffer *buf, int compression);
void xmlFreeTextWriter(void *writer);
int xmlTextWriterStartDocument(void *writer, const char *version, const char *encoding, const char *standalone);
int xmlTextWriterEndDocument(void *writer);
int xmlTextWriterSetIndent(void *writer, int indent);
int xmlTextWriterStartElement(void *writer, const char *name);
int xmlTextWriterEndElement(void *writer);
int xmlTextWriterWriteFormatAttribute(void *writer, const char *name, const char *format, ...);
int iofsmediabt_devio_mount(struct mediabt_dev *dev);
int iofsmediabt_devio_umount(struct mediabt_dev *dev);
int mediaBt_GetPlayerListCreateMsg(struct mediabt_dev *dev, int start, int num, char **text);
int string2Enum(const char *name, int *value, const struct enum_name *table);
const char *scope2GCF(int scope);
const char *getStrDirection(int up);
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
int IOFSMedia_BT_init();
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
