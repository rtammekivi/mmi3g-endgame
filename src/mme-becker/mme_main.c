#include <stdarg.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/procmgr.h>
#include <sys/slog.h>
#include "mmeint.h"

struct mme_db {
    char pad[1416];
};

struct devattr {
    iofunc_attr_t attr;
    char attrpad[0x70 - sizeof(iofunc_attr_t)];
    int id;
    int pad74;
    uint64_t ccid;
    void *hdl;
    void *cc;
    int busy;
    int pad8c;
};

IOFUNC_OCB_T *ocb_calloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr);
void ocb_free(IOFUNC_OCB_T *ocb);
int options(int argc, char **argv);
int sql_verify_database_versions(struct mme_db *db);
int conf_init(const char *file);
int char_convert_init(void);
int mme_load_mds(void);
int mmpl_connect(struct mme_db *db, const char *name);
int mmpl_startup(struct mme_db *db);
int mmpl_disconnect(struct mme_db *db);
int lang_init(struct mme_db *db);
int cc_global_init(void);
int init_dynamic_columns(struct mme_db *db);
int sync_init(void);
int db_cleanup_start(void);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
void *cc_create(unsigned id, const char *name, uint64_t zone);
void *cc_connect(void *cc);
int trk_init(void);
int mme_ms_locking_init(void);
int device_detection_start(void);
void *mediacopier(void *arg);
void *sync_background_manager(void *arg);
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb);
int io_msg(resmgr_context_t *ctp, io_msg_t *msg, RESMGR_OCB_T *ocb);
int ocb_lock(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb);
int ocb_unlock(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb);
int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb);

extern char *mmedb;
extern struct mme_db mm_dbmmpl;
extern unsigned max_controlcontexts;
extern char start_dev_detection;
extern char io_unblock_handling;
extern struct devattr *deviceattr;
extern dispatch_t *dpp;
extern resmgr_attr_t resmgr_attr;
extern short foreground;
extern short cdrom_concurrent_reader;
extern short option_sync_stats;
extern resmgr_connect_funcs_t connect_funcs __asm__("d_08233288");
extern resmgr_io_funcs_t io_funcs __asm__("d_082332ac");

struct ocb_funcs {
    unsigned nfuncs;
    IOFUNC_OCB_T *(*ocb_calloc)(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr);
    void (*ocb_free)(IOFUNC_OCB_T *ocb);
};

struct ocb_funcs ocb_funcs = { 2, ocb_calloc, ocb_free };
iofunc_mount_t mountpoint = { 0, 5, 0, 0, (iofunc_funcs_t *)&ocb_funcs };
static char *conf_file = NULL;
short option_debug = 0;
short print_schema_version = 0;
char option_log_to_stderr = 0;

