#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/slog.h>
#include "srv-starter.h"

#define INTERFACE_COUNT_MAX 64
#define ACTION_INVALID 4

typedef struct {
    char *text;
    char *next;
} tag_t;

typedef struct {
    const char *name;
    int action;
} action_name;

extern struct sconfig *sconfig __asm__("d_0804e600");
extern unsigned noInterfaces[] __asm__("d_0804cf88");
extern unsigned *currentArray __asm__("d_0804e5f0");
extern const action_name actionNames[] __asm__("d_0804cfa0");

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
    return sconfig->configId;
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

char *readInterfaceArray(unsigned **array, unsigned *count, char *doc, char *section, const char *open,
                         const char *close, const char *empty)
{
    unsigned numbers[INTERFACE_COUNT_MAX];
    char *end = NULL;
    unsigned n;
    unsigned size;
    tag_t tag;

    if (array != NULL && section != NULL && count != NULL) {
        *array = noInterfaces;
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
