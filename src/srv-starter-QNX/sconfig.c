#include "srv-starter.h"

extern struct sconfig *sconfig __asm__("d_0804e600");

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

unsigned sconfig_version(void)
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
