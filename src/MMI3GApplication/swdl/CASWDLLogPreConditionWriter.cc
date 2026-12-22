/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringD1Ev=0x08609ae0 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN13CSWModuleListD1Ev=0x08657f78 */
#include "CASWDLLogPreConditionWriter.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWFile.h"

void CASWDLLogPreConditionWriter::writeVersion(CSWFileWriter &writer, const CSWModuleVersion &version)
{
    int failed = !writer.write(version.name()) || !writer.write(version.number())
        || !writer.write((unsigned char)version.m_result) || !writer.write(version.m_valid)
        || !writer.write(version.m_invalid) || !writer.write(version.m_32) || !writer.write(version.m_28)
        || !writer.write((unsigned char)version.m_selected) || !writer.write((unsigned char)version.m_needed);
    if (failed)
        setFailed();
}

void CASWDLLogPreConditionWriter::writeModule(CSWFileWriter &writer, const CSWModule &module)
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    int failed = !writer.write(module.name()) || !writer.write(module.number()) || !writer.write((unsigned char)module.state())
        || !writer.write(module.hardwareVersion()) || !writer.write(module.softwareVersion())
        || !writer.write((unsigned char)container->moduleType(module.name()))
        || !writer.write((unsigned char)module.versionCount());
    if (failed) {
        setFailed();
    } else {
        for (int i = 0; i < module.m_versions.count(); i++)
            writeVersion(writer, module.m_versions.at(i));
    }
}

void CASWDLLogPreConditionWriter::write()
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWFileWriter writer;
    if (writer.open(container->blockPreFile(), 0)) {
        if (!writer.write((unsigned char)2)) {
            setFailed();
            return;
        }
        writeCounts(writer);
        const CSWModuleList &modules = *container->dataBase();
        unsigned char moduleCount = modules.count();
        const CSWModuleList files = container->copyManager()->modules();
        unsigned char fileCount = files.count();
        if (!writer.write((unsigned char)(moduleCount + fileCount))) {
            setFailed();
            return;
        }
        int i;
        for (i = 0; i < moduleCount; i++)
            writeModule(writer, modules.at(i));
        for (i = 0; i < fileCount; i++)
            writeModule(writer, files.at(i));
    }
}
