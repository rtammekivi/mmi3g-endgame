#ifndef CASWDLLOGPOSTCONDITIONWRITER_H
#define CASWDLLOGPOSTCONDITIONWRITER_H

#pragma interface

#include "CSWDeviceList.h"

class CSWFileWriter;
class CSWDownloadEvent;

class CASWDLLogPostConditionWriter {
public:
    CASWDLLogPostConditionWriter();
    virtual ~CASWDLLogPostConditionWriter();
    void write() __asm__("FUN_086925b8");

private:
    void setFailed() __asm__("FUN_08690e60");
    int isApplicationListed(const CSWString &name) __asm__("FUN_08691568");
    int isListed(const CSWString &name) __asm__("FUN_086915cc");
    int result(const CSWFileInfo &file) __asm__("FUN_08690e9c");
    bool writeFile(CSWFileWriter *writer, const CSWFileInfo &file) __asm__("FUN_08690f74");
    void writeRetries(CSWFileWriter *writer, const CSWDownloadEvent &event, int isData) __asm__("FUN_0869134c");
    int writeRemaining(CSWFileWriter *writer, const CSWString &device, int number, int countOnly) __asm__("FUN_0869147c");
    short writeFiles(CSWFileWriter *writer, const CSWString &device, int countOnly) __asm__("FUN_08691630");
    void writeFileDevice(CSWFileWriter *writer, const CSWString &device) __asm__("FUN_086917dc");
    short writeApplications(CSWFileWriter *writer, const CSWString &device, int number, int countOnly)
        __asm__("FUN_08691864");
    void writeDevice(CSWFileWriter *writer, const CSWString &device, int number) __asm__("FUN_08691d28");
    void writeDevices(CSWFileWriter *writer, unsigned char &updated, unsigned char &failed, unsigned char &skipped,
                      int countOnly) __asm__("FUN_08691dc4");

    CSWDeviceList m_devices;
    CSWDeviceList m_applications;
};

#endif
