#define _FILE_OFFSET_BITS 64
#include "mmeint.h"
#include <unistd.h>
#include <pthread.h>
#include <atomic.h>
#include <sys/neutrino.h>
#include <fcntl.h>
#include <alloca.h>
#include <stddef.h>
#include <sys/procmgr.h>
#include <time.h>

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
uint64_t qdb_rowchanges(void *hdl, void *res);
int mme_ms_mountpath_get(uint64_t msid, char *buf, int size);
int metadata_parse(void *p, int *fd, int arg);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
int iom_get_resource(int graph, const char *name, char *buf, int size);
int outputdevices_init(void *outputs);
void outputdevices_free(void *outputs);
void *cc_main(void *arg);
void *iom_get_track_info(int graph, int a, int b);
void iom_free_track_info(void *ti);
int addMMtoMMEMetadata(int a, int b, void *md);
int updatenowplaying_metadata(void *np, uint64_t id, void *md);
int bt_player_time(const char *device, int resumed, uint64_t *time, uint64_t *duration);
int bt_metadata_update(void *db, uint64_t ccid, const char *device, int force);
int sync_update_file_metadata(void *np, uint64_t fid, const char *path, uint64_t msid, void *md);
int ntfy_add_event(uint64_t ntfy, int c, int type, void *data, int size);
extern char option_update_library_from_nowplaying;

struct cc;
struct cc_track;

struct cc_error {
    union {
        uint64_t head;
        int code;
    } u;
    union {
        uint64_t fid;
        struct {
            int type;
            int value;
        } cmd;
    } d;
    uint64_t fid2;
};

void _getstatus(struct cc *cc) __asm__("FUN_081b7a80");
unsigned _mapiomerror(struct cc *cc, uint64_t *fid, int *err, struct cc_error *e) __asm__("FUN_081b9c80");
int play_error(struct cc *cc, uint64_t *fid, struct cc_error *e) __asm__("FUN_081b9f80");
int play_stop(struct cc *cc, char done) __asm__("FUN_081b5560");
int iom_get_status(int graph, void *status);
int trk_set_current(struct cc *cc, uint64_t fid) __asm__("FUN_081ba740");
uint64_t trk_copied_fid(void *db, uint64_t fid) __asm__("FUN_081b9280");
int _getsingleparams(struct cc *cc, struct cc_track *trk, uint64_t fid) __asm__("FUN_081bb260");
int _getfileparams(struct cc *cc, uint64_t fid, struct cc_track *trk) __asm__("FUN_081ba4e0");
int _trkchange(struct cc *cc, char find) __asm__("FUN_081b7ea0");
int _updatereadparams(struct cc *cc) __asm__("FUN_081b80e0");
int _updatereadgeneric(struct cc *cc) __asm__("FUN_081b7fe0");
int _next(struct cc *cc) __asm__("FUN_081b4920");
int _prev(struct cc *cc) __asm__("FUN_081b4bc0");
int _setspeed(struct cc *cc, int speed) __asm__("FUN_081b9060");
int _destroygraph(struct cc *cc) __asm__("FUN_081b5600");
int play_done(struct cc *cc) __asm__("FUN_081b95e0");
void _setupnext(struct cc *cc) __asm__("FUN_081ba100");
int iom_play(int graph);
extern int play_at_end_of_seek;
int _updatebufferstate(struct cc *cc) __asm__("FUN_081b7d60");
int _updatereadstatus(struct cc *cc) __asm__("FUN_081b8160");
void _resume_sync(struct cc *cc) __asm__("FUN_081b1160");
int sql_exec_uint64(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);
int mediacopier_get_status(void *st);
int iom_read_events(int graph, void *buf, unsigned size, void *state);
int sync_suspend_on_ms(uint64_t msid, int x);
int sync_resume_on_ms(uint64_t msid);
int outputdevices_getattr(void *db, void *outputs, uint64_t outputid, void *attr);

#define VERBOSE (*(volatile short *)0x0823c78e)

struct cc_status {
    uint64_t fid;
    uint64_t time;
    int state;
    int speed;
    uint64_t duration;
};

struct cc_playinginfo {
    uint64_t fid;
    uint64_t msid;
    unsigned mediatype;
    unsigned state;
    int mode;
    int x1c;
    uint64_t x20;
    uint64_t x28;
    uint64_t flags;
    uint64_t x38;
};

struct cc_trkview_info {
    uint64_t trksession;
    uint64_t pad08;
    unsigned count;
    unsigned index;
    unsigned count2;
    unsigned index2;
    char pad20[24];
};

struct cc_db;

struct iom_status {
    uint64_t fid;
    int state;
    int speed;
    uint64_t b;
};

