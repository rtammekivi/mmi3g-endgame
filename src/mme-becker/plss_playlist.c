#include "mmeint.h"

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
char *qdb_geterrmsg(void *hdl);
uint64_t qdb_rowchanges(void *hdl, void *res);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
uint64_t mmpl_get_time_now(void);
int convert_to_utf8(const char *in, char *out, unsigned short inlen, int outlen, const char *charset);

uint64_t plss_create_playlist(void **db, const char *name, uint64_t msid, int ownership)
{
    struct sql_arg args[4];
    struct sql_arg *a0;
    struct sql_arg *a1;
    struct sql_arg *a2;
    struct sql_arg *a3;

    a0 = &args[0];
    a0->idx = 1;
    a0->type = 1;
    a0->value = ownership;
    a0->len = 8;
    a0->data = &a0->value;
    a1 = &args[1];
    a1->idx = 2;
    a1->type = 1;
    a1->value = msid;
    a1->len = 8;
    a1->data = &a1->value;
    a2 = &args[2];
    a2->idx = 3;
    a2->type = 3;
    a2->len = strlen(name);
    a2->data = (void *)name;
    a3 = &args[3];
    a3->idx = 4;
    a3->type = 1;
    a3->value = mmpl_get_time_now();
    a3->len = 8;
    a3->data = &a3->value;
    if (sql_exec(db, 254, "INSERT INTO playlists(ownership, msid, name, date_modified) VALUES(?1, ?2, ?3, ?4);", args, 4, NULL) < 0)
        return 0;
    return qdb_last_insert_rowid(*db, NULL);
}

int plss_delete_playlist(void **db, uint64_t plid, int ownership)
{
    struct sql_arg args[2];
    struct sql_arg *a0;
    struct sql_arg *a1;
    int rc;

    a0 = &args[0];
    a0->idx = 1;
    a0->type = 1;
    a0->value = plid;
    a0->len = 8;
    a0->data = &a0->value;
    a1 = &args[1];
    a1->idx = 2;
    a1->type = 1;
    a1->value = ownership;
    a1->len = 8;
    a1->data = &a1->value;
    rc = sql_exec(db, 253, "DELETE   FROM playlists  WHERE plid=?1    AND ownership=?2;", args, 2, NULL);
    if (rc >= 0 && qdb_rowchanges(*db, NULL) != 1) {
        MME_LOG(2, "plss_delete_playlist", 426, 0, "plid %llu (owner %d) not deleted", plid, ownership);
        errno = ESRCH;
        rc = -1;
    }
    return rc;
}

int plss_setstatement_playlist(void **db, uint64_t plid, const char *statement, int ownership)
{
    struct sql_arg args[3];
    int rc;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = plid;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].value = ownership;
    args[1].len = 8;
    args[1].data = &args[1].value;
    args[2].idx = 3;
    args[2].type = 3;
    args[2].len = strlen(statement);
    args[2].data = (void *)statement;
    rc = sql_exec(db, 255, "UPDATE playlists    SET statement=?3  WHERE plid=?1    AND ownership=?2;", args, 3, NULL);
    if (rc >= 0 && qdb_rowchanges(*db, NULL) != 1) {
        MME_LOG(2, "plss_setstatement_playlist", 450, 0, "plid %llu (owner %d) statement not updated", plid, ownership);
        errno = ESRCH;
        rc = -1;
    }
    return rc;
}
