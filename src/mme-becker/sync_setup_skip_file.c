#include "sync.h"
#include <regex.h>

extern regex_t *sync_skip_regex __asm__("d_0822bcec");

int sync_setup_skip_file(const char *pattern)
{
    char buf[512];
    int rc;

    sync_skip_regex = malloc(sizeof *sync_skip_regex);
    if (sync_skip_regex == NULL) {
        MME_LOG(2, "sync_setup_skip_file", 2915, 0, "Malloc failure, %s", strerror(errno));
        return -1;
    }
    rc = regcomp(sync_skip_regex, pattern, REG_EXTENDED | REG_NOSUB);
    if (rc != 0) {
        regerror(rc, sync_skip_regex, buf, sizeof buf);
        MME_LOG(2, "sync_setup_skip_file", 2922, 0, "Regex error %s", buf);
        free(sync_skip_regex);
        sync_skip_regex = NULL;
        return -1;
    }
    return 0;
}
