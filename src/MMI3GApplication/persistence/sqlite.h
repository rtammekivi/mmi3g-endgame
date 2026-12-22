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
int sqlite3_step(sqlite3_stmt *statement) __asm__("FUN_0804ad84");
int sqlite3_finalize(sqlite3_stmt *statement) __asm__("FUN_0804a048");

enum { SQLITE_OK = 0, SQLITE_ROW = 100, SQLITE_DONE = 101 };

#define SQLITE_TRANSIENT ((void (*)(void *)) -1)

#endif
