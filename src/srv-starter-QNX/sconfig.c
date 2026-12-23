#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/slog.h>
#include "srv-starter.h"

#define INTERFACE_COUNT_MAX 64
#define ENVIRONM_COUNT_MAX 64
#define PROCESS_COUNT_MAX 64
#define PACKAGE_COUNT_MAX 64
#define ACTION_INVALID 4
#define START_PARAM_INVALID 8
#define TERMINATE_INVALID 6
#define SHUTDOWN_INVALID 3
#define REQUEST_INVALID 4

typedef struct {
    char *text;
    char *next;
} tag_t;

typedef struct {
    const char *name;
    int action;
} action_name;

static const action_name startParamNames[] = {
    { "BACKGROUND", 0 },      { "BACKGROUND_SILENCE", 1 }, { "FOREGROUND", 2 },      { "FOREGROUND_SILENCE", 3 },
    { "DAEMON", 4 },          { "DAEMON_SILENCE", 5 },     { "DETACHED_DAEMON", 6 }, { "DETACHED_DAEMON_SILENCE", 7 }
};
static const action_name terminateNames[] = { { "IGNORE_ALL", 0 },       { "KEEP_INTERFACE", 1 }, { "RESTART_NO_ERROR", 2 },
                                              { "RESTART_ON_ERROR", 3 }, { "RESTART_ALWAYS", 4 }, { "SHUTDOWN_SYSTEM", 5 } };
static const action_name shutdownNames[] = { { "IGNORE", 0 }, { "SIGTERM", 1 }, { "SIGKILL", 2 } };
static const unsigned noInterfaces[] = { -1 };
static const unsigned noEnvironments[] = { -1 };
static const action_name requestNames[] = { { "RUN", 2 }, { "STOP", 3 } };
static const action_name actionNames[] = {
    { "NO_ACTION", 0 }, { "CHANGE_WORKING_DIR", 1 }, { "REDIRECT_STDIO", 2 }, { "GOTO_BACKGROUND", 3 }
};
static const unsigned noProcesses[] = { -1 };
static const unsigned noPackages[] = { -1 };

static environment_t *environmentTable = NULL;
static package_t *packageTable = NULL;
static process_t *processTable = NULL;
static interface_t *interfaceTable = NULL;
static unsigned *currentArray;
static unsigned *currentEnvironments;
static unsigned *currentProcesses;
static unsigned *currentPackages;
static struct sconfig *sconfig;

interface_tab *sconfig_interfaceTab(void)
{
    return &sconfig->interfaces;
}

process_tab *sconfig_processTab(void)
{
    return &sconfig->processes;
}

package_tab *sconfig_packageTab(void)
{
    return &sconfig->packages;
}

environment_tab *sconfig_environmentTab(void)
{
    return &sconfig->environments;
}

char *sconfig_version(void)
{
    return sconfig->version;
}

unsigned sconfig_configId(void)
{
    return sconfig->configId.id;
}

int sconfig_restartMax(void)
{
    return sconfig->restartMax;
}

unsigned sconfig_processCount(void)
{
    return sconfig->processCount;
}

unsigned sconfig_interfaceCount(void)
{
    return sconfig->interfaceCount;
}

unsigned sconfig_packageCount(void)
{
    return sconfig->packageCount;
}

unsigned sconfig_environmentCount(void)
{
    return sconfig->environmentCount;
}

void sconfig_setWatchList(watch_entry *entry)
{
    sconfig->watchList = entry;
}

void sconfig_setWatchFree(watch_entry *entry)
{
    sconfig->watchFree = entry;
}

watch_entry *sconfig_watchList(void)
{
    return sconfig->watchList;
}

watch_entry *sconfig_watchFree(void)
{
    return sconfig->watchFree;
}

unsigned sconfig_watchCount(void)
{
    return sconfig->watchCount;
}

void sconfig_setCtrlList(ctrl_entry *entry)
{
    sconfig->ctrlList = entry;
}

void sconfig_setCtrlFree(ctrl_entry *entry)
{
    sconfig->ctrlFree = entry;
}

ctrl_entry *sconfig_ctrlList(void)
{
    return sconfig->ctrlList;
}

ctrl_entry *sconfig_ctrlFree(void)
{
    return sconfig->ctrlFree;
}

unsigned sconfig_incWatchCount(void)
{
    if (sconfig->watchCount < sconfig->interfaceCount) {
        sconfig->watchCount++;
    }
    return sconfig->watchCount;
}

unsigned sconfig_decWatchCount(void)
{
    if (sconfig->watchCount != 0) {
        sconfig->watchCount--;
    }
    return sconfig->watchCount;
}

unsigned sconfig_incCtrlCount(void)
{
    if (sconfig->ctrlCount < sconfig->processCount) {
        sconfig->ctrlCount++;
    }
    return sconfig->ctrlCount;
}

