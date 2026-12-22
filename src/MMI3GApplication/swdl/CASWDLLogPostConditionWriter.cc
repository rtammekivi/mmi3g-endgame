/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN13CSWStringListC1Ev=0x080642b0 _ZN13CSWStringListD1Ev=0x0804d4b0 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 */
/* asmtree-syms: */
#include "CASWDLLogPostConditionWriter.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CSWDownloadEventList.h"
#include "CSWFile.h"
#include "CSWStringList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_file[] __asm__("s_095be1d8");

int CASWDLLogPostConditionWriter::result(const CSWFileInfo &file)
{
    if (!file.m_isSelected && !file.m_copy.m_isInstalled)
        hbAssertFailed(758, s_file);
    if (file.m_copy.m_copiedSize == file.m_copy.m_validSize && file.m_installedVersion == file.m_oldVersion)
        return !file.m_isUpdate ? 158 : 156;
    if (file.m_copy.m_copiedSize == file.m_isUpdate && file.m_installedVersion == file.m_newVersion)
        return 4;
    const CSWCopyState &copy = file.m_copy;
    if (!copy.m_validSize)
        return 152;
    if (copy.m_copiedSize == copy.m_validSize && !(file.m_installedVersion != file.m_oldVersion))
        return 10;
    return copy.m_copiedSize ? 6 : 162;
}

void CASWDLLogPostConditionWriter::writeRetries(CSWFileWriter *writer, const CSWDownloadEvent &event, int isData)
{
    CSWDownloadEventList *events = swdlContainer()->events();
    bool found = false;
    unsigned count = events->count();
    for (unsigned i = 0; i < count; i++) {
        CSWDownloadEvent &other = events->at(i);
        if (!(event.m_device != other.m_device) && event.m_number == other.m_number && !event.m_application.empty()
            && !(event.m_application != other.m_application) && isData == other.m_isData) {
            CSWString text;
            int code;
            int error;
            int needed;
            int installed;
            other.result(error, needed, installed, &code);
            if (!writer->write((unsigned char)code)) {
                setFailed();
                return;
            }
            found = true;
        }
    }
    if (!found && !writer->write((unsigned char)255))
        setFailed();
}

short CASWDLLogPostConditionWriter::writeFiles(CSWFileWriter *writer, const CSWString &device, int countOnly)
{
    short written = 0;
    if (device.empty())
        return 0;
    CSWStringList done;
    CSWFileInfoList *files = swdlContainer()->copyManager()->m_files;
    for (int i = 0; i < files->count(); i++) {
        CSWFileInfo &file = files->at(i);
        int pending = device == CSWString(file.m_name) && file.m_isSelected && done.find(file.m_path) == -1;
        if (pending) {
            if (!countOnly && !writeFile(writer, file))
                return 0;
            written++;
            done.append(file.m_path);
        }
    }
    for (int i = 0; i < files->count(); i++) {
        CSWFileInfo &file = files->at(i);
        int pending = device == CSWString(file.m_name) && !file.m_isSelected && done.find(file.m_path) == -1;
        if (pending) {
            if (!countOnly && !writeFile(writer, file))
                return 0;
            written++;
        }
    }
    return written;
}

void CASWDLLogPostConditionWriter::write()
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    unsigned char updated = 0;
    unsigned char failed = 0;
    unsigned char skipped = 0;
    writeDevices(0, updated, failed, skipped, 1);
    CSWFileWriter writer;
    int stopped = !writer.open(container->blockPostFile(), 0) || !writer.write((unsigned char)2) || !writer.write(updated)
        || !writer.write(failed) || !writer.write(skipped) || !writer.write(container->blockTrainName())
        || !writer.write(container->trainName());
    if (stopped)
        return;
    writeDevices(&writer, updated, failed, skipped, 0);
    m_devices.removeAll();
    m_devices.shrink();
}
