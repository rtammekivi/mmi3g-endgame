#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "hddmgr.h"
#include "confparser.h"

enum { LINE_START, LINE_COMMENT, LINE_SEARCH, LINE_SKIP };

char *confReadLine(char *buf, unsigned size, FILE *fp)
{
    int done = 0;
    unsigned state;
    unsigned len;
    unsigned n;
    char *line;
    char *start;
    char *p;

    if (buf == NULL || fp == NULL)
        return NULL;
    if (size < 8)
        return NULL;
    *buf = 0;
    line = buf;
    state = LINE_START;
    start = NULL;
    len = 0;
    do {
        switch (state) {
        case LINE_START:
        case LINE_COMMENT:
            if (len < size) {
                line = fgets(line, size - len, fp);
                if (line == NULL)
                    done++;
                else
                    state = state == LINE_COMMENT ? LINE_SKIP : LINE_SEARCH;
            }
            break;
        case LINE_SEARCH:
            p = strstr(line, "/*");
            if (p == NULL) {
                done++;
                len += strlen(line);
            } else {
                len += p - line;
                start = p + 2;
                line = p;
                *p = 0;
                state = LINE_SKIP;
            }
            break;
        case LINE_SKIP:
            if (start != NULL && (n = strlen(start)) != 0) {
                p = strstr(start, "*/");
                if (p == NULL) {
                    start = line;
                    state = LINE_COMMENT;
                } else {
                    len += n;
                    memmove(line, p + 2, n);
                    line[n] = 0;
                    start = NULL;
                    if (line[n - 1] == '\n')
                        done++;
                    else
                        state = LINE_SEARCH;
                }
            } else {
                start = line;
                state = LINE_COMMENT;
            }
            break;
        default:
            state = LINE_START;
            break;
        }
    } while (!done);
    if (len == 0)
        return NULL;
    buf[len] = 0;
    return buf;
}

unsigned confParseFlags(char *str)
{
    const char *names[5];
    unsigned flags = 0;

    memcpy(names, confFlagNames, sizeof(names));
    str = strtok(strlwr(str), " -,\t\r\n");
    while (str != NULL) {
        if (strncmp(str, names[0], strlen(names[0])) == 0)
            flags |= 1;
        if (strncmp(str, names[1], strlen(names[1])) == 0)
            flags |= 0x40;
        if (strncmp(str, names[2], strlen(names[2])) == 0)
            flags |= 2;
        if (strncmp(str, names[3], strlen(names[3])) == 0)
            flags |= 0x10;
        if (strncmp(str, names[4], strlen(names[4])) == 0)
            flags |= 0x20;
        str = strtok(NULL, " -,\t\r\n");
    }
    return flags;
}

int confParseAccess(char *str)
{
    const char *names[5];
    int access = 0;
    int found = 0;

    memcpy(names, confAccessNames, sizeof(names));
    str = strtok(str, " -,\t\r\n");
    while (str != NULL) {
        if (strncmp(str, names[0], strlen(names[0])) == 0) {
            access &= ~3;
            access |= 1;
            found++;
        } else if (strncmp(str, names[1], strlen(names[1])) == 0) {
            access &= ~3;
            access |= 2;
            found++;
        } else if (strncmp(str, names[2], strlen(names[2])) == 0) {
            access &= ~3;
            found++;
        }
        if (strncmp(str, names[3], strlen(names[3])) == 0) {
            access |= 4;
            found++;
        }
        if (strncmp(str, names[4], strlen(names[4])) == 0) {
            access |= 8;
            found++;
        }
        str = strtok(NULL, " -,\t\r\n");
    }
    if (found == 0)
        access = -1;
    return access;
}

int confParseRequest(char *str)
{
    int request = -1;
    char *p;

    p = strtok(strlwr(str), " -,\t\r\n");
    while (p != NULL) {
        if (strncmp(p, persistencyRequestNames[0], strlen(persistencyRequestNames[0])) == 0)
            request = 0;
        if (strncmp(p, persistencyRequestNames[1], strlen(persistencyRequestNames[1])) == 0)
            request = 1;
        p = strtok(NULL, " -,\t\r\n");
    }
    return request;
}

