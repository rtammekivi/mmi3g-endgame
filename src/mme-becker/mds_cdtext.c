#include "mmeint.h"

#define cdtext_rating (*(int *)0x08228164)

int conf_get_int_from_element_attr(void *e, const char *name, const char *attr, int *value, int def);
int cdtext_sync(struct sync_ctx *c, int query) __asm__("FUN_0811e5e0");

int cdtext_init(void)
{
    void *e;

    if (verbose > 1)
        mme_log(5, "cdtext_init", 26, 2, "Initializing MDS 'cdtext'.");
    if ((e = conf_get_element("Database/Synchronization/MDS")) != 0)
        conf_get_int_from_element_attr(e, "cdtext", "rating", &cdtext_rating, 80);
    return 1;
}

int cdtext_getRating(void *db, void *mss, int type, uint64_t msid)
{
    struct sync_ctx c;
    int rating = 0;

    if (cdtext_rating == 0)
        return 0;
    if (type == 1) {
        c.db = db;
        c.mountpath = 0;
        c.msid = msid;
        c.storagetype = 1;
        c.thread = 0;
        if (cdtext_sync(&c, 1) == 0)
            rating = cdtext_rating;
    }
    return rating;
}

int cdtext_updateMediastoreMetaData(struct sync_ctx *c)
{
    return cdtext_sync(c, 0);
}
