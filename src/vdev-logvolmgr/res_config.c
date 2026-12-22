#include <stdlib.h>
#include <string.h>
#include "res_config.h"

int res_config_expand_newlines(char *text)
{
    int out = 0;
    int len = strlen(text);
    int i;

    for (i = 0; i < len; i++) {
        if (text[i] == '\n') {
            text[out] = '\r';
            out++;
            text[out] = '\n';
        }
        out++;
    }
    text[out] = '\0';
    return out;
}

void res_config_strip_returns(char *text)
{
    int out = 0;
    int len = strlen(text);
    int i;

    for (i = 0; i < len; i++) {
        if (text[i] != '\r') {
            text[out] = text[i];
            out++;
        }
    }
    text[out] = '\0';
}

int res_config_free_filedef(res_filedef_config_t *config)
{
    int i;

    for (i = 0; i < RES_DIGEST_MAX; i++) {
        if (config->digests[i] != NULL)
            free(config->digests[i]);
    }
    return 0;
}
