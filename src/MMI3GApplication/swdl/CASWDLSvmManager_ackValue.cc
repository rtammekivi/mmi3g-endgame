/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb -fno-cse-skip-blocks */
/* asmtree-syms: _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 */
/* asmtree-syms: */
#include "CASWDLSvmManager.h"
#include "CHBTrace.h"
#include "CSWFile.h"

extern const CHBTraceInfo s_trace __asm__("d_09ce5228");
extern const char s_ackFile[] __asm__("s_095c720c");
extern const char s_packed[] __asm__("s_095c722c");
extern const char s_ackExists[] __asm__("s_095c7230");
extern const char s_ackMissing[] __asm__("s_095c7248");

unsigned short CASWDLSvmManager::ackValue()
{
    CHBTrace trace(&s_trace);
    short value = 13869;
    CSWFileReader reader;
    if (reader.CSWFileReader::exists(CSWString(s_ackFile) + CSWString(s_packed), 0)) {
        trace.info(s_ackExists);
        bool isRead = reader.CSWFileReader::open(CSWString(s_ackFile), 0, true) && reader.CSWFileReader::read(value);
    } else {
        trace.info(s_ackMissing);
        CSWFileWriter writer;
        writer.create(CSWString(s_ackFile));
        bool isWritten = writer.CSWFileWriter::open(CSWString(s_ackFile), 0) && writer.writeShort(value);
    }
    return value;
}
