#ifndef CHBSQLITE_H
#define CHBSQLITE_H

#include "../persistence/sqlite.h"

typedef __builtin_va_list va_list;
struct sqlite3_context;
struct sqlite3_value;

int sqlite3_errcode(sqlite3 *database) __asm__("FUN_0804b334");
const char *sqlite3_errmsg(sqlite3 *database) __asm__("FUN_0804abc4");
const char *sqlite3_column_name(sqlite3_stmt *statement, int column) __asm__("FUN_0804bd98");
const char *sqlite3_column_decltype(sqlite3_stmt *statement, int column) __asm__("FUN_0804d014");
int sqlite3_column_int(sqlite3_stmt *statement, int column) __asm__("FUN_0804bcf0");
extern "C" long long sqlite3_column_int64(sqlite3_stmt *statement, int column);
int sqlite3_bind_text(sqlite3_stmt *statement, int index, const char *text, int size, void (*destructor)(void *))
    __asm__("FUN_0804c738");
void *sqlite3_profile(sqlite3 *database, void (*callback)(void *, const char *, unsigned long long), void *context)
    __asm__("FUN_0804bd0c");
int sqlite3_create_collation(sqlite3 *database, const char *name, int encoding, void *context,
                             int (*compare)(void *, int, const void *, int, const void *)) __asm__("FUN_0804cb44");
char *sqlite3_vmprintf(const char *format, va_list arguments) __asm__("FUN_080497f8");
void sqlite3_free(void *p) __asm__("FUN_0804c674");
long long sqlite3_last_insert_rowid(sqlite3 *database) __asm__("FUN_0804b2a8");
int sqlite3_prepare_v2(sqlite3 *database, const char *sql, int length, sqlite3_stmt **statement, const char **tail)
    __asm__("FUN_0804badc");
int sqlite3_busy_handler(sqlite3 *database, int (*handler)(void *, int), void *context) __asm__("FUN_0804a5dc");

enum { SQLITE_INTEGER = 1, SQLITE_FLOAT = 2, SQLITE_TEXT = 3, SQLITE_NULL = 5 };
enum { SQLITE_BUSY = 5, SQLITE_IOERR = 10, SQLITE_CORRUPT = 11, SQLITE_CANTOPEN = 14, SQLITE_NOTADB = 26 };

#endif
