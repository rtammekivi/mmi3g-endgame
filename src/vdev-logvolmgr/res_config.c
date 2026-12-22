#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_config.h"
#include "tool.h"

extern const char *res_config_nfm_items[] __asm__("d_0806c724");

static int loader_config_nfm_item(const char *item)
{
    unsigned int i;

    if (item == NULL)
        return -1;
    for (i = 0; i < 4; i++) {
        if (strcmp(item, res_config_nfm_items[i]) == 0)
            return i;
    }
    return -1;
}

static void loader_config_nfm_parseline(res_config_nfm_t *config, const char *line)
{
    char *copy;
    char *args[5];
    int i;

    if (config == NULL)
        return;
    if (line == NULL)
        return;
    copy = malloc(strlen(line) + 2);
    if (copy != NULL)
        strcpy(copy, line);
    if (config->lines == 0) {
        strcpy(config->type, copy);
    } else if (config->lines == 1) {
        strcpy(config->name, copy);
    } else if (config->lines != 1 && copy != NULL) {
        lvm_strip(copy);
        args[0] = strtok(copy, "=#");
        for (i = 1; i < 5; i++)
            args[i] = strtok(NULL, "=#");
        if (args[0] != NULL && args[1] != NULL) {
            LVM_TRACE(LVM_LOG_DEBUG, 87, "ldr_confignfm: item %s, arg %s\n", args[0], args[1]);
            switch (loader_config_nfm_item(args[0])) {
            case 0:
                strncpy(config->format, args[1], 0xfe);
                break;
            case 1:
                strncpy(config->pkgpath, args[1], 0xfe);
                lvm_strip_newlines(config->pkgpath);
                break;
            case 2:
                strncpy(config->version, args[1], 0xfe);
                break;
            case 3:
                strncpy(config->userflags, args[1], 0xfe);
                break;
            }
        }
    }
    if (copy != NULL)
        free(copy);
}

int loader_config_nfm_read(const char *path, res_config_nfm_t *config)
{
    int ret = 0;
    char *line;
    FILE *fp;

    if (config == NULL || path == NULL)
        return -12;
    memset(config, 0, sizeof(*config));
    line = calloc(0x100, 1);
    config->lines = 0;
    if (line != NULL) {
        fp = fopen(path, "rt");
        if (fp != NULL) {
            while (!feof(fp)) {
                config->lines++;
                if (tool_assisted_fgets(line, 0xff, fp) != NULL) {
                    loader_config_nfm_parseline(config, line);
                } else {
                    if (!feof(fp)) {
                        LVM_TRACE(LVM_LOG_ERROR, 166, "Could not read line from configuration file %s\n", path);
                        config->format[0] = '\0';
                        ret = -1;
                        break;
                    }
                }
            }
            fclose(fp);
        } else {
            printf("error opening configuration file [%s], errno = %d\n", path, errno);
        }
        free(line);
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 188, "Unable to allocate memory for config reading\n");
    }
    if (ret != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 193, "IO Error while reading the configuration file\n");
        return -18;
    }
    if (lvm_has_parent_ref(config->pkgpath))
        return -10;
    if (config->version[0] == '\0' || config->pkgpath[0] == '\0' || config->name[0] == '\0' ||
        config->format[0] == '\0') {
        printf("Insufficient configuration data found\n");
        return -12;
    }
    return 0;
}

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
