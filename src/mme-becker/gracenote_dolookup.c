#include "mmeint.h"

void *gnedb_get_handle(int id);
int gnllu_local_lookup(void *hdl, const char *toc, int a, int flags, int *matches);
int gnllu_get_album_match_index(void *hdl, char *exact, int *index);
int gnllu_convert_album_data(void *hdl, int index, void *data, int flags);
int gnllu_get_match_count(void *hdl, int *count);
const char *gnerr_get_error_message(int err);

int gracenote_dolookup(const char *toc, void *data)
{
    char exact;
    int matches;
    int index;
    int count;
    int rc;

    matches = 0;
    index = 0;
    exact = 0;
    rc = gnllu_local_lookup(gnedb_get_handle(0x401001), toc, 0, 17, &matches);
    if (matches == 0 || rc != 0) {
        if ((matches == 0 && rc == 0) || rc == 0x90020002)
            goto none;
        if (verbose > 0)
            mme_log(3, "gracenote_dolookup", 363, 1, "Unable to lookup album in Gracenote database, %s", gnerr_get_error_message(rc));
        return -1;
    }
    index = 0;
    if (matches == 2 || matches == 3) {
        gnllu_get_album_match_index(gnedb_get_handle(0x401001), &exact, &index);
        if (exact)
            matches = 1;
    }
    if (matches == 1) {
        rc = gnllu_convert_album_data(gnedb_get_handle(0x401001), index, data, 0);
        if (rc == 0)
            goto ok;
        if (verbose > 0)
            mme_log(3, "gracenote_dolookup", 384, 1, "Unable to retrive/convert Gracenote data, %s", gnerr_get_error_message(rc));
        return -1;
    }
    if (matches == 2 || matches == 3) {
        rc = gnllu_get_match_count(gnedb_get_handle(0x401001), &count);
        if (rc != 0) {
            if (verbose > 0)
                mme_log(3, "gracenote_dolookup", 398, 1, "Unable to get Gracenote match count, %s", gnerr_get_error_message(rc));
            return -1;
        }
        if (count == 0)
            goto none;
        index = 0;
        rc = gnllu_convert_album_data(gnedb_get_handle(0x401001), index, data, 0);
        if (rc == 0)
            goto ok;
        if (verbose > 0)
            mme_log(3, "gracenote_dolookup", 414, 1, "Unable to retrive/convert Gracenote data, %s", gnerr_get_error_message(rc));
        return -1;
    }
    goto none;
ok:
    return 1;
none:
    return 0;
}
