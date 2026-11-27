#ifndef QDB_H
#define QDB_H

#include <stdarg.h>
#include <stdio.h>
#include <inttypes.h>

#define QDB_CONN_DFLT_SHARE 0x01
#define QDB_CONN_NONBLOCKING 0x02
#define QDB_CONN_STMT_ASYNC 0x04

#define DCMD_QDB_ERRMSG __DIOF(_DCMD_MISC, 0x17, char[256])
#define DCMD_QDB_SETOPTION __DIOTF(_DCMD_MISC, 0x15, char[16])
#define DCMD_QDB_GETOPTION __DIOTF(_DCMD_MISC, 0x16, char[16])
#define DCMD_QDB_VACUUM __DIOT(_DCMD_MISC, 0x18, char[16])
#define DCMD_QDB_BACKUP __DIOT(_DCMD_MISC, 0x19, char[16])
#define DCMD_QDB_ROWID __DIOF(_DCMD_MISC, 0x1a, uint64_t)
#define DCMD_QDB_ROWCHANGES __DIOF(_DCMD_MISC, 0x1b, uint64_t)
#define DCMD_QDB_BUSYTIMEOUT __DIOTF(_DCMD_MISC, 0x1c, int)
#define DCMD_QDB_DBSIZE __DIOTF(_DCMD_MISC, 0x1d, char[16])
#define DCMD_QDB_BINDING __DIOT(_DCMD_MISC, 0x1e, char[8])
#define DCMD_QDB_BKCANCEL __DION(_DCMD_MISC, 0x1f)
#define DCMD_QDB_TRANSACTION __DIOT(_DCMD_MISC, 0x20, char[64])
#define DCMD_QDB_COLLATION __DIOT(_DCMD_MISC, 0x21, int)
#define DCMD_QDB_TRANSSTATE __DION(_DCMD_MISC, 0x23)
#define DCMD_QDB_DATASOURCE __DIOF(_DCMD_MISC, 0x24, int)
#define DCMD_QDB_STMT_INIT __DIOTF(_DCMD_MISC, 0x25, int)
#define DCMD_QDB_STMT_FREE __DIOT(_DCMD_MISC, 0x26, int)
#define DCMD_QDB_STMT_EXEC __DIOT(_DCMD_MISC, 0x27, char[8])

#define QDB_RESULT_MAGIC 0x51444231

#define QDB_INTEGER 1
#define QDB_REAL 2
#define QDB_TEXT 3
#define QDB_BLOB 5
#define QDB_NULL 6

#define QDB_OPTION_0 0
#define QDB_OPTION_1 1
#define QDB_OPTION_NAMES 2

typedef struct {
    int fd;
    int flags;
    int err;
    int errcode;
    char errmsg[256];
} qdb_hdl_t;

typedef struct {
    unsigned char type;
    int offset;
    int length;
} qdb_cell_t;

typedef struct {
    int magic;
    int dataoff;
    unsigned ncols;
    unsigned nrows;
    uint64_t rowid;
    uint64_t changes;
    unsigned char option0;
    unsigned char option1;
    unsigned char names;
    int pad2;
    int offsets[1];
} qdb_reshdr_t;

typedef struct {
    qdb_reshdr_t *hdr;
    int hdrlen;
    char *data;
    int datalen;
} qdb_result_t;

typedef struct {
    int type;
    int index;
    int length;
    const void *data;
    int pad[2];
} qdb_binding_t;

extern const char qdb_fmt_s[];

int qdb_seterr(qdb_hdl_t *hdl, int rc, int ret);
qdb_cell_t *qdb_getcell(qdb_result_t *res, int row, int col);
int qdb_rows(qdb_result_t *res);
int qdb_columns(qdb_result_t *res);
int qdb_getresultoption(qdb_result_t *res, int option);
char *qdb_column_name(qdb_result_t *res, int col);
int qdb_cell_type(qdb_result_t *res, int row, int col);
void *qdb_cell(qdb_result_t *res, int row, int col);
char *qdb_vmprintf(const char *format, va_list ap);
char *qdb_mprintf(const char *format, ...);
char *qdb_snprintf(int n, char *buf, const char *format, ...);

#endif
