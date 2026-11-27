typedef unsigned long long u64;

#define CC_FIELD(c, t, off) (*(t *)((char *)(c) + (off)))
#define CC_GRAPH(c) CC_FIELD(c, int, 0x10)
#define CC_INPUT_ATTACHED(c) CC_FIELD(c, char, 0x18)
#define CC_NTFY(c) CC_FIELD(c, u64, 0x20)
#define CC_TRKSESSION(c) CC_FIELD(c, u64, 0x30)
#define CC_POSITION(c) CC_FIELD(c, u64, 0x38)
#define CC_COUNT(c) CC_FIELD(c, u64, 0x40)
#define CC_CHAPTER(c) CC_FIELD(c, u64, 0x48)
#define CC_DEVINFO(c) CC_FIELD(c, u64, 0x50)
#define CC_RELOAD(c) CC_FIELD(c, u64, 0x60)
#define CC_PLAYFLAGS(c) CC_FIELD(c, unsigned, 0x98)
#define CC_TRK(c) ((void *)((char *)(c) + 0x2028))
#define CC_DEVICE_MSID(c) CC_FIELD(c, u64, 0x25bc + 0x1c)

#define VERBOSE (*(volatile short *)0x0823c78e)
#define LOG(args...) do { mme_log(args); } while (0)

#define EINVAL 22
#define ENODATA 61

void mme_log(int level, const char *fn, int line, int x, const char *fmt, ...);
int MsgReply(int rcvid, int status, const void *msg, int size);
int MsgError(int rcvid, int err);
int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())
int ntfy_add_event(u64 ntfy, int c, int type, void *data, int size);
int iom_send_command(int graph, int cmd);
int mmpl_ms_getstoragetype(void *db, u64 msid);
int trk_fid_next(void *cc, u64 *fid) __asm__("FUN_081ba600");
int trk_fid_prev(void *cc, u64 *fid) __asm__("FUN_081ba620");
int _playuntilok(void *cc, u64 fid, int a, char next) __asm__("FUN_081b9360");
int play_stop(void *cc, char done) __asm__("FUN_081b5560");

int trk_getinfo(void *trk, u64 sid, u64 *offset, u64 *count, void *a, void *b, void *c);
int trk_reload(void *trk, u64 sid);
int iom_get_device_info(int graph, unsigned *info);
int iom_get_chapter_time(int graph, unsigned *chapter, unsigned *time);
struct trk;
int trk_cache_clear(struct trk *trk, u64 sid) __asm__("FUN_081ba880");
void save_track_offset(void *cc) __asm__("FUN_081b69e0");
void _validatenexttrack(void *cc) __asm__("FUN_081ba3e0");
void _updatereadgeneric(void *cc) __asm__("FUN_081b7fe0");
