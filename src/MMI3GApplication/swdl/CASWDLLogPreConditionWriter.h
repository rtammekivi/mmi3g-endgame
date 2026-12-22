#ifndef CASWDLLOGPRECONDITIONWRITER_H
#define CASWDLLOGPRECONDITIONWRITER_H

#pragma interface

class CSWFileWriter;
class CSWModule;
class CSWModuleVersion;

class CASWDLLogPreConditionWriter {
public:
    CASWDLLogPreConditionWriter();
    virtual ~CASWDLLogPreConditionWriter();
    void write() __asm__("FUN_0868d6bc");

private:
    void setFailed() __asm__("FUN_0868d36c");
    void writeVersion(CSWFileWriter &writer, const CSWModuleVersion &version) __asm__("FUN_0868d38c");
    void writeCounts(CSWFileWriter &writer) __asm__("FUN_0868d470");
    void writeModule(CSWFileWriter &writer, const CSWModule &module) __asm__("FUN_0868d51c");
};

#endif