unsigned sconfig_decCtrlCount(void)
{
    if (sconfig->ctrlCount != 0) {
        sconfig->ctrlCount--;
    }
    return sconfig->ctrlCount;
}

tag_t getTag(char *doc, const char *open, const char *close, const char *empty)
{
    tag_t tag = {NULL, NULL};
    char *end;

    if (doc != NULL && open != NULL && close != NULL) {
        tag.text = strstr(doc, open);
        if (tag.text != NULL) {
            tag.text += strlen(open);
            end = strstr(tag.text, close);
            if (end != NULL) {
                *end = '\0';
                tag.next = end + 1;
            } else {
                tag.text = NULL;
            }
        } else if (empty != NULL) {
            end = strstr(doc, empty);
            if (end != NULL) {
                tag.text = "";
                tag.next = end;
                *tag.next++ = '\0';
            }
        }
    }
    return tag;
}

static __inline__ int actionFromName(const char *name)
{
    int code = ACTION_INVALID;
    int i;

    if (name != NULL) {
        i = 3;
        do {
            if (strcmp(name, actionNames[i].name) == 0) {
                code = actionNames[i].action;
            }
        } while (i-- > 0 && code == ACTION_INVALID);
        if (code == ACTION_INVALID && config.verbose) {
            utils_debug("Config Invalid Action %s", name);
        }
    }
    return code;
}

char *readAction(action_t *action, char *doc)
{
    char *end = NULL;
    tag_t tag = getTag(doc, "<Action>", "</Action>", NULL);

    if (action != NULL && tag.next != NULL) {
        action->action = actionFromName(tag.text);
        doc = tag.next;
        tag = getTag(doc, "<Param>", "</Param>", "<Param/>");
        if (doc != NULL) {
            action->param = tag.text;
            end = doc;
        }
    }
    return end;
}

char *readInterfaceArray(unsigned **array, unsigned *count, char *doc, struct sconfig *cfg, const char *open,
                         const char *close, const char *empty)
{
    char *end = NULL;

    if (array != NULL && cfg != NULL && count != NULL) {
        unsigned numbers[INTERFACE_COUNT_MAX];
        unsigned n;
        unsigned size;
        tag_t tag;

        *array = (unsigned *)noInterfaces;
        memset(numbers, -1, INTERFACE_COUNT_MAX);
        currentArray = numbers;
        tag.next = doc;
        n = 0;
        do {
            tag = getTag(tag.next, open, close, empty);
            if (tag.next != NULL) {
                end = tag.next;
                if (*tag.text != '\0') {
                    currentArray[n++] = atoi(tag.text);
                }
            }
        } while (tag.next != NULL);
        if (n != 0) {
            if (n <= INTERFACE_COUNT_MAX) {
                currentArray[n] = -1;
                size = (n + 1) * sizeof(int);
                currentArray = malloc(size);
                if (currentArray != NULL) {
                    if (config.verbose > 5) {
                        utils_debug("readInterfaceArray: successfully allocated %d bytes of memory for interfaceArray!",
                                    size);
                    }
                    memcpy(currentArray, numbers, size);
                    *array = currentArray;
                } else {
                    if (config.verbose) {
                        utils_debug("readInterfaceArray: not able to allocate %d bytes of memory for interfaceArray!",
                                    size);
                    }
                    return NULL;
                }
            } else {
                utils_error(_SLOG_CRITICAL,
                            "FATAL XML PARSE ERROR: currentInterfaceStartIdx=%d exceeds INTERFACE_COUNT_MAX=%d", n,
                            INTERFACE_COUNT_MAX);
                exit(1);
            }
        }
        *count = n;
        return end;
    }
    return NULL;
}

static __inline__ int startParamFromName(const char *name)
{
    int code = START_PARAM_INVALID;
    int i;

    if (name != NULL) {
        i = 7;
        do {
            if (strcmp(name, startParamNames[i].name) == 0) {
                code = startParamNames[i].action;
            }
        } while (i-- > 0 && code == START_PARAM_INVALID);
        if (code == START_PARAM_INVALID && config.verbose) {
            utils_debug("Config Invalid StartParam %s", name);
        }
    }
    return code;
}

static __inline__ int terminateFromName(const char *name)
{
    int code = TERMINATE_INVALID;
    int i;

    if (name != NULL) {
        i = 5;
        do {
            if (strcmp(name, terminateNames[i].name) == 0) {
                code = terminateNames[i].action;
            }
        } while (i-- > 0 && code == TERMINATE_INVALID);
        if (code == TERMINATE_INVALID && config.verbose) {
            utils_debug("Config Invalid Terminate Action %s", name);
        }
    }
    return code;
}