int mme_main(int argc, char **argv)
{
    thread_pool_attr_t pool_attr;
    pthread_attr_t attr;
    struct mme_db db;
    char path[100];
    void *res;
    thread_pool_t *tp;
    int nrows;
    int i;
    char *name;
    int id;
    uint64_t zone;

    MME_VLOG(-1, 5, "mme_main", 185, 0, "MME Version %d built on date %s", 256, "Jan 12 2009");
    if (options(argc, argv) != 0)
        return 1;
    if (print_schema_version) {
        if (sql_verify_database_versions(NULL) == 0)
            return 0;
        return 1;
    }
    if (conf_init(conf_file) == -1) {
        MME_LOG(1, "mme_main", 201, 0, "Could not start the mme because there was a problem with initial configuration.");
        return 1;
    }
    if (char_convert_init() == -1) {
        MME_LOG(1, "mme_main", 206, 0, "Could not initialize external character converter");
        return 1;
    }
    if (mme_load_mds() != 0) {
        MME_LOG(1, "mme_main", 212, 0, "Could not initialize MDS plugins, %s", strerror(errno));
        return 1;
    }
    if (mmpl_connect(&db, mmedb) == -1) {
        MME_LOG(1, "mme_main", 220, 0, "Could not connect to Multi Media Playlist database");
        return 1;
    }
    if (sql_verify_database_versions(&db) == -1) {
        if (errno != 275)
            return 1;
        return 2;
    }
    if (mmpl_startup(&db) == -1) {
        MME_LOG(1, "mme_main", 234, 0, "Could not start mmpl library");
        return 1;
    }
    if (lang_init(&db) == -1 && verbose >= 0)
        MME_LOG(3, "mme_main", 239, 0, "Error initializing default language.");
    mmpl_disconnect(&db);
    if (mmpl_connect(&mm_dbmmpl, mmedb) == -1) {
        MME_LOG(1, "mme_main", 249, 0, "Could not connect to mmpl database");
        return 1;
    }
    if (cc_global_init() == -1) {
        MME_LOG(1, "mme_main", 254, 0, "Could not initilize generic CC server globals");
        return 1;
    }
    if (init_dynamic_columns(&mm_dbmmpl) == -1)
        return 1;
    if (sync_init() == -1) {
        MME_LOG(1, "mme_main", 263, 0, "unable to initialize the sync manager");
        return 1;
    }
    if (db_cleanup_start() == -1) {
        MME_LOG(1, "mme_main", 268, 0, "unable to initialize the database clean-up thread");
        return 1;
    }
    if ((dpp = dispatch_create()) == NULL) {
        MME_LOG(2, "mme_main", 277, 0, "%s: Unable to allocate dispatch handle.", argv[0]);
        return 1;
    }
    memset(&resmgr_attr, 0, sizeof resmgr_attr);
    resmgr_attr.nparts_max = 2;
    resmgr_attr.msg_max_size = 8000;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
    io_funcs.devctl = io_devctl;
    io_funcs.msg = io_msg;
    io_funcs.lock_ocb = ocb_lock;
    io_funcs.unlock_ocb = ocb_unlock;
    if (io_unblock_handling)
        io_funcs.unblock = io_unblock;
    if (sql_exec(&mm_dbmmpl, 0, "SELECT ccid, name, zoneid FROM controlcontexts ORDER BY ccid;", NULL, 0, &res) == -1) {
        MME_LOG(2, "mme_main", 312, 0, "Could not get controlcontexts");
        return 1;
    }
    if (qdb_rows(res) <= 0) {
        qdb_freeresult(res);
        MME_LOG(2, "mme_main", 318, 0, "There are no controlcontexts defined");
        return 1;
    }
    if ((deviceattr = calloc(max_controlcontexts, sizeof *deviceattr)) == NULL) {
        MME_LOG(2, "mme_main", 325, 0, "Could not allocate devices");
        return 1;
    }
    nrows = qdb_rows(res);
    for (i = 0; i < nrows && i < max_controlcontexts; i++) {
        name = qdb_cell(res, i, 1);
        if (name == NULL || snprintf(path, sizeof path, "%s%s", "/dev/mme/", name) >= sizeof path) {
            MME_VLOG(0, 3, "mme_main", 340, 1, "Invalid controlcontext name: %s.", name ? name : "");
            return 1;
        }
        deviceattr[i].ccid = *(uint64_t *)qdb_cell(res, i, 0);
        zone = *(uint64_t *)qdb_cell(res, i, 2);
        deviceattr[i].cc = cc_create(deviceattr[i].ccid, name, zone);
        if (deviceattr[i].cc == NULL) {
            MME_LOG(1, "mme_main", 349, 0, "Could not start control context %s:%lld", name, deviceattr[i].ccid);
            return 1;
        }
        deviceattr[i].hdl = cc_connect(deviceattr[i].cc);
        if (deviceattr[i].hdl == NULL) {
            MME_LOG(1, "mme_main", 356, 0, "Could not connect control context %s:%lld", name, deviceattr[i].ccid);
            return 1;
        }
        iofunc_attr_init(&deviceattr[i].attr, S_IFNAM | 0666, NULL, NULL);
        deviceattr[i].attr.mount = &mountpoint;
        id = resmgr_attach(dpp, &resmgr_attr, path, _FTYPE_ANY, 0, &connect_funcs, &io_funcs, &deviceattr[i]);
        if (id == -1) {
            MME_LOG(1, "mme_main", 374, 0, "resmgr_attach failed. Please be sure you're running as root.");
            exit(1);
        }
        deviceattr[i].id = id;
        deviceattr[i].busy = 0;
    }
    qdb_freeresult(res);
    trk_init();
    if (!foreground)
        procmgr_daemon(0, PROCMGR_DAEMON_NOCHDIR | PROCMGR_DAEMON_NOCLOSE | PROCMGR_DAEMON_NODEVNULL | PROCMGR_DAEMON_KEEPUMASK);
    memset(&pool_attr, 0, sizeof pool_attr);
    pool_attr.handle = dpp;
    pool_attr.context_alloc = dispatch_context_alloc;
    pool_attr.block_func = dispatch_block;
    pool_attr.unblock_func = dispatch_unblock;
    pool_attr.handler_func = dispatch_handler;
    pool_attr.context_free = dispatch_context_free;
    pool_attr.lo_water = 2;
    pool_attr.hi_water = 10;
    pool_attr.increment = 1;
    pool_attr.maximum = 50;
    if ((tp = thread_pool_create(&pool_attr, POOL_FLAG_EXIT_SELF)) == NULL) {
        MME_LOG(2, "mme_main", 413, 0, "%s: Unable to initialize thread pool.", argv[0]);
        return 1;
    }
    if (mme_ms_locking_init() == -1) {
        MME_LOG(1, "mme_main", 422, 0, "Unable to initialize media store locking system.");
        return 1;
    }
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (start_dev_detection && device_detection_start() == -1) {
        MME_LOG(1, "mme_main", 431, 0, "Unable to start media store detection.");
        return 1;
    }
    pthread_create(NULL, &attr, mediacopier, NULL);
    pthread_create(NULL, &attr, sync_background_manager, NULL);
    thread_pool_start(tp);
    return 0;
}

