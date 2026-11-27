#ifndef MEDIACOPIER_H
#define MEDIACOPIER_H

#include "mmeint.h"
#include <pthread.h>
#include <time.h>
#include <sys/neutrino.h>

struct mediacopier_status {
    uint64_t msid;
    uint64_t srcfid;
    uint64_t dstfid;
    int state;
    int pad;
    uint64_t pos;
    uint64_t len;
};

struct mediacopier_current {
    struct mediacopier_status status;
    pthread_mutex_t mutex;
};

struct mc_event {
    unsigned size;
    int type;
};

struct iom_error {
    unsigned code;
    int a;
    int b;
    int c;
};

struct mc_error_event {
    unsigned size;
    int type;
    struct iom_error err;
};

struct mc_time {
    uint64_t a;
    uint64_t pos;
    uint64_t len;
    uint64_t d;
};

int iom_create_graph(const char *device, const char *name, int flags);
int iom_destroy_graph(int graph);
int iom_set_output_file(int graph, const char *url, int flags);
int iom_attach_input(int graph, const char *url, int a, int b);
int iom_set_time_notification(int graph, int ms);
int iom_set_metadata(int graph, void *md);
int iom_play(int graph);
int iom_read_events(int graph, void *buf, unsigned size, void *state);
int iom_get_time(int graph, struct mc_time *tm);
int ntfy_add_event_copy_error(uint64_t ntfy, int code, uint64_t msid, uint64_t fid);
struct mediacopier_metadata {
    char *title;
    char *artist;
    char *composer;
    char *album;
    char *genre;
    char *description;
    char pad[40];
    unsigned short year;
    char a;
    char b;
    unsigned short tracknum;
    unsigned short discnum;
};

char *replace_illegal_char(char *s, int dir) __asm__("FUN_081c2440");
void mediacopier_dump_metadata(struct mediacopier_metadata *md) __asm__("FUN_081c4cc0");
int iom_get_error_info(int graph, struct iom_error *err);
int mediacopier_event(int graph, uint64_t msid, void *ev) __asm__("FUN_081c12a0");
int mediacopier_delete_incomplete(void *db, char library, uint64_t fid, const char *path) __asm__("FUN_081c1420");

extern pthread_mutex_t mutex;
extern pthread_cond_t cond;
extern pthread_cond_t cond_CopyinProgress;
extern pthread_cond_t cond_CopyCancel;
extern int mediacopier_Enabled;
extern int mediacopier_mode;
extern uint64_t mediacopier_DestFid;
extern uint64_t mediacopier_CopyFid;
extern uint64_t mediacopier_PriorityFid;
extern struct mediacopier_current mc_current __asm__("d_0822be30");
extern int copy_progress __asm__("d_0822be68");
extern int copy_cancel __asm__("d_0822be6c");

void mediacopier_copy_progress_set(int state);
void mediacopier_continue(void);
int mediacopier_copy_progress_block(void);
void mediacopier_cancel_block(void);
uint64_t mediacopier_check_fid(void *db, uint64_t fid);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
void mediacopier_cancel(int how);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
int qdb_statement(void *hdl, const char *fmt, ...);
char *qdb_geterrmsg(void *hdl);
int mmpl_ms_isactive(void *db, uint64_t msid);

extern uint64_t mediacopier_dstmsid;
extern uint64_t mediacopier_encodeformatid;
extern char mediacopier_dstfolder[];
extern char mediacopier_dstfilename[];
extern char *illegal_dir_chars __asm__("d_0822be90");
extern char *illegal_file_chars __asm__("d_0822be94");

#endif