int confSplitArgs(char *str, char **argv, int max)
{
    int argc = 0;
    char *p;
    if (str != NULL && argv != NULL) {
        if (max != 0 && *str != 0) {
            p = strtok(str, " ");
            while (p != NULL && argc < max) {
                argv[argc] = p;
                argc++;
                p = strtok(NULL, " ");
            }
            if (p == NULL && argc != 0)
                return argc;
            return -1;
        }
    }
    return -1;
}

int confParseMount(const char *str)
{
    char delim[] = " ;\n";
    char errParam[] = "Confparser: %s option should have parameters in { } quates ";
    char errSub[] = "Confparser: quated substring parsing error ";
    struct hddmgr_part part;
    int errors = 0;
    char *checkStr = NULL;
    char *mountStr = NULL;
    char *copy;
    char *p;
    char *quoted;
    int i;

    if (str == NULL)
        return EINVAL;
    if (*str == 0)
        return EINVAL;
    if ((copy = strdup(str)) == NULL)
        return EINVAL;
    memset(&part, 0, sizeof(part));
    p = strtok(copy, delim);
    while (p != NULL && errors == 0) {
        if (*p == '-') {
            p++;
            if (*p != 0) {
                i = 0;
                switch (*p) {
                case 'M':
                    i = 1;
                case 'C':
                    p++;
                    quoted = strtok(NULL, "{}");
                    p = strtok(NULL, delim);
                    if (quoted == NULL) {
                        hddMgrLogError(0, errParam, i ? "-M" : "-C");
                        errors++;
                    } else if (i) {
                        mountStr = quoted;
                        part.options |= 8;
                    } else {
                        checkStr = quoted;
                        part.options |= 4;
                    }
                    break;
                case 'Z':
                    p++;
                    part.options |= 1;
                    break;
                case 'F':
                    p++;
                    part.options |= 2;
                    break;
                case 'r':
                    p++;
                    part.mflags |= 1;
                    break;
                case 'w':
                    p++;
                    part.mflags &= ~1;
                    break;
                case 'u':
                    p++;
                    part.mflags |= 0x2000;
                    break;
                case 'o':
                    p = strtok(NULL, " ");
                    if (p == NULL) {
                        hddMgrLogError(0, "Confparser: -o option should contain data ");
                        errors++;
                    } else {
                        if (*p != 0) {
                            part.data = strdup(p);
                            part.datalen = -1;
                        } else {
                            p = strtok(NULL, " ");
                            if (p != NULL) {
                                part.data = strdup(p);
                                part.datalen = -1;
                            }
                        }
                        p += strlen(p);
                    }
                    break;
                case 't':
                    p++;
                    part.mflags &= 0x7fffffff;
                    if (*p != 0) {
                        part.type = strdup(p);
                    } else {
                        p = strtok(NULL, delim);
                        if (p != NULL)
                            part.type = strdup(p);
                    }
                    p += strlen(p);
                    break;
                case 'T':
                    part.mflags = 0x80000000;
                    p++;
                    if (*p != 0) {
                        part.type = strdup(p);
                    } else {
                        p = strtok(NULL, delim);
                        if (p != NULL)
                            part.type = strdup(p);
                    }
                    p += strlen(p);
                    break;
                default:
                    p++;
                    break;
                }
            }
        } else {
            if (*p != 0) {
                if (part.name == NULL)
                    part.name = strdup(p);
                else if (part.dir == NULL)
                    part.dir = strdup(p);
            }
            p = strtok(NULL, delim);
        }
    }
    if (part.dir == NULL && part.mflags < 0) {
        char *tmp = part.name;
        part.name = part.dir;
        part.dir = tmp;
    }
    if (part.options & 8) {
        i = confSplitArgs(mountStr, part.mountArgv, 3);
        if (i == -1)
            hddMgrLogError(0, errSub);
        part.mountArgc = i < 0 ? 0 : i;
        for (i = 0; i < part.mountArgc; i++)
            part.mountArgv[i] = strdup(part.mountArgv[i]);
        part.mountPath = part.mountArgv[0];
        part.mountArgv[0] = strrchr(part.mountPath, '/');
        if (part.mountArgv[0] != NULL)
            part.mountArgv[0] = strdup(part.mountArgv[0] + 1);
        else
            part.mountArgv[0] = strdup(part.mountPath);
    }
    if (part.options & 4) {
        i = confSplitArgs(checkStr, part.checkArgv, 3);
        if (i == -1)
            hddMgrLogError(0, errSub);
        part.checkArgc = i < 0 ? 0 : i;
        for (i = 0; i < part.checkArgc; i++)
            part.checkArgv[i] = strdup(part.checkArgv[i]);
        part.checkPath = part.checkArgv[0];
        part.checkArgv[0] = strrchr(part.checkPath, '/');
        if (part.checkArgv[0] != NULL)
            part.checkArgv[0] = strdup(part.checkArgv[0] + 1);
        else
            part.checkArgv[0] = strdup(part.checkPath);
    }
    free(copy);
    if (errors != 0)
        return EINVAL;
    return hddMgrAddPartition(&part);
}

