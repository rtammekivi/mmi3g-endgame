#include "trk.h"

int trkmngr_do_job(void **db, struct trk_req *r) __asm__("FUN_081a7960");

int trkmngr_do_job(void **db, struct trk_req *r)
{
    struct sql_arg args[10];
    char *err;
    int rc;

    switch ((unsigned)r->type) {
    case 3:
        memset(args, 0, sizeof args);
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = r->arg;
        args[0].len = 8;
        args[0].data = &args[0].value;
        {
            struct sql_arg *a = &args[1];

            a->idx = 2;
            a->type = 1;
            a->value = r->sid;
            a->len = 8;
            a->data = &a->value;
        }
        rc = sql_exec(db, 129, "UPDATE trksessions    SET repeat=?1  WHERE trksessionid=?2;", args, 2, NULL);
        if (rc != -1)
            return rc;
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "trkmngr_do_job", 555, 0, "Error updating trksession %llu to set repeat %llu (qdb error: %s)", r->sid, r->arg, err ? err : (char *)0x08216340);
        return -1;
    case 2:
        memset(args, 0, sizeof args);
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = r->arg;
        args[0].len = 8;
        args[0].data = &args[0].value;
        {
            struct sql_arg *a = &args[1];

            a->idx = 2;
            a->type = 1;
            a->value = r->sid;
            a->len = 8;
            a->data = &a->value;
        }
        rc = sql_exec(db, 128, "UPDATE trksessions   SET random=?1 WHERE trksessionid=?2;", args, 2, NULL);
        if (rc != -1)
            return rc;
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "trkmngr_do_job", 571, 0, "Error updating trksession %llu to set random %llu (qdb error: %s)", r->sid, r->arg, err ? err : (char *)0x08216340);
        return -1;
    case 4:
        memset(args, 0, sizeof args);
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = r->arg;
        args[0].len = 8;
        args[0].data = &args[0].value;
        {
            struct sql_arg *a = &args[1];

            a->idx = 2;
            a->type = 1;
            a->value = r->sid;
            a->len = 8;
            a->data = &a->value;
        }
        rc = sql_exec(db, 146, "UPDATE trksessions    SET track_offset=?1  WHERE trksessionid=?2;", args, 2, NULL);
        if (rc != -1)
            return rc;
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "trkmngr_do_job", 588, 0, "Error updating trksession %llu to set track_offset %llu (qdb error: %s)", r->sid, r->arg, err ? err : (char *)0x08216340);
        return -1;
    default:
        MME_LOG(1, "trkmngr_do_job", 593, 0, "Unknown job! %d", r->type);
        errno = EINVAL;
        rc = -1;
        break;
    }
    return rc;
}
