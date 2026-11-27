#include "cc.h"

int _setiomoutputattr(struct cc *cc, struct cc_output *o) __asm__("FUN_081b9b80");

int _setoutputattr(struct cc *cc, uint64_t outputid, struct cc_outputattr *attr)
{
    struct sql_arg arg;
    void *res;
    struct cc_output *o;
    char found;
    int rows;
    int i;

    found = 0;
    for (o = cc->outputlist; o; o = o->next) {
        if (outputid == 0 || o->id == outputid) {
            if (outputdevices_saveattr(&cc->db, cc->outputs, o->id, attr) == -1) {
                MME_LOG(2, "_setoutputattr", 5129, 0, "Could not save output attributes");
                return -1;
            }
            o->attr = *attr;
            if (_setiomoutputattr(cc, o) == -1) {
                MME_LOG(2, "_setoutputattr", 5134, 0, "Could not set iomedia attributes");
                return -1;
            }
            found = 1;
        }
    }
    if (!found) {
        if (outputid != 0) {
            if (outputdevices_saveattr(&cc->db, cc->outputs, outputid, attr) == -1) {
                MME_LOG(2, "_setoutputattr", 5147, 0, "Could not save output attributes");
                return -1;
            }
        } else {
            arg.idx = 1;
            arg.type = 1;
            arg.len = 8;
            arg.data = &cc->id;
            if (sql_exec(&cc->db, 0xb6, "SELECT outputdeviceid  FROM zoneoutputs WHERE zoneid=       (SELECT zoneid          FROM controlcontexts         WHERE ccid=?1);", &arg, 1, &res) == -1) {
                MME_LOG(2, "_setoutputattr", 5166, 0, "Could not get output devices connected to ccid %lld", cc->id);
                return -1;
            }
            rows = qdb_rows(res);
            for (i = 0; i < rows; i++) {
                if (outputdevices_saveattr(&cc->db, cc->outputs, *(uint64_t *)qdb_cell(res, i, 0), attr) == -1) {
                    MME_LOG(2, "_setoutputattr", 5174, 0, "Could not save output attributes");
                    qdb_freeresult(res);
                    return -1;
                }
            }
            qdb_freeresult(res);
        }
    }
    return 0;
}

struct iom_volume {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
};

int iom_set_volume(int graph, int iomid, struct iom_volume *vol);

int _setiomoutputattr(struct cc *cc, struct cc_output *o)
{
    struct iom_volume vol;

    if (o->type == 1) {
        vol.a = ((int *)&o->attr)[0];
        vol.d = ((int *)&o->attr)[3];
        vol.b = ((int *)&o->attr)[1];
        vol.c = ((int *)&o->attr)[2];
        if (iom_set_volume(cc->graph, o->iomid, &vol) == -1) {
            MME_LOG(2, "_setiomoutputattr", 5198, 0, "Could not set audio attrs. errno=%d mmeid=%lld, iomid=%d", errno, o->id, o->iomid);
            return -1;
        }
        ntfy_add_event(cc->id, 1, 8, o, 8);
    } else {
        MME_LOG(1, "_setiomoutputattr", 5205, 0, "Output device type %d not supported", o->type);
        return -1;
    }
    return 0;
}
