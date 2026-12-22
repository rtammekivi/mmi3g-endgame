/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGAudioManagementFiles.h"

extern const CHBTraceInfo traceGetPath __asm__("d_09ce1960");
extern const char *const numberFormat __asm__("d_09a3812c");
extern const char sSeparator[] __asm__("s_0958e1d4");
extern const char sFolderAdded[] __asm__("s_0958e1d8");
extern const char sCompletePath[] __asm__("s_0958e230");

CHBString CGAudioManagementDevCtrl::getPath(int id)
{
    CHBTrace trace(&traceGetPath);
    int parent = id;
    CHBString path;
    CHBString separator(sSeparator);
    CHBStringIterator start = path.begin();
    if (id != ROOT_FOLDER) {
        bool found;
        do {
            found = false;
            for (int i = 0; i < m_folders.count() && !found; i++) {
                CMediaFolderList &folders = m_folders.value(i);
                for (int j = 0; j < folders.count() && !found; j++) {
                    if (parent == folders[j].m_id) {
                        parent = m_folders.key(i);
                        path.insert(start, separator);
                        if (trace.isEnabled(64))
                            trace.debug(sFolderAdded, folders[j].m_id, folders[j].m_name.c_str(), parent);
                        CHBString number;
                        number.format(numberFormat, j);
                        path.insert(start, folders[j].m_name + number);
                        found = true;
                    }
                }
            }
        } while (parent != ROOT_FOLDER && found);
    }
    if (parent == ROOT_FOLDER)
        path.insert(start, separator);
    if (trace.isEnabled(64))
        trace.debug(sCompletePath, id, path.c_str());
    return path;
}
