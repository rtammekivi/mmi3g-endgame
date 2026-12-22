/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

void *clearMemory(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
const char *entryTypeName(int type) __asm__("FUN_09077b74");

static inline const unsigned long long &entryID(const CPlaylistEntry &entry)
{
    return entry.id;
}

static inline const char *typeName(const CPlaylistEntry &entry)
{
    return entryTypeName(entry.type);
}

extern const CHBTraceInfo traceFolders __asm__("d_09cf97d4");
extern const char sFolder[] __asm__("s_09604328");

void CPMMEMediaRecorderDMS::setFolders(const CPlaylistEntryList &folders)
{
    CHBTrace trace(&traceFolders);
    int count = folders.size();
    if (count > 0 && (m_folders.size() == 0 || count != m_folders.size())) {
        if (folders[0].id == 0)
            return;
        SRecorderFolder folder;
        clearMemory(&folder, 0, sizeof(folder));
        m_folders.resize(0, folder);
        for (int i = 0; i < count; i++) {
            folder.id = folders[i].id;
            folder.kind = folders[i].type;
            m_folders.append(folder);
            trace.info(sFolder, entryID(folders[i]), folders[i].name.c_str(), folders[i].displayName.c_str(),
                       typeName(folders[i]));
        }
    }
}
