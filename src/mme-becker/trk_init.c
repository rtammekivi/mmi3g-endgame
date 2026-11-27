#include "trk.h"

int mmpl_connect(void *db, const char *name);
void mmpl_disconnect(void *db);
void *trkmngr(void **db) __asm__("FUN_081a7c00");

extern const char *mmedb;

int trk_init(void)
{
    pthread_t tid;
    void *db;
    int rc;

    db = malloc(1416);
    if (db == NULL || mmpl_connect(db, mmedb) == -1) {
        MME_LOG(1, "trk_init", 513, 0, "Could setup MMPL connection %s", strerror(errno));
    } else {
        rc = pthread_create(&tid, NULL, (void *(*)(void *))trkmngr, db);
        if (rc == 0)
            return 0;
        errno = rc;
        MME_LOG(1, "trk_init", 521, 0, "Couldn't create trkmngr: %s", strerror(rc));
        mmpl_disconnect(db);
    }
    free(db);
    return -1;
}
