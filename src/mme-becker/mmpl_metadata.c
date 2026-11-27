#include "mmeint.h"

uint64_t qdb_rowchanges(void *hdl, void *res);
uint64_t mmpl_lib_lookupField(void **db, int field, const char *value);

struct mmpl_metadata {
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

#define SQL_STR(p, i, s) do { if ((s) != NULL) { (p)->idx = (i); (p)->type = 3; (p)->len = strlen(s); (p)->data = (s); } else { (p)->idx = (i); (p)->type = 6; (p)->len = 0; (p)->data = NULL; } } while (0)

int mmpl_metadata_set(void **db, uint64_t fid, struct mmpl_metadata *md)
{
    struct sql_arg args[10];
    uint64_t artist;
    uint64_t composer;
    uint64_t album;
    uint64_t genre;
    char *description;
    struct mmpl_metadata *m;
    int rc;

    m = md;
    artist = mmpl_lib_lookupField(db, 0, md->artist);
    composer = mmpl_lib_lookupField(db, 3, md->composer);
    album = mmpl_lib_lookupField(db, 1, md->album);
    genre = mmpl_lib_lookupField(db, 2, md->genre);
    description = md->description;
    if (description == NULL)
        description = (char *)0x0820ae34;
    SQL_STR(&args[0], 1, m->title);
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &artist;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].len = 8;
    args[2].data = &composer;
    args[3].idx = 4;
    args[3].type = 1;
    args[3].len = 8;
    args[3].data = &album;
    args[4].idx = 5;
    args[4].type = 1;
    args[4].len = 8;
    args[4].data = &genre;
    args[5].idx = 6;
    args[5].type = 3;
    args[5].len = strlen(description);
    args[5].data = description;
    args[6].idx = 7;
    args[6].type = 1;
    args[6].value = md->year;
    args[6].len = 8;
    args[6].data = &args[6].value;
    args[7].idx = 8;
    args[7].type = 1;
    args[7].value = md->tracknum;
    args[7].len = 8;
    args[7].data = &args[7].value;
    args[8].idx = 9;
    args[8].type = 1;
    args[8].value = md->discnum;
    args[8].len = 8;
    args[8].data = &args[8].value;
    args[9].idx = 10;
    args[9].type = 1;
    args[9].len = 8;
    args[9].data = &fid;
    rc = sql_exec(db, 116, "UPDATE library   SET title=?1,       accurate=1,       artist_id=?2,       composer_id=?3,       album_id=?4,       genre_id=?5,       description=?6,       year=?7,       tracknum=?8,       discnum=?9 WHERE fid=?10", args, 10, NULL);
    if (rc == -1)
        return rc;
    if (qdb_rowchanges(*db, 0) == 0) {
        MME_LOG(2, "mmpl_metadata_set", 4210, 0, "fid (%llu) not found in DB", fid);
        errno = EINVAL;
        return -1;
    }
    return 0;
}
