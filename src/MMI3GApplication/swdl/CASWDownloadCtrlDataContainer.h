#ifndef CASWDOWNLOADCTRLDATACONTAINER_H
#define CASWDOWNLOADCTRLDATACONTAINER_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CASWDownloadCtrlDataContainer {
public:
    static CASWDownloadCtrlDataContainer *instance() __asm__("FUN_08681224");
    int phase() const __asm__("FUN_08674a6c");
};

#endif