static __inline__ int shutdownFromName(const char *name)
{
    int code = SHUTDOWN_INVALID;
    int i;

    if (name != NULL) {
        i = 2;
        do {
            if (strcmp(name, shutdownNames[i].name) == 0) {
                code = shutdownNames[i].action;
            }
        } while (i-- > 0 && code == SHUTDOWN_INVALID);
        if (code == SHUTDOWN_INVALID && config.verbose) {
            utils_debug("Config Invalid Shutdown Action %s", name);
        }
    }
    return code;
}

static __inline__ int requestFromName(const char *name)
{
    int code = REQUEST_INVALID;
    int i;

    if (name != NULL) {
        i = 1;
        do {
            if (strcmp(name, requestNames[i].name) == 0) {
                code = requestNames[i].action;
            }
        } while (i-- > 0 && code == REQUEST_INVALID);
        if (code == REQUEST_INVALID && config.verbose) {
            utils_debug("Config Invalid Package Request State %s", name);
        }
    }
    return code;
}

static __inline__ char *readEnvironmentArray(unsigned **array, unsigned *count, char *doc, struct sconfig *cfg,
                                             const char *open, const char *close, const char *empty)
{
    char *end = NULL;

    if (array != NULL && cfg != NULL && count != NULL) {
        unsigned numbers[ENVIRONM_COUNT_MAX];
        unsigned n;
        unsigned size;
        tag_t tag;

        *array = (unsigned *)noEnvironments;
        memset(numbers, -1, ENVIRONM_COUNT_MAX);
        currentEnvironments = numbers;
        tag.next = doc;
        n = 0;
        do {
            tag = getTag(tag.next, open, close, empty);
            if (tag.next != NULL) {
                end = tag.next;
                if (*tag.text != '\0') {
                    currentEnvironments[n++] = atoi(tag.text);
                }
            }
        } while (tag.next != NULL);
        if (n != 0) {
            if (n <= ENVIRONM_COUNT_MAX) {
                currentEnvironments[n] = -1;
                size = (n + 1) * sizeof(int);
                currentEnvironments = malloc(size);
                if (currentEnvironments == NULL) {
                    if (config.verbose) {
                        utils_debug(
                            "readEnvironmentArray: not able to allocate %d bytes of memory for environmentArray!",
                            size);
                    }
                    return NULL;
                }
                if (config.verbose > 5) {
                    utils_debug("readEnvironmentArray: successfully allocated %d bytes of memory for environmentArray!",
                                size);
                }
                memcpy(currentEnvironments, numbers, size);
                *array = currentEnvironments;
            } else {
                utils_error(_SLOG_CRITICAL,
                            "FATAL XML PARSE ERROR: currentEnvironmentStartIdx=%d exceeds ENVIRONM_COUNT_MAX=%d", n,
                            ENVIRONM_COUNT_MAX);
                exit(1);
            }
        }
        *count = n;
        return end;
    } else {
        return NULL;
    }
}

static __inline__ char *readProcessArray(unsigned **array, unsigned *count, char *doc, struct sconfig *cfg)
{
    char *end = NULL;

    if (array != NULL && cfg != NULL && count != NULL) {
        unsigned numbers[PROCESS_COUNT_MAX];
        unsigned n;
        unsigned size;
        tag_t tag;

        *array = (unsigned *)noProcesses;
        memset(numbers, -1, PROCESS_COUNT_MAX);
        currentProcesses = numbers;
        tag.next = doc;
        n = 0;
        do {
            tag = getTag(tag.next, "<HostsProcess>", "</HostsProcess>", "<HostsProcess/>");
            if (tag.next != NULL) {
                end = tag.next;
                if (*tag.text != '\0') {
                    currentProcesses[n++] = atoi(tag.text);
                }
            }
        } while (tag.next != NULL);
        if (n != 0) {
            if (n <= PROCESS_COUNT_MAX) {
                currentProcesses[n] = -1;
                size = (n + 1) * sizeof(int);
                currentProcesses = malloc(size);
                if (currentProcesses == NULL) {
                    if (config.verbose) {
                        utils_debug("readProcessArray: not able to allocate %d bytes of memory for processes!", size);
                    }
                    return NULL;
                }
                if (config.verbose > 5) {
                    utils_debug("readProcessArray: successfully allocated %d bytes of memory for processes!", size);
                }
                memcpy(currentProcesses, numbers, size);
                *array = currentProcesses;
            } else {
                utils_error(_SLOG_CRITICAL,
                            "FATAL XML PARSE ERROR: currentProcessStartIdx=%d exceeds PROCESS_COUNT_MAX=%d", n,
                            PROCESS_COUNT_MAX);
                exit(1);
            }
        }
        *count = n;
        return end;
    } else {
        return NULL;
    }
}

