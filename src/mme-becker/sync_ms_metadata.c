#include "sync.h"
#include <alloca.h>

struct mds {
    char *name;
    int pad4[2];
    int (*rate)(int a, int b, int c, void *arg, uint64_t msid);
    int (*update)(void *ms);
};

struct ms_info {
    uint64_t msid;
    int f8;
    int padc[2];
    int f20;
    int pad18;
    int f28;
};

struct mds_rating {
    int rating;
    struct mds *mds;
};

#define mds_plugins (*(struct mds ***)0x082348c8)

int sync_ms_metadata(struct ms_info *ms, void *arg)
{
    struct mds_rating *rated;
    struct mds_rating tmp;
    int count;
    int rc;
    int i;
    int j;

    count = 0;
    for (i = 0; mds_plugins[i] != NULL; i++)
        ;
    if (i == 0 || (rated = alloca(i * sizeof *rated)) == NULL)
        return 4;
    memset(rated, 0, i * sizeof *rated);
    for (i = 0; mds_plugins[i] != NULL; i++) {
        if (mds_plugins[i]->update) {
            rc = mds_plugins[i]->rate(ms->f20, ms->f28, ms->f8, arg, ms->msid);
            do {
                if (verbose > 2)
                    mme_log(5, "sync_ms_metadata", 2862, 3, "MDS '%s' rated media store %llu %d.", mds_plugins[i]->name ? mds_plugins[i]->name : "<no name>", ms->msid, rc);
            } while (0);
            if (rc) {
                rated[count].rating = rc;
                rated[count].mds = mds_plugins[i];
                count++;
            }
        }
    }
    for (i = count - 2; i >= 0; i--) {
        tmp = rated[i];
        for (j = i + 1; j < count && rated[j].rating > tmp.rating; j++)
            rated[j - 1] = rated[j];
        rated[j - 1] = tmp;
    }
    rc = 4;
    for (i = 0; i < count && rc != 0; i++) {
        if (verbose > 2)
            MME_LOG(5, "sync_ms_metadata", 2886, 3, "Trying MDS '%s' for media store %llu.", rated[i].mds->name ? rated[i].mds->name : "<no name>", ms->msid);
        rc = rated[i].mds->update(ms);
        if ((rc & 0x80) || rc == 5)
            return rc;
        if (rc)
            MME_LOG(2, "sync_ms_metadata", 2896, 0, "Error calling updateMediastoreMetaData for %s, msid:%llu.", rated[i].mds->name, ms->msid);
    }
    if (rc)
        MME_LOG(2, "sync_ms_metadata", 2902, 0, "No suitable metadata parser was found for msid = %llu.", ms->msid);
    return rc;
}
