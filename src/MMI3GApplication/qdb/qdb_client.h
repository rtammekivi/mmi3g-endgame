#ifndef QDB_CLIENT_H
#define QDB_CLIENT_H

#include <errno.h>
#include <fcntl.h>
#include <share.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <alloca.h>
#include <devctl.h>
#include <sys/stat.h>
#include <sys/iomsg.h>
#include <sys/neutrino.h>

#define QDB_CONN_NONBLOCKING 0x02
#define QDB_CONN_TXN_SYNC 0x04
#define QDB_CONN_SHARED 0x01

#define DCMD_QDB_ERRMSG 0x41000517
#define DCMD_QDB_REGISTER 0x8008051e
#define DCMD_QDB_PARAMETER 0xc0100516
#define DCMD_QDB_SETPARAMETER 0xc0100515
#define DCMD_QDB_BLOCKING 0xc004051c
#define DCMD_QDB_ROWCHANGES 0x4008051a
#define DCMD_QDB_ROWID 0x4008051b
#define DCMD_QDB_BEGIN 0x80100518
#define DCMD_QDB_END 0x80100519
#define DCMD_QDB_TRANSSTATE 0x051f
#define DCMD_QDB_STATUS 0xc010051d
#define DCMD_QDB_BACKUP 0x80400520
#define DCMD_QDB_SETDATA 0x80040521
#define DCMD_QDB_SETDATA2 0x80040522
#define DCMD_QDB_INFO 0x0523
#define DCMD_QDB_GETDATA 0x40040524
#define DCMD_QDB_EXCHANGE 0xc0040525
#define DCMD_QDB_TIMEOUT 0x80040526
#define DCMD_QDB_BIND 0x80080527
#define QDB_MAGIC 0x51444231
#define QDB_EBADRESULT (-275)
#define QDB_BLOB 5
#define QDB_NULL 6

typedef struct qdb_hdl {
    int fd;
    unsigned flags;
    int error;
    int info;
    char errmsg[256];
} qdb_hdl_t;

typedef struct qdb_cell {
    unsigned char type;
    int offset;
    int length;
} qdb_cell_t;

typedef struct qdb_header {
    int magic;
    int size;
    unsigned columns;
    unsigned rows;
    unsigned long long changes;
    unsigned long long rowid;
    unsigned char has_changes;
    unsigned char has_rowid;
    unsigned char names;
    unsigned char pad;
    int reserved2;
} qdb_header_t;

#define QDB_OFFSETS(hdr) ((int *)((hdr) + 1))

typedef struct qdb_binding {
    int type;
    int flags;
    int len;
    const void *data;
    int reserved[2];
} qdb_binding_t;

struct qdb_bind_hdr {
    int id;
    short count;
    short total;
    struct {
        int type;
        int flags;
        int len;
    } params[0];
};

typedef struct qdb_result {
    qdb_header_t *hdr;
    int size;
    char *data;
    int length;
} qdb_result_t;

extern const char qdb_fmt_s[];