static __inline__ char *readPackageArray(unsigned **array, unsigned *count, char *doc, struct sconfig *cfg)
{
    char *end = NULL;

    if (array != NULL && cfg != NULL && count != NULL) {
        unsigned numbers[PACKAGE_COUNT_MAX];
        unsigned n;
        unsigned size;
        tag_t tag;

        *array = (unsigned *)noPackages;
        memset(numbers, -1, PACKAGE_COUNT_MAX);
        currentPackages = numbers;
        tag.next = doc;
        n = 0;
        do {
            tag = getTag(tag.next, "<RequiresPackage>", "</RequiresPackage>", "<RequiresPackage/>");
            if (tag.next != NULL) {
                end = tag.next;
                if (*tag.text != '\0') {
                    currentPackages[n++] = atoi(tag.text);
                }
            }
        } while (tag.next != NULL);
        if (n != 0) {
            if (n <= PACKAGE_COUNT_MAX) {
                currentPackages[n] = -1;
                size = (n + 1) * sizeof(int);
                currentPackages = malloc(size);
                if (currentPackages == NULL) {
                    if (config.verbose) {
                        utils_debug("readPackageArray: not able to allocate %d bytes of memory for packages!", size);
                    }
                    return NULL;
                }
                if (config.verbose > 5) {
                    utils_debug("readPackageArray: successfully allocated %d bytes of memory for packages!", size);
                }
                memcpy(currentPackages, numbers, size);
                *array = currentPackages;
            } else {
                utils_error(_SLOG_CRITICAL,
                            "FATAL XML PARSE ERROR: currentPackageStartIdx=%d exceeds PACKAGE_COUNT_MAX=%d", n,
                            PACKAGE_COUNT_MAX);
                exit(1);
            }
        }
        *count = n;
        return end;
    } else {
        return NULL;
    }
}

static __inline__ char *readPackageActions(package_t *package, char *doc)
{
    char *end = NULL;
    tag_t tag = getTag(doc, "<EntryAction>", "</EntryAction>", NULL);

    if (package != NULL && tag.next != NULL) {
        if (readAction(&package->entry, tag.text) != NULL) {
            tag = getTag(tag.next, "<ExitAction>", "</ExitAction>", NULL);
            if (tag.next != NULL) {
                if (readAction(&package->exit, tag.text) != NULL) {
                    end = tag.next;
                }
            }
        }
    }
    return end;
}