const char *confRequestName(int request)
{
    switch (request) {
    default:
        return "UNKNOWN";
    case 0:
        return persistencyRequestNames[0];
    case 1:
        return persistencyRequestNames[1];
    }
}

int confParseState(char *str)
{
    int state = 0;
    char *p;

    p = strtok(strupr(str), " -,\t\r\n");
    if (p != NULL)
        state = hddMgrFsmStateFromName(p);
    return state;
}

int confParseFile(const char *path, const conf_entry_t *table)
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
    int v;

    if (path == NULL || table == NULL)
        return -1;
    fp = fopen(path, "r");
    if (fp == NULL)
        return errno;
    while ((value = confReadLine(line, sizeof(line), fp)) != NULL) {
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
    while ((value = confReadLine(line, sizeof(line), fp)) != NULL) {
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
        for (i = 0; table[i].type != 0; i++) {
            if (strcmp(p, table[i].name) != 0)
                continue;
            switch (table[i].type) {
            case CONF_INTEGER:
                if (index > table[i].max)
                    break;
                value = strtok(value, "= \t\r\n;");
                if (value == NULL)
                    break;
                if (table[i].size == 4) {
                    v = strtol(value, NULL, 10);
                    *(int *)((char *)table[i].addr + index * table[i].stride) = v;
                } else if (table[i].size == 1) {
                    v = strtol(value, NULL, 10);
                    *((char *)table[i].addr + index * table[i].stride) = v;
                }
                break;
            case CONF_STRING:
                if (index > table[i].max)
                    break;
                value = strtok(value, " \t\r\n");
                if (value == NULL)
                    value = "";
                arg = strdup(value);
                if (arg != NULL)
                    *(char **)((char *)table[i].addr + index * table[i].stride) = arg;
                break;
            case CONF_FLAGS:
                if (index > table[i].max)
                    break;
                if (value == NULL)
                    break;
                v = confParseFlags(value);
                if (table[i].size == 4)
                    *(int *)((char *)table[i].addr + index * table[i].stride) = v;
                break;
            case CONF_PROCESS:
                if (index > table[i].max)
                    break;
                if (value == NULL)
                    break;
                arg = strtok(value, " ,\t\r\n");
                value = strtok(NULL, ";\n");
                v = 0;
                if (arg != NULL)
                    v = confParseAccess(value);
                hddMgrAddProc(arg, v);
                break;
            case CONF_PATH:
                if (index > table[i].max)
                    break;
                value = strtok(value, " ,;\t\r\n");
                while (value != NULL) {
                    hddMgrAddPath(value);
                    value = strtok(NULL, " ,;\t\r\n");
                }
                break;
            case CONF_PREFIX:
                if (index > table[i].max)
                    break;
                if (value == NULL)
                    break;
                arg = strtok(value, " ,\t\r\n");
                value = strtok(NULL, ";\n");
                v = 0;
                if (arg != NULL)
                    v = confParseAccess(value);
                hddMgrAddPrefix(arg, v);
                break;
            case CONF_REQUEST:
                if (index > table[i].max)
                    break;
                if (value == NULL)
                    break;
                v = confParseRequest(value);
                if (table[i].size == 4)
                    *(int *)((char *)table[i].addr + index * table[i].stride) = v;
                break;
            case CONF_MOUNT:
                if (index > table[i].max)
                    break;
                if (value == NULL)
                    break;
                arg = strtok(value, ";\n");
                if (arg != NULL)
                    confParseMount(arg);
                break;
            case CONF_STATE:
                if (index > table[i].max)
                    break;
                if (value == NULL)
                    break;
                v = confParseState(value);
                if (table[i].size == 4)
                    *(int *)((char *)table[i].addr + index * table[i].stride) = v;
                break;
            }
            count++;
            break;
        }
    }
    fclose(fp);
    return count == 0 ? -1 : 0;
}

