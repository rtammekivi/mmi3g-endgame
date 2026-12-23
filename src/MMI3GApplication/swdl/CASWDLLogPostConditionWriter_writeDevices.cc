/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSWStringListC1Ev=0x080642b0 _ZN13CSWStringListD1Ev=0x0804d4b0 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLLogPostConditionWriter.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWDownloadEventList.h"
#include "CSWFile.h"
#include "CSWStringList.h"

int combinedResult(int a, int b) __asm__("FUN_08655e38");
int compareNames(const CSWString &left, const CSWString &right, bool ignoreCase) __asm__("FUN_086e36d8");

extern const char s_numberSuffix[] __asm__("s_095be1fc");
extern const char s_keyPrefix[] __asm__("s_095be200");
extern const char s_keySuffix[] __asm__("s_095be204");
extern const char s_noVersion[] __asm__("s_095be208");

void CASWDLLogPostConditionWriter::writeDevices(CSWFileWriter *writer, unsigned char &updated, unsigned char &failed,
                                                unsigned char &skipped, int countOnly)
{
    updated = 0;
    failed = 0;
    skipped = 0;
    int total = 255;
    CSWDownloadEventList *events = swdlContainer()->events();
    unsigned count = events->count();
    m_devices.removeAll();
    CSWString other;
    CSWString device;
    CSWString key;
    CSWString label;
    CSWString suffix;
    for (unsigned i = 0; i < count; i++) {
        CSWDownloadEvent &event = events->at(i);
        device = event.m_device;
        int number = event.m_number;
        suffix = CSWString(s_keyPrefix);
        suffix << number << CSWString(s_keySuffix);
        key = device + suffix;
        label = device;
        if (number > 0) {
            suffix = CSWString(s_numberSuffix);
            suffix << number;
            label.append(suffix);
        }
        if (!key.empty() && !isListed(key)) {
            m_devices.append(key);
            int error;
            int needed;
            int installed;
            int result = event.result(error, needed, installed, 0);
            total = combinedResult(total, result);
            for (unsigned j = i + 1; j < count; j++) {
                CSWDownloadEvent &next = events->at(j);
                other = next.m_device;
                if (!other.empty() && compareNames(other, device, true) == 0 && next.m_number == number) {
                    int nextResult = next.result(error, needed, installed, 0);
                    total = combinedResult(total, nextResult);
                    result = combinedResult(nextResult, result);
                }
            }
            if (result == 0)
                skipped++;
            else if (result == 1)
                updated++;
            else if (result == 2)
                failed++;
            if (!countOnly) {
                CSWModule *module = swdlContainer()->dataBase()->findModule(event.m_device, event.m_number);
                if (!writer) {
                    setFailed();
                    return;
                }
                int isFailed = !writer->write((unsigned char)0) || !writer->write(event.m_device)
                    || !writer->write((unsigned char)event.m_number)
                    || !writer->write(module ? module->hardwareVersion() : CSWString(s_noVersion))
                    || !writer->write(event.m_oldVersion) || !writer->write(event.m_newVersion)
                    || !writer->write((unsigned char)result);
                if (isFailed) {
                    setFailed();
                    return;
                }
                writeDevice(writer, event.m_device, event.m_number);
            }
        }
    }
    CSWStringList done;
    CSWFileInfoList *files = swdlContainer()->copyManager()->m_files;
    for (int i = 0; i < files->count(); i++) {
        const CHBString &name = files->at(i).m_name;
        CHBString newVersion;
        CHBString installedVersion;
        CHBString error;
        if (done.find(name) == -1) {
            done.append(name);
            int result = 0;
            for (int j = 0; j < files->count(); j++) {
                CSWFileInfo &next = files->at(j);
                if (name == next.m_name) {
                    int kind = next.kind();
                    newVersion = next.m_newVersion;
                    installedVersion = next.m_installedVersion;
                    error = next.m_error;
                    result = combinedResult(kind, result);
                }
            }
            if (result == 0)
                skipped++;
            else if (result == 1)
                updated++;
            else if (result == 2)
                failed++;
            if (!countOnly) {
                int isFailed = !writer->write((unsigned char)0) || !writer->write(CSWString(name))
                    || !writer->write((unsigned char)0) || !writer->write(CSWString(newVersion))
                    || !writer->write(CSWString(error)) || !writer->write(CSWString(installedVersion))
                    || !writer->write((unsigned char)result);
                if (isFailed) {
                    setFailed();
                    return;
                }
                writeFileDevice(writer, CSWString(name));
            }
        }
    }
}