struct cc {
    int chid;
    int coid;
    char *name;
    char *rendererpath;
    int graph;
    unsigned x14;
    char inputattached;
    char pad19[7];
    uint64_t id;
    uint64_t zone;
    uint64_t trksid;
    uint64_t position;
    uint64_t count;
    uint64_t x48;
    uint64_t x50;
    int x58;
    char autopaused;
    char pad5d[3];
    struct cc_track {
        uint64_t fid;
        uint64_t msid;
        unsigned mediatype;
        unsigned state;
        int pad18;
        unsigned slottype;
        unsigned track;
        unsigned audio1;
        unsigned audio2;
        int pad2c;
        uint64_t flags;
        unsigned playflags;
        int pad3c;
        uint64_t x40;
        uint64_t copyfid;
        uint64_t dts;
        char playable;
        char md_synced;
        char path[0xffa - 0x5a];
        char mountpath[0x1f9c - 0xffa];
        char *mstype;
        struct mss_driver {
            char pad[0x20];
            int (*getinfo)(struct cc_db *db, uint64_t msid, uint64_t *info);
            char pad24[0x2c - 0x24];
            const char *(*getgraphtype)(struct cc_db *db);
        } *driver;
        int pad1fa4;
    } trk;
    struct cc_time {
        uint64_t time;
        uint64_t duration;
    } time;
    int state;
    int x201c;
    int x2020;
    int x2024;
    struct cc_db {
        void *hdl;
        char pad[0x25b0 - 0x202c];
    } db;
    int randommode;
    int repeatmode;
    uint64_t transition;
    int defspeed;
    int seekpos;
    uint64_t notifyinterval;
    uint64_t x25d0;
    uint64_t x25d8;
    uint64_t sync_msid;
    uint64_t curfid;
    pthread_mutex_t mutex;
    struct cc_output *outputlist;
    char outputs[0x2608 - 0x25fc];
    char pad2608[0x2618 - 0x2608];
    struct iom_status iomstatus;
    struct iom_time {
        uint64_t fid;
        uint64_t time;
        uint64_t duration;
        int x18;
        int x1c;
    } iomtime;
    struct sigevent event;
    unsigned evbufsize;
    unsigned *evbuf;
    uint64_t current_fid;
    int trkcache_index;
    void *trkcache;
    volatile unsigned stop_pending;
    struct cc_playstate {
        int state;
        int speed;
    } playstate;
    int pad2684;
    pthread_mutex_t cache_mutex;
    int random;
    int repeat;
    char autopause;
    char pad2699[7];
    uint64_t trksession;
    uint64_t trkcount;
    uint64_t trkindex;
    uint64_t trkcount2;
    uint64_t trkindex2;
    int speed;
    int pad26cc;
    uint64_t scanmode;
    uint64_t zoneid;
    struct cc_playinginfo playinginfo;
    struct cc_status status;
};

struct cchdl {
    int coid;
    struct cc *cc;
};

struct cc_msg {
    uint64_t hdr[2];
    int req;
    unsigned flags;
};

struct cc_genmsg {
    uint64_t hdr[2];
    union {
        uint64_t cmd;
        struct {
            int req;
            unsigned flags;
        } s;
    } u;
    uint64_t pad;
    uint64_t a;
    uint64_t b;
};

struct cc_bmmsg {
    uint64_t hdr[2];
    int req;
    unsigned flags;
    uint64_t fid;
    uint64_t bmid;
    char name[200];
};

struct cc_attrmsg {
    uint64_t hdr[2];
    union {
        uint64_t cmd;
        struct {
            int req;
            unsigned flags;
        } s;
    } u;
    uint64_t outputid;
    struct cc_outputattr {
        uint64_t a;
        uint64_t b;
        uint64_t c;
    } attr;
};

struct cc_output {
    uint64_t id;
    int iomid;
    char *name;
    int type;
    int pad14;
    struct cc_outputattr attr;
    struct cc_output *prev;
    struct cc_output *next;
};

struct cc_langmsg {
    uint64_t hdr[2];
    union {
        uint64_t cmd;
        struct {
            int req;
            unsigned flags;
        } s;
    } u;
    union {
        uint64_t v;
        char lang[8];
    } l;
};

struct cc_titlechapter {
    uint64_t title;
    uint64_t chapter;
    uint64_t titles;
    uint64_t chapters;
};

int _addoutput(struct cc *cc, struct cc_output **out, int type, uint64_t id, int iomid, const char *path) __asm__("FUN_081b9660");
int _delalloutputdevices(struct cc *cc) __asm__("FUN_081b9840");
int _setoutputattr(struct cc *cc, uint64_t outputid, struct cc_outputattr *attr) __asm__("FUN_081b9900");
int _validatenexttrack(struct cc *cc) __asm__("FUN_081ba3e0");

extern const char graph_a2dp_player[] __asm__("s_08202924");
int strcmp(const char *a, const char *b);

static __inline__ int bt_track(struct cc_track *t)
{
    return t->state == 5 && t->mstype != 0 && strcmp(t->mstype, graph_a2dp_player) == 0;
}
