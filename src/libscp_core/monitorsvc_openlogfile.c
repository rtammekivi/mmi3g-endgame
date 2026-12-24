#include "scp.h"

typedef struct MonLogCfg {
    int a0[10];
    int flags;
} MonLogCfg;

typedef struct MonLog {
    void *disp;
    int a4[12];
    int serial;
    int a56[8];
    int serialFd;
    int a92[5];
    MonLogCfg *cfg;
    int a116[2];
    int header;
} MonLog;

typedef struct MonLogFile {
    int index;
    int written;
    void *file;
    int count;
    int size;
    int a20;
    const char *name;
    int open;
} MonLogFile;

extern int sendErrors __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);
int StarRec_PAL_sprintf(char *buf, const char *format, ...);
void *StarRec_PAL_fopen(const char *name, const char *mode);
int StarRec_PAL_fwrite(const void *data, int size, int count, void *file);
int StarRec_PAL_open(const char *name, int mode);
int monitorSvcOpenLogFile(MonLog *m, MonLogFile *f) __asm__("FUN_000194d8");

static const char logNameInvalid[] __attribute__((aligned(4))) = "monitorSvcOpenLogFile(): invalid filename.";
static const char logNameCopyFailed[] __attribute__((aligned(4))) = "monitorSvcOpenLogFile(): gcf_strcpy() failed.";
const char monitorLogNameFormat[] __attribute__((visibility("hidden"), aligned(4))) = "_%02d.log";
static const char logPrintFailed[] __attribute__((aligned(4))) =
    "monitorSvcOpenLogFile(): StarRec_PAL_sprintf() failed.";
static const char logNameAppendFailed[] __attribute__((aligned(4))) = "monitorSvcOpenLogFile(): gcf_strcat() failed.";
const char monitorLogFileMode[] __attribute__((visibility("hidden"), aligned(4))) = "w+b";

int monitorSvcOpenLogFile(MonLog *m, MonLogFile *f)
{
    int ret = 0;
    char path[256];
    char number[8];
    char header[36];

    if (m == NULL || f == NULL) {
        ret = 1;
    } else if (f->size != -1) {
        if (StarRec_PAL_strlen(f->name) > 248u) {
            CDispatcher_SendError2Router(m->disp, logNameInvalid);
            ret = 1;
        } else if (StarRec_PAL_strcpy(path, f->name) == NULL) {
            CDispatcher_SendError2Router(m->disp, logNameCopyFailed);
            ret = 1;
        } else if (StarRec_PAL_sprintf(number, monitorLogNameFormat, f->index) < 0) {
            CDispatcher_SendError2Router(m->disp, logPrintFailed);
            ret = 1;
        } else if (StarRec_PAL_strcat(path, number) == NULL) {
            CDispatcher_SendError2Router(m->disp, logNameAppendFailed);
            ret = 1;
        } else {
            f->file = StarRec_PAL_fopen(path, monitorLogFileMode);
            if (f->file == NULL) {
                if (sendErrors < 10) {
                    sendErrors++;
                    CDispatcher_SendError2Router(m->disp, "monitorSvcOpenLogFile(): StarRec_PAL_fopen() failed.");
                } else if (m->cfg->flags & 1) {
                    m->cfg->flags--;
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcOpenLogFile(): too much errors: disabled log to file.");
                }
                ret = 1;
            }
        }
        if (m->serial != 0) {
            m->serialFd = StarRec_PAL_open(path, 2);
            if (m->serialFd == -1) {
                if (sendErrors < 10) {
                    sendErrors++;
                    CDispatcher_SendError2Router(m->disp, "monitorSvcOpenLogFile(): StarRec_PAL_open() failed.");
                } else if (m->cfg->flags & 1) {
                    m->cfg->flags--;
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcOpenLogFile(): too much errors: disabled log to file.");
                }
                ret = 1;
            }
        }
        if (ret == 0) {
            f->written = 0;
            f->count++;
            f->open = 1;
            if (m->header != 0) {
                if (StarRec_PAL_sprintf(header, "#MSVC_LOG V1.0 UTF-8 %010d;\r\n", f->count) < 0) {
                    CDispatcher_SendError2Router(m->disp, logPrintFailed);
                    ret = 1;
                } else if (StarRec_PAL_fwrite(header, 1, 34, f->file) != 34) {
                    CDispatcher_SendError2Router(m->disp, "monitorSvcOpenLogFile(): StarRec_PAL_fwrite() failed.");
                    ret = 1;
                } else {
                    f->written += 34;
                }
            }
        }
    } else {
        if (StarRec_PAL_strlen(f->name) > 255u) {
            CDispatcher_SendError2Router(m->disp,
                                         "monitorSvcOpenLogFile(): invalid filename invalid filename at unlimited "
                                         "file size.");
            ret = 1;
        } else if (StarRec_PAL_strcpy(path, f->name) == NULL) {
            CDispatcher_SendError2Router(m->disp,
                                         "monitorSvcOpenLogFile(): gcf_strcpy() failed at unlimited file size.");
            ret = 1;
        } else {
            f->file = StarRec_PAL_fopen(path, monitorLogFileMode);
            if (f->file == NULL) {
                if (sendErrors < 10) {
                    sendErrors++;
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcOpenLogFile(): StarRec_PAL_fopen() failed at unlimited "
                                                 "file size.");
                } else if (m->cfg->flags & 1) {
                    m->cfg->flags--;
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcOpenLogFile(): too much errors: disabled log to file.");
                }
                ret = 1;
            }
        }
        if (m->serial != 0) {
            m->serialFd = StarRec_PAL_open(path, 2);
            if (m->serialFd == -1) {
                if (sendErrors < 10) {
                    sendErrors++;
                    CDispatcher_SendError2Router(m->disp, "monitorSvcOpenLogFile(): StarRec_PAL_open() failed.");
                } else if (m->cfg->flags & 1) {
                    m->cfg->flags--;
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcOpenLogFile(): too much errors: disabled log to file.");
                }
                ret = 1;
            }
        }
        if (ret == 0) {
            f->written = 0;
            f->count++;
            f->open = 1;
            if (m->header != 0) {
                if (StarRec_PAL_sprintf(header, "#MSVC_LOG V1.0 UTF-8 %010d;\r\n", f->count) < 0) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcOpenLogFile(): StarRec_PAL_sprintf() failed at unlimited "
                                                 "file size.");
                    ret = 1;
                } else if (StarRec_PAL_fwrite(header, 1, 34, f->file) != 34) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "monitorSvcOpenLogFile(): StarRec_PAL_fwrite() failed at unlimited "
                                                 "file size.");
                    ret = 1;
                } else {
                    f->written += 34;
                }
            }
        }
    }
    return ret;
}
