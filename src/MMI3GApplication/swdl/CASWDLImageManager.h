#ifndef CASWDLIMAGEMANAGER_H
#define CASWDLIMAGEMANAGER_H

#pragma interface

#include "CSWString.h"

class CSWStringList;

class CASWDLImage {
public:
    enum { Fpga = 1, EmergencyFpga = 2, IfsRoot = 3, EmergencyIfs = 5 };

    CASWDLImage(const CASWDLImage &other);

    CSWString m_name;
    unsigned m_address;
    unsigned m_size;
    int m_type;
    int m_24;
};

class CASWDLImageList {
public:
    int count() const __asm__("FUN_086aba9c");
    const CASWDLImage &image(int index) const __asm__("FUN_086abd98");
    CASWDLImage &at(int index) __asm__("FUN_086abd48");

private:
    void *m_vtable;
    int m_count;
    char m_8[36];
};

class CASWDLImageManager {
public:
    bool eraseOrphanedImageHeaders() __asm__("FUN_086abed0");
    bool eraseUnusedImageHeaders() __asm__("FUN_086acdc0");
    bool isAppOk() __asm__("FUN_086ac0fc");
    bool isEmergencyAppOk() __asm__("FUN_086ac194");
    bool isNewEmergencyIfsOverwritingOldIfsRoot() __asm__("FUN_086ac2b0");
    bool isImageUpdated(const CSWString &name) __asm__("FUN_086ac374");
    bool isImageRemoved(const CASWDLImage &image) __asm__("FUN_086abfa4");
    bool isImageMoved(const CASWDLImage &image, int toNew) __asm__("FUN_086ac560");
    bool checkIfOverwrittenImagesAreUpdated(const CASWDLImage &image) __asm__("FUN_086ac460");
    bool checkConsistency(const CSWStringList &names) __asm__("FUN_086ac61c");

private:
    bool areImagesOverlapping(const CASWDLImage &first, const CASWDLImage &second) __asm__("FUN_086ab788");
    bool removeHeader(unsigned address) __asm__("FUN_086ab8cc");
    bool isImageHeader(unsigned address) __asm__("FUN_086ab98c");
    bool isInNewImage(unsigned address) __asm__("FUN_086abe58");
    CASWDLImage getOldIfsRoot() __asm__("FUN_086abdb0");

    int m_0;
    CASWDLImageList m_old;
    CASWDLImageList m_new;
    int m_error;
};

#endif
