#ifndef DEV_NVRAM_H
#define DEV_NVRAM_H

#include <devctl.h>
#include <stdint.h>
#include <sys/iofunc.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>

#define NVRAM_SLOG_CODE _SLOG_SETCODE(20002, 100)

#define NVRAM_DEVCTL_SLEEP __DION(_DCMD_MISC, 1)
#define NVRAM_DEVCTL_SRSTAT __DIOF(_DCMD_MISC, 2, int)

typedef struct nvram {
    char *path;
    struct nvram *next;
} nvram_t;

typedef struct config {
    int verbose;
    int severity;
    uint32_t vid;
    uint32_t did;
    uint32_t bar;
    uint32_t offset;
    uint32_t mask;
} config_t;

extern config_t config;
extern iofunc_mount_t nvram_mount;
extern char *control_name;
extern char *device_dir;
extern char *progname;
extern nvram_t *nvram_list;
extern size_t guard_size;
extern int selfrefresh_state;
extern volatile uint32_t *signal_reg;
extern int signals[];
extern char *area_tokens[];

#define TRACE(level, sev, fmt, args...)                                                                              \
    do {                                                                                                             \
        if (config.verbose > (level))                                                                                \
            slogf(NVRAM_SLOG_CODE, config.severity | (sev), "%s: " fmt, progname, ##args);                           \
    } while (0)
#define TRACE_ERROR(fmt, args...) TRACE(1, _SLOG_ERROR, fmt, ##args)
#define TRACE_WARNING(fmt, args...) TRACE(2, _SLOG_WARNING, fmt, ##args)
#define TRACE_NOTICE(fmt, args...) TRACE(3, _SLOG_NOTICE, fmt, ##args)
#define TRACE_INFO(fmt, args...) TRACE(4, _SLOG_INFO, fmt, ##args)
#define TRACE_DEBUG(fmt, args...) TRACE(5, _SLOG_DEBUG1, fmt, ##args)

int fill_guard(void);
void terminate(int status);
void signal_handler(int signo);
int map_nvram(char *name, uint64_t size, int global);
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb);
int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra);
int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb);
iofunc_ocb_t *nvram_ocb_calloc(resmgr_context_t *ctp, iofunc_attr_t *attr);
void nvram_ocb_free(iofunc_ocb_t *ocb);
const char *get_info(const char *key);
char *version_string(char *buf, size_t size);
int detect_cpu(void);
int selfrefresh(void);

#endif