void set_debug(short v, short d)
{
    verbose = v;
    option_debug = d;
}

int options(int argc, char **argv)
{
    int c;
    int errs = 0;

    verbose = 0;
    option_debug = 0;
    cdrom_concurrent_reader = 0;
    foreground = 0;
    option_sync_stats = 0;
    while ((c = getopt(argc, argv, "c::DFSvVs")) != -1) {
        switch (c) {
        case 'c':
            conf_file = strdup(optarg);
            break;
        case 'D':
            option_debug++;
            break;
        case 'F':
            foreground = 1;
            break;
        case 'S':
            option_sync_stats++;
            break;
        case 'v':
            verbose++;
            break;
        case 's':
            option_log_to_stderr = 1;
            break;
        case 'V':
            print_schema_version = 1;
            break;
        case '?':
            errs++;
            break;
        }
    }
    if (errs) {
        MME_LOG(2, "options", 525, 0, "Improper usage");
        return EINVAL;
    }
    return 0;
}

void mme_log(int level, const char *fn, int line, int verbosity, const char *fmt, ...)
{
    va_list ap;
    char buf[4096];
    int err = errno;

    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    slogf(27, level, "MME:%s(%d): %s", fn, line, buf);
    if (option_log_to_stderr) {
        char tbuf[64];
        time_t t;
        const char *lv;

        t = time(NULL);
        strftime(tbuf, sizeof tbuf, "%T", localtime(&t));
        switch (level) {
        case 0:
            lv = "STDN";
            break;
        case 1:
            lv = "CRIT";
            break;
        case 2:
            lv = "ERRO";
            break;
        case 3:
            lv = "WARN";
            break;
        case 4:
            lv = "NOTE";
            break;
        case 5:
            lv = "INFO";
            break;
        case 6:
            lv = "DBG1";
            break;
        case 7:
            lv = "DBG2";
            break;
        case 0xab:
            lv = "QDBE";
            break;
        default:
            lv = "UKWN";
            break;
        }
        fprintf(stderr, "%s | %s | %-28s |%-4d| %s\n", tbuf, lv, fn, line, buf);
    }
    errno = err;
}