char *qdb_vmprintf(const char *fmt, va_list ap) __asm__("FUN_089f5200");
int qdb_seterror(qdb_hdl_t *hdl, int code, int rc) __asm__("FUN_089f1840");
qdb_cell_t *qdb_cellptr(qdb_result_t *res, int row, int col) __asm__("FUN_089f1940");
int qdb_send(qdb_hdl_t *hdl, const char *stmt) __asm__("FUN_089f1e20");
int qdb_resinit(qdb_result_t *res, int size) __asm__("FUN_089f1fa0");
qdb_result_t *qdb_getresult(qdb_hdl_t *hdl) __asm__("FUN_089f2000");
qdb_hdl_t *qdb_connect(const char *name, int flags) __asm__("FUN_089f19e0");
int qdb_disconnect(qdb_hdl_t *hdl) __asm__("FUN_089f1b60");
int qdb_setflags(qdb_hdl_t *hdl, int mask, int flags) __asm__("FUN_089f1be0");
const char *qdb_geterrmsg(qdb_hdl_t *hdl) __asm__("FUN_089f1ce0");
int qdb_geterrcode(qdb_hdl_t *hdl) __asm__("FUN_089f1d20");
int qdb_register(qdb_hdl_t *hdl, int type, int flags, const void *data, int size) __asm__("FUN_089f1d40");
int qdb_statement(qdb_hdl_t *hdl, const char *fmt, ...) __asm__("FUN_089f1ea0");
int qdb_getresultinfo(qdb_result_t *res, int which) __asm__("FUN_089f2140");
int qdb_columns(qdb_result_t *res) __asm__("FUN_089f2240");
int qdb_rows(qdb_result_t *res) __asm__("FUN_089f2280");
char *qdb_column_name(qdb_result_t *res, int col) __asm__("FUN_089f22c0");
int qdb_column_index(qdb_result_t *res, const char *name) __asm__("FUN_089f2340");
int qdb_cell_type(qdb_result_t *res, int row, int col) __asm__("FUN_089f2400");
int qdb_cell_length(qdb_result_t *res, int row, int col) __asm__("FUN_089f2440");
void *qdb_cell(qdb_result_t *res, int row, int col) __asm__("FUN_089f2480");
int qdb_printmsg(FILE *fp, qdb_result_t *res, int format) __asm__("FUN_089f24e0");
int qdb_freeresult(qdb_result_t *res) __asm__("FUN_089f2ba0");
int qdb_parameter(qdb_hdl_t *hdl, int which) __asm__("FUN_089f2be0");
int qdb_setparameter(qdb_hdl_t *hdl, int which, int value) __asm__("FUN_089f2ca0");
int qdb_setblocking(qdb_hdl_t *hdl, int blocking) __asm__("FUN_089f2d60");
unsigned long long qdb_rowchanges(qdb_hdl_t *hdl, qdb_result_t *res) __asm__("FUN_089f2e40");
unsigned long long qdb_last_insert_rowid(qdb_hdl_t *hdl, qdb_result_t *res) __asm__("FUN_089f2f00");
int qdb_begin(qdb_hdl_t *hdl, int mode) __asm__("FUN_089f2fc0");
int qdb_end(qdb_hdl_t *hdl, int mode) __asm__("FUN_089f3080");
int qdb_gettransstate(qdb_hdl_t *hdl, int *state) __asm__("FUN_089f3140");
int qdb_status(qdb_hdl_t *hdl, int which, int *a, int *b, int *c) __asm__("FUN_089f3200");
int qdb_backup(qdb_hdl_t *hdl, int flags, const char *name) __asm__("FUN_089f32e0");
int qdb_setdata(qdb_hdl_t *hdl, void *data, int size, int flag) __asm__("FUN_089f33c0");
int qdb_getinfo(qdb_hdl_t *hdl) __asm__("FUN_089f3480");
int qdb_getdata(qdb_hdl_t *hdl, void *buf, unsigned size) __asm__("FUN_089f3540");
qdb_result_t *qdb_query_stmt(qdb_hdl_t *hdl, const char *stmt) __asm__("FUN_089f3620");
qdb_result_t *qdb_query_direct(qdb_hdl_t *hdl, const char *stmt, int size) __asm__("FUN_089f3660");
qdb_result_t *qdb_query(qdb_hdl_t *hdl, int size, const char *fmt, ...) __asm__("FUN_089f3880");
int qdb_settimeout(qdb_hdl_t *hdl, int timeout) __asm__("FUN_089f39c0");
int qdb_bind(qdb_hdl_t *hdl, int id, const qdb_binding_t *params, unsigned char n) __asm__("FUN_089f3a80");
int qdb_exchange(qdb_hdl_t *hdl, const void *data, int size) __asm__("FUN_089f3c60");

#endif