int persistencyStore(const char *path, const hddmgr_persistency_t *data)
{
    char buf[128];
    int fd;
    int len;
    int total;
    int written;
    int n;

    if (path == NULL || data == NULL)
        return EINVAL;
    fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (fd == -1)
        return errno;
    total = snprintf(buf, sizeof(buf), "  [ %s  ] \n", confProgramName);
    written = write(fd, buf, total);
    if (written == -1) {
        close(fd);
        return errno;
    }
    len = snprintf(buf, sizeof(buf), "\n%s = %s;", "persistency_request", confRequestName(data->request));
    total += len;
    n = write(fd, buf, len);
    written += n;
    if (n == -1) {
        close(fd);
        return errno;
    }
    len = snprintf(buf, sizeof(buf), "\n%s = %u;", "persistency_timestamp", data->timestamp);
    total += len;
    n = write(fd, buf, len);
    written += n;
    if (n == -1) {
        close(fd);
        return errno;
    }
    len = snprintf(buf, sizeof(buf), "\n%s = %d;", "persistency_height", data->height);
    total += len;
    n = write(fd, buf, len);
    written += n;
    if (n == -1) {
        close(fd);
        return errno;
    }
    len = snprintf(buf, sizeof(buf), "\n%s = %d;", "persistency_temperature", data->temperature);
    total += len;
    n = write(fd, buf, len);
    written += n;
    if (n == -1) {
        close(fd);
        return errno;
    }
    len = snprintf(buf, sizeof(buf), "\n%s = %s;", "persistency_debug_mode", hddMgrFsmStateName(data->debugMode));
    total += len;
    n = write(fd, buf, len);
    written += n;
    if (n == -1) {
        close(fd);
        return errno;
    }
    len = snprintf(buf, sizeof(buf), "\n  [ end ] \n");
    total += len;
    n = write(fd, buf, len);
    written += n;
    if (n == -1) {
        close(fd);
        return errno;
    }
    if (written < total)
        n = -1;
    if (close(fd) == -1)
        return errno;
    if (written < total)
        return EIO;
    return EOK;
}

int hddMgrConfigure(int argc, char **argv)
{
    char fmt[] = "Error parsing %s file.";
    char file[128] = "";
    int errors = 0;
    int ret = 0;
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
        case 'p':
            hddMgrDaemon = 0;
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
        ret = confParseFile(file, confEntries);
        if (ret != 0)
            hddMgrLogError(0, fmt, "configuration");
    }
    if (confParseFile(hddMgrCfg.persistencyPath, persistencyEntries) != 0)
        hddMgrLogError(0, fmt, "persistency");
    opt = errors != 0;
    if (ret != 0)
        opt |= 2;
    return opt;
}

int eepromRead(unsigned *value)
{
    unsigned data;
    int ret = EOK;
    int fd;

    if (hddMgrCfg.eepromPath == NULL || *hddMgrCfg.eepromPath == 0) {
        ret = EINVAL;
    } else {
        fd = open(hddMgrCfg.eepromPath, O_RDONLY);
        if (fd == -1) {
            ret = errno;
        } else {
            data = 0;
            if ((ret = read(fd, &data, 1)) > 0) {
                if (hddMgrCfg.eepromFfAsZero && data == 0xff)
                    data = 0;
                if (value != NULL)
                    *value = data & 0xff;
                ret = EOK;
            } else {
                ret = errno;
            }
            close(fd);
        }
    }
    return ret;
}

int eepromWrite(unsigned value)
{
    unsigned data;
    int ret;
    int fd;

    if (hddMgrCfg.eepromPath == NULL || *hddMgrCfg.eepromPath == 0) {
        ret = EINVAL;
    } else {
        fd = open(hddMgrCfg.eepromPath, O_WRONLY | O_CREAT, 0666);
        if (fd == -1) {
            ret = errno;
        } else {
            data = value;
            data = hddMgrCfg.eepromFfAsZero ? value & 0x7f : value & 0xff;
            ret = write(fd, &data, 1);
            ret = ret > 0 ? EOK : errno;
            close(fd);
        }
    }
    return ret;
}
