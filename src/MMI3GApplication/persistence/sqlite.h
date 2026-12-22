#ifndef SQLITE_H
#define SQLITE_H

struct sqlite3;
struct sqlite3_stmt;

int sqlite3_open(const char *path, sqlite3 **database) __asm__("FUN_0804961c");
int sqlite3_close(sqlite3 *database) __asm__("FUN_0804930c");
int sqlite3_prepare(sqlite3 *database, const char *sql, int length, sqlite3_stmt **statement, const char **tail)
    __asm__("FUN_0804c364");
int sqlite3_bind_blob(sqlite3_stmt *statement, int index, const void *data, int size, void (*destructor)(void *))
    __asm__("FUN_080491d8");
int sqlite3_bind_int(sqlite3_stmt *statement, int index, int value) __asm__("FUN_08048f38");
int sqlite3_bind_int64(sqlite3_stmt *statement, int index, long long value) __asm__("FUN_0804b890");
int sqlite3_exec(sqlite3 *database, const char *sql, int (*callback)(void *, int, char **, char **), void *context,
                 char **error) __asm__("FUN_0804d228");
int sqlite3_step(sqlite3_stmt *statement) __asm__("FUN_0804ad84");
int sqlite3_column_type(sqlite3_stmt *statement, int column) __asm__("FUN_08049248");
const void *sqlite3_column_blob(sqlite3_stmt *statement, int column) __asm__("FUN_0804aa20");
int sqlite3_column_bytes(sqlite3_stmt *statement, int column) __asm__("FUN_080494cc");
int sqlite3_finalize(sqlite3_stmt *statement) __asm__("FUN_0804a048");

enum { SQLITE_BLOB = 4 };
enum { SQLITE_OK = 0, SQLITE_ROW = 100, SQLITE_DONE = 101 };

#define SQLITE_TRANSIENT ((void (*)(void *)) -1)

#endif