static __inline__ int getTables(struct sconfig *cfg)
{
    unsigned size;
    unsigned short i;
    tag_t tag;
    tag_t version;

    tag = getTag(cfg->file, "DynamicConfig", ">", NULL);
    if (tag.next == NULL) {
        return 0;
    }
    cfg->doc = tag.text;
    version = getTag(tag.text, " version=\"", "\"", NULL);
    if (version.text != NULL) {
        cfg->docVersion = strtoul(version.text, NULL, 0);
    } else {
        cfg->docVersion = 0;
    }
    if (cfg->docVersion > 14) {
        tag = getTag(tag.next, "<ProcessCount>", "</ProcessCount>", NULL);
        if (tag.next != NULL) {
            cfg->processCount = atoi(tag.text);
        }
        tag = getTag(tag.next, "<InterfaceCount>", "</InterfaceCount>", NULL);
        if (tag.next != NULL) {
            cfg->interfaceCount = atoi(tag.text);
        }
        if (cfg->docVersion > 19) {
            tag = getTag(tag.next, "<EnvironmentCount>", "</EnvironmentCount>", NULL);
            if (tag.next != NULL) {
                cfg->environmentCount = atoi(tag.text);
            }
        } else {
            cfg->environmentCount = 0;
        }
        tag = getTag(tag.next, "<PackageCount>", "</PackageCount>", NULL);
        if (tag.next != NULL) {
            cfg->packageCount = atoi(tag.text);
        }
        if (config.verbose > 2) {
            utils_debug("process count     = %d", cfg->processCount);
        }
        if (config.verbose > 2) {
            utils_debug("interface count   = %d", cfg->interfaceCount);
        }
        if (config.verbose > 2) {
            utils_debug("environment count = %d", cfg->environmentCount);
        }
        if (config.verbose > 2) {
            utils_debug("package count     = %d", cfg->packageCount);
        }
    } else {
        cfg->processCount = PROCESS_COUNT_MAX;
        cfg->interfaceCount = INTERFACE_COUNT_MAX;
        cfg->packageCount = PACKAGE_COUNT_MAX;
        if (config.verbose) {
            utils_debug("process count not found!(old config format)     default value = %d", PROCESS_COUNT_MAX);
        }
        if (config.verbose) {
            utils_debug("interface count not found!(old config format)   default value = %d", INTERFACE_COUNT_MAX);
        }
        if (config.verbose) {
            utils_debug("package count not found!(old config format)     default value = %d", PACKAGE_COUNT_MAX);
        }
    }
    size = cfg->processCount * sizeof(process_t);
    processTable = malloc(size);
    if (processTable == NULL) {
        if (config.verbose) {
            utils_debug("getTables: not able to allocate %d bytes of memory for processes!", size);
            goto fail;
        }

    fail:
        return 0;
    }
    if (config.verbose > 5) {
        utils_debug("getTables: successfully allocated %d bytes of memory for processes!", size);
    }
    interfaceTable = NULL;
    if (cfg->interfaceCount != 0) {
        size = cfg->interfaceCount * sizeof(interface_t);
        interfaceTable = malloc(size);
        if (interfaceTable == NULL) {
            if (config.verbose) {
                utils_debug("getTables: not able to allocate %d bytes of memory for interfaces!", size);
            }
            return 0;
        }
        if (config.verbose > 5) {
            utils_debug("getTables: successfully allocated %d bytes of memory for interfaces!", size);
        }
    }
    size = cfg->packageCount * sizeof(package_t);
    packageTable = malloc(size);
    if (packageTable == NULL) {
        if (config.verbose) {
            utils_debug("getTables: not able to allocate %d bytes of memory for packages!", size);
        }
        return 0;
    }
    if (config.verbose > 5) {
        utils_debug("getTables: successfully allocated %d bytes of memory for packages!", size);
    }
    if (cfg->docVersion <= 14) {
        for (i = 0; i < cfg->processCount; i++) {
            processTable[i].state = 10;
        }
        for (i = 0; i < cfg->packageCount; i++) {
            packageTable[i].state = 4;
        }
        for (i = 0; i < cfg->interfaceCount; i++) {
            interfaceTable[i].state = 3;
        }
    }
    if (cfg->docVersion > 19) {
        environmentTable = NULL;
        if (cfg->environmentCount != 0) {
            size = cfg->environmentCount * sizeof(environment_t);
            environmentTable = malloc(size);
            if (environmentTable == NULL) {
                if (config.verbose) {
                    utils_debug("getTables: not able to allocate %d bytes of memory for environment!", size);
                }
                return 0;
            }
            if (config.verbose > 5) {
                utils_debug("getTables: successfully allocated %d bytes of memory for environment!", size);
            }
        }
    }
    tag = getTag(tag.next, "<InterfaceTable>", "</InterfaceTable>", NULL);
    if (tag.next == NULL) {
        return 0;
    }
    cfg->section[0] = tag.text;
    if (cfg->docVersion > 19) {
        tag = getTag(tag.next, "<EnvironmentTable>", "</EnvironmentTable>", "<EnvironmentTable/>");
        if (tag.next == NULL) {
            return 0;
        }
        cfg->section[4] = tag.text;
    }
    tag = getTag(tag.next, "<ProcessTable>", "</ProcessTable>", NULL);
    if (tag.next == NULL) {
        return 0;
    }
    cfg->section[1] = tag.text;
    tag = getTag(tag.next, "<PackageTable>", "</PackageTable>", NULL);
    if (tag.next == NULL) {
        return 0;
    }
    cfg->section[2] = tag.text;
    if (cfg->docVersion > 13) {
        tag = getTag(tag.next, "<ConfigID>", "</ConfigID>", NULL);
        if (tag.next == NULL) {
            return 0;
        }
        cfg->section[3] = tag.text;
    } else {
        cfg->section[3] = NULL;
    }
    tag = getTag(tag.next, "<MaxRestarts>", "</MaxRestarts>", NULL);
    if (tag.next == NULL) {
        return 0;
    }
    cfg->restartMax = atoi(tag.text);
    tag = getTag(tag.next, "<UserDescription>", "</UserDescription>", NULL);
    if (tag.next == NULL) {
        return 0;
    }
    cfg->version = tag.text;
    return tag.text != NULL;
}

static __inline__ void readInterfaceTable(struct sconfig *cfg)
{
    unsigned n = 0;
    tag_t tag;
    tag_t number;
    tag_t name;
    tag_t interval;

    tag.next = cfg->section[0];
    do {
        tag = getTag(tag.next, "<Interface>", "</Interface>", NULL);
        if (tag.next != NULL) {
            number = getTag(tag.text, "<Number>", "</Number>", NULL);
            if (number.next != NULL) {
                if (atoi(number.text) == n) {
                    name = getTag(number.next, "<Name>", "</Name>", NULL);
                    if (name.next != NULL) {
                        interval = getTag(name.next, "<CheckInterval>", "</CheckInterval>", NULL);
                        if (interval.next != NULL) {
                            interfaceTable[n].state = 0;
                            interfaceTable[n].checkState = 2;
                            interfaceTable[n].name = name.text;
                            interfaceTable[n].checkInterval = atoi(interval.text);
                            interfaceTable[n].number = n;
                            if (config.verbose > 5) {
                                utils_debug("InterfaceName %d = %s CheckInterval = %d", n, name.text,
                                            interfaceTable[n].checkInterval);
                            }
                            interfaceTable[n].restarts = 0;
                            n++;
                        }
                    }
                } else {
                    if (config.verbose) {
                        utils_debug("Config Wrong Interface Number [%u] read, expected [%u]", n, cfg->interfaceCount);
                    }
                }
            }
        }
    } while (tag.next != NULL);
    cfg->interfaces.count = n;
    if (n > cfg->interfaceCount) {
        if (config.verbose) {
            utils_debug("%s", "Invalid config - could not read interface table");
        }
        utils_error(_SLOG_CRITICAL, "Invalid config - could not read interface table");
        exit(1);
    }
}

