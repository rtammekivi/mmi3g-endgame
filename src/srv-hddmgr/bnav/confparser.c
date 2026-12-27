#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "hddmgr.h"
#include "confparser.h"

const char eideDefaultPath[] = "/dev/hd0";
const char hddMgrDefaultPath[] = "/dev/hddmgr";
const char persistencyDefaultPath[] = "";
const char confProgramName[] = "srv-hddmgr";
const char optEideDriverPath[] = "eide_driver_path";
const char optHddmgrMountpoint[] = "hddmgr_mountpoint";

hddmgr_cfg_t hddMgrCfg = {
    .eidePath = (char *)eideDefaultPath,
    .path = (char *)hddMgrDefaultPath,
    .persistencyPath = (char *)persistencyDefaultPath,
    .eepromPath = (char *)persistencyDefaultPath,
    .maxTemp = 85,
    .minTemp = -20,
    .marginTemp = 3,
    .tempDetachDelay = 10,
    .tempGradDetachDelay = 15,
    .tempPollInterval = 3,
    .tempGradThreshold = 2,
    .tempGradFactor = 4,
    .spinSamples = 128,
    .slope1Height = 20000,
    .slope1Temp = 1000,
    .slope1Den = 1,
    .slope2Den = 1,
    .maxHeight = 3100,
    .minHeight = -300,
    .marginHeight = 150,
    .heightDetachDelay = 35,
    .heightLoadTimeout = 17,
    .idleInitDelay = 75,
    .idleDelay = 52,
    .activeDelay = 55,
    .flags = 1,
    .diagPollInterval = 900,
    .diagDetachDelay = 25,
    .advErrDetached = EIO,
    .defErrDetached = EIO,
    .defErrSuspended = EAGAIN,
    .checkPriority = -1,
    .partitionsTimeout = 2,
};

conf_entry_t entries[] = {
    { CONF_STRING, 0, 0, 4, &hddMgrCfg.eidePath, optEideDriverPath },
    { CONF_STRING, 0, 0, 4, &hddMgrCfg.path, optHddmgrMountpoint },
    { 0 },
};

enum { LINE_START, LINE_COMMENT, LINE_SEARCH, LINE_SKIP };

char *readLine(char *buf, unsigned size, FILE *fp)
{
    char *ret = NULL;
    char *p;
    char *line;
    char *q;
    unsigned state;
    unsigned len;
    int n;
    int done = 0;

    if (buf == NULL || fp == NULL)
        return NULL;
    if (size < 2)
        return NULL;
    *buf = 0;
    p = buf;
    line = buf;
    state = LINE_START;
    len = 0;
    do {
        switch (state) {
        case LINE_START:
        case LINE_COMMENT:
            if (len < size) {
                p = fgets(line, size - len, fp);
                if (p == NULL) {
                    ret = len != 0 ? buf : NULL;
                    done++;
                } else {
                    state = state == LINE_COMMENT ? LINE_SKIP : LINE_SEARCH;
                }
            }
            break;
        case LINE_SEARCH:
            q = strstr(p, "/*");
            if (q == NULL) {
                ret = buf;
                done++;
            } else {
                len += q - p;
                line = q;
                p = q + 2;
                *q = 0;
                state = LINE_SKIP;
            }
            break;
        case LINE_SKIP:
            q = strstr(p, "*/");
            if (q == NULL) {
                p = line;
                *line = 0;
                state = LINE_COMMENT;
            } else {
                q += 2;
                state = LINE_SEARCH;
                n = strlen(q);
                memmove(line, q, n);
                line[n] = 0;
                p = line;
            }
            break;
        default:
            state = LINE_START;
            break;
        }
    } while (!done);
    return ret;
}

int parseFile(const char *path)
{
    char line[256];
    char count;
    int index = 0;
    FILE *fp;
    char *p;
    char *value;
    char *arg;
    int len;
    int found = 0;
    int i;

    if (path == NULL)
        return -1;
    fp = fopen(path, "r");
    if (fp == NULL)
        return errno;
    while (readLine(line, sizeof(line), fp) != NULL) {
        p = strtok(strlwr(line), " \t");
        if (p == NULL || *p++ != '[')
            continue;
        if (*p == 0)
            p = strtok(NULL, " \t");
        if (p == NULL)
            continue;
        len = strlen(confProgramName);
        if (strncmp(p, confProgramName, len) != 0)
            continue;
        if (p[len] == ']') {
            found = 1;
            break;
        }
        p = strtok(NULL, " \t");
        if (p != NULL && *p == ']') {
            found = 1;
            break;
        }
    }
    if (!found)
        return -1;
    count = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        p = strtok(line, "=");
        if (p == NULL)
            continue;
        if (*p == '[')
            break;
        value = strtok(NULL, ";");
        p = strtok(strlwr(p), " []\t\r");
        arg = strtok(NULL, " []");
        if (arg != NULL)
            index = strtol(arg, NULL, 10);
        if (p == NULL)
            continue;
        for (i = 0; entries[i].type != 0; i++) {
            if (strcmp(p, entries[i].name) == 0) {
                switch (entries[i].type) {
                case CONF_STRING:
                    if (index > entries[i].max)
                        break;
                    value = strtok(value, " \t\r\n");
                    if (value == NULL)
                        value = "";
                    arg = strdup(value);
                    if (arg != NULL)
                        *(char **)((char *)entries[i].addr + index * entries[i].stride) = arg;
                    break;
                }
                count++;
                break;
            }
        }
    }
    fclose(fp);
    return count == 0 ? -1 : 0;
}

int hddMgrConfigure(int argc, char **argv)
{
    char file[128] = "";
    int errors = 0;
    int ret = 0;
    int result = 0;
    int level;
    int opt;

    while ((opt = getopt(argc, argv, "c:v:s:e:p")) != -1) {
        switch (opt) {
        case 'c':
            ret++;
            memset(file, 0, sizeof(file));
            strncpy(file, optarg, sizeof(file));
            break;
        case 's':
            level = strtoul(optarg, NULL, 0);
            if (level < 8) {
                hddMgrVerbosity = level & 7;
            } else {
                hddMgrLogError(0, "Slog severity out of range 0...7");
                errors++;
            }
            break;
        case 'e':
            hddMgrEnable = strtoul(optarg, NULL, 0) != 0;
            break;
        case 'v':
            level = strtoul(optarg, NULL, 0);
            if (level < 8) {
                hddMgrTraceLevel = level & 7;
            } else {
                hddMgrLogError(0, "Verbosity level out of range 0...7");
                errors++;
            }
            break;
        case '?':
            hddMgrLogError(0, "Unknown command line option.");
            errors++;
            break;
        }
    }
    if (ret == 0) {
        hddMgrLogError(0, "No configuration file specified. Defaults loaded.");
    } else {
        ret = parseFile(file);
        if (ret != 0)
            hddMgrLogError(0, "Error parsing configuration file.");
    }
    if (errors != 0)
        result = 1;
    if (ret != 0)
        result |= 2;
    return result;
}