static __inline__ void readProcessTable(struct sconfig *cfg, unsigned *count)
{
    tag_t tag;
    tag_t number;
    tag_t name;
    tag_t args;
    tag_t resArgs;
    tag_t prio;
    tag_t startParam;
    tag_t onTerminate;
    tag_t shutdown;
    char *provides;
    char *requires;
    char *environment;

    *count = 0;
    tag.next = cfg->section[1];
    do {
        tag = getTag(tag.next, "<Process>", "</Process>", NULL);
        if (tag.next != NULL) {
            number = getTag(tag.text, "<Number>", "</Number>", NULL);
            if (number.next != NULL) {
                if (*count == atoi(number.text)) {
                    processTable[*count].state = 0;
                    processTable[*count].request = 10;
                    processTable[*count].pid = -1;
                    processTable[*count].startCount = 0;
                    processTable[*count].environmentCount = 0;
                    processTable[*count].number = *count;
                    name = getTag(number.next, "<Name>", "</Name>", NULL);
                    if (name.next != NULL) {
                        processTable[*count].name = name.text;
                        args = getTag(name.next, "<Args>", "</Args>", "<Args/>");
                        if (args.next != NULL) {
                            processTable[*count].args = args.text;
                            resArgs = getTag(args.next, "<ResArgs>", "</ResArgs>", "<ResArgs/>");
                            if (resArgs.next != NULL) {
                                processTable[*count].resArgs = *resArgs.text == '\0' ? args.text : resArgs.text;
                                prio = getTag(resArgs.next, "<Prio>", "</Prio>", "<Prio/>");
                                if (prio.next != NULL) {
                                    processTable[*count].prio = atoi(prio.text);
                                    startParam = getTag(prio.next, "<StartParam>", "</StartParam>", NULL);
                                    if (startParam.next != NULL) {
                                        processTable[*count].startParam = startParamFromName(startParam.text);
                                        onTerminate = getTag(startParam.next, "<OnTerminate>", "</OnTerminate>", NULL);
                                        if (onTerminate.next != NULL) {
                                            processTable[*count].onTerminate = terminateFromName(onTerminate.text);
                                            shutdown = getTag(onTerminate.next, "<Shutdown>", "</Shutdown>", NULL);
                                            if (shutdown.next != NULL) {
                                                processTable[*count].shutdown = shutdownFromName(shutdown.text);
                                                provides = readInterfaceArray(
                                                    &processTable[*count].provides, &processTable[*count].providesCount,
                                                    shutdown.next, cfg, "<ProvidesInterface>", "</ProvidesInterface>",
                                                    "<ProvidesInterface/>");
                                                if (provides != NULL) {
                                                    requires = readInterfaceArray(&processTable[*count].requires,
                                                                                  &processTable[*count].requiresCount,
                                                                                  provides, cfg, "<RequiresInterface>",
                                                                                  "</RequiresInterface>",
                                                                                  "<RequiresInterface/>");
                                                    if (requires != NULL) {
                                                        environment = readEnvironmentArray(
                                                            &processTable[*count].environment,
                                                            &processTable[*count].environmentCount, requires, cfg,
                                                            cfg->docVersion > 20 ? "<RequiresEnvironment>"
                                                                                 : "<Environment>",
                                                            cfg->docVersion > 20 ? "</RequiresEnvironment>"
                                                                                 : "</Environment>",
                                                            cfg->docVersion > 20 ? "<RequiresEnvironment/>"
                                                                                 : "<Environment/>");
                                                        if (environment != NULL) {
                                                            if (config.verbose > 5) {
                                                                utils_debug("Process %d = %s args = %s silence %d "
                                                                            "terminate : %s",
                                                                            *count, name.text, args.text,
                                                                            atoi(startParam.text), onTerminate.text);
                                                            }
                                                            (*count)++;
                                                        } else {
                                                            if (config.verbose) {
                                                                utils_debug("Config Wrong Process Number [%u] read, "
                                                                            "expected: [%u]",
                                                                            *count, cfg->processCount);
                                                            }
                                                            *count = cfg->processCount;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } while (tag.next != NULL);
}

static __inline__ void readPackageTable(struct sconfig *cfg)
{
    tag_t tag;
    tag_t number;
    tag_t name;
    tag_t request;
    unsigned n = 0;

    tag.next = cfg->section[2];
    do {
        tag = getTag(tag.next, "<Package>", "</Package>", NULL);
        if (tag.next != NULL) {
            number = getTag(tag.text, "<Number>", "</Number>", NULL);
            if (number.next != NULL) {
                if (atoi(number.text) == n) {
                    name = getTag(number.next, "<Name>", "</Name>", NULL);
                    if (name.next != NULL) {
                        request = getTag(name.next, "<RequestState>", "</RequestState>", NULL);
                        if (request.next != NULL) {
                            packageTable[n].name = name.text;
                            packageTable[n].request = requestFromName(request.text);
                            packageTable[n].state = 0;
                            packageTable[n].running = 0;
                            packageTable[n].number = n;
                            packageTable[n].requiresCount = 0;
                            if (request.next != NULL) {
                                char *actions = readPackageActions(&packageTable[n], request.next);
                                if (actions != NULL) {
                                    char *hosts;
                                    hosts = readProcessArray(&packageTable[n].processes, &packageTable[n].processCount,
                                                             actions, cfg);
                                    if (hosts != NULL) {
                                        char *req;
                                        req = readPackageArray(&packageTable[n].requires,
                                                               &packageTable[n].requiresCount, hosts, cfg);
                                        if (req != NULL) {
                                            if (config.verbose > 5) {
                                                utils_debug("PackageName %d = %s", n, name.text);
                                            }
                                            n++;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (config.verbose) {
                        utils_debug("Config Wrong Package Number [%u] read, expected [%u]", n, cfg->packageCount);
                    }
                }
            }
        }
    } while (tag.next != NULL);
    cfg->packages.count = n;
}

static __inline__ void readEnvironmentTable(struct sconfig *cfg, unsigned *count)
{
    char buf[ENVIRONM_COUNT_MAX * 4];
    tag_t tag;
    tag_t number;
    tag_t name;
    tag_t label;
    tag_t value;

    *count = 0;
    tag.next = cfg->section[4];
    do {
        tag = getTag(tag.next, "<Environment>", "</Environment>", NULL);
        if (tag.next != NULL) {
            if (cfg->docVersion > 20) {
                number = getTag(tag.text, "<Number>", "</Number>", NULL);
            } else {
                number.text = buf;
                number.next = tag.text;
                number.text = itoa(*count, buf, 10);
            }
            if (number.next != NULL) {
                if (*count == atoi(number.text)) {
                    environmentTable[*count].number = *count;
                    name = getTag(number.next, "<Name>", "</Name>", NULL);
                    if (name.next != NULL) {
                        environmentTable[*count].name = name.text;
                        label = getTag(name.next, "<EnvName>", "</EnvName>", "<EnvName/>");
                        if (label.next != NULL) {
                            environmentTable[*count].label = label.text;
                            value = getTag(label.next, "<Value>", "</Value>", "<Value/>");
                            if (value.next != NULL) {
                                environmentTable[*count].value = value.text;
                                if (config.verbose > 5) {
                                    utils_debug("Environment %d = %s: Label: %s Value: %s ", *count, name.text,
                                                label.text, value.text);
                                }
                                (*count)++;
                            } else {
                                if (config.verbose) {
                                    utils_debug("Config Wrong Environment Number [%u] read, expected: [%u]", *count,
                                                cfg->environmentCount);
                                }
                                *count = cfg->environmentCount;
                            }
                        }
                    }
                }
            }
        }
    } while (tag.next != NULL);
}

static __inline__ int readConfigId(struct sconfig *cfg)
{
    int n = 0;
    tag_t tag;
    tag_t minor;

    tag.next = cfg->section[3];
    do {
        tag = getTag(tag.next, "<Major>", "</Major>", NULL);
        if (cfg != NULL && tag.next != NULL) {
            cfg->configId.part.major = strtoul(tag.text, NULL, 0);
            n++;
            minor = getTag(tag.next, "<Minor>", "</Minor>", NULL);
            if (minor.next != NULL) {
                cfg->configId.part.minor = strtoul(minor.text, NULL, 0);
                n++;
                if (config.verbose > 5) {
                    utils_debug("XML ConfigID: (major=0x%X, minor=0x%X)", cfg->configId.part.major,
                                cfg->configId.part.minor);
                }
            } else {
                if (config.verbose) {
                    utils_debug("%s", "Config Wrong Config ID read!");
                }
            }
        }
    } while (tag.next != NULL);
    return n <= 2;
}

void sconfig_init(struct sconfig *cfg, const char *path)
{
    FILE *fp;
    unsigned i;

    if (config.verbose > 4) {
        utils_debug("Config FilePath = \"%s\"", path != NULL ? path : "undefined");
    }
    if (cfg != NULL) {
        if (path == NULL) {
            utils_error(_SLOG_CRITICAL, "Config file name mismatch!");
            exit(1);
        }
        fp = fopen(path, "rb");
        if (fp == NULL) {
            utils_error(_SLOG_CRITICAL, "Open failed on \"%s\": %s", path, strerror(errno));
            exit(1);
        }
        fseek(fp, 0, SEEK_END);
        cfg->size = ftell(fp);
        if (cfg->size == 0) {
            utils_error(_SLOG_CRITICAL, "Zero size config file");
            exit(1);
        } else {
            cfg->file = malloc(cfg->size + 1);
            if (cfg->file == NULL) {
                utils_error(_SLOG_CRITICAL, "malloc() failed in 'sconfig->spConfig' ERRNO: '%s'", strerror(errno));
                exit(1);
            }
        }
        rewind(fp);
        if (fread(cfg->file, cfg->size, 1, fp) != 1) {
            utils_error(_SLOG_CRITICAL, "Failed reading config file");
            exit(1);
        }
        cfg->file[cfg->size] = '\0';
        if (!getTables(cfg)) {
            utils_error(_SLOG_CRITICAL, "Invalid config file - could not get tables");
            exit(1);
        }
        cfg->watchPool = NULL;
        if (cfg->interfaceCount != 0) {
            cfg->watchPool = malloc(cfg->interfaceCount * sizeof(watch_entry));
            if (cfg->watchPool == NULL) {
                utils_error(_SLOG_CRITICAL, "malloc() failed in 'sconfig->spIFwatchList' ERRNO: '%s'", strerror(errno));
                exit(1);
            }
        }
        cfg->ctrlPool = malloc(cfg->processCount * sizeof(ctrl_entry));
        if (cfg->ctrlPool == NULL) {
            utils_error(_SLOG_CRITICAL, "malloc() failed in 'sconfig->spProcCtrlList' ERRNO: '%s'", strerror(errno));
            exit(1);
        }
        if (cfg->docVersion < 20) {
            utils_error(_SLOG_CRITICAL,
                        "\n ######## Old config file - please generate a new one using TaSC-Editor V2.0 or "
                        "higher ######## \n");
            exit(1);
        }
        sconfig = cfg;
        cfg->interfaces.count = 0;
        cfg->interfaces.tab = interfaceTable;
        for (i = 0; i < cfg->interfaceCount; i++) {
            cfg->watchPool[i].next = &cfg->watchPool[i + 1];
            cfg->watchPool[i].lastCheck = 0;
            cfg->watchPool[i].interface = -1;
            cfg->watchPool[i].process = -1;
        }
        if (cfg->interfaceCount != 0) {
            i = cfg->interfaceCount - 1;
            cfg->watchPool[i].next = NULL;
            cfg->watchList = &cfg->watchPool[0];
            cfg->watchFree = &cfg->watchPool[i];
            cfg->watchCount = 0;
        }
        cfg->processes.count = 0;
        cfg->processes.tab = processTable;
        for (i = 0; i < cfg->processCount; i++) {
            cfg->ctrlPool[i].next = &cfg->ctrlPool[i + 1];
            cfg->ctrlPool[i].request = 0;
            cfg->ctrlPool[i].process = -1;
            cfg->ctrlPool[i].package = -1;
        }
        i = cfg->processCount - 1;
        cfg->ctrlPool[i].next = NULL;
        cfg->ctrlList = &cfg->ctrlPool[0];
        cfg->ctrlFree = &cfg->ctrlPool[i];
        cfg->ctrlCount = 0;
        cfg->packages.count = 0;
        cfg->packages.tab = packageTable;
        cfg->environments.count = 0;
        cfg->environments.tab = environmentTable;
        readInterfaceTable(cfg);
        readProcessTable(cfg, &cfg->processes.count);
        readPackageTable(cfg);
        if (cfg->docVersion > 19) {
            readEnvironmentTable(cfg, &cfg->environments.count);
        }
        if (cfg->docVersion > 13) {
            if (!readConfigId(cfg)) {
                utils_error(_SLOG_CRITICAL, "Invalid config - could not read configID table");
                exit(1);
            }
        } else {
            cfg->configId.id = 0;
            if (config.verbose > 5) {
                utils_debug("%s", "XML ConfigID - not found, using defaults: (major=0x00, minor=0x00)");
            }
        }

        fclose(fp);
    } else {
        exit(1);
    }
}
