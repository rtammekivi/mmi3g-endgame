/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CPMMERecorderFolderListC2EP14CPMMEMediaBasei=0x087d304c _ZN24CRecorderDeleteSelectionC1Ev=0x083f97a4 _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN24CPMMEMediaRecorderDeleteC1EP14CPMMEMediaBasei=0x087a3270 _ZTV24CPMMEMediaRecorderDelete=0x096020b4 */
#include "CPMMEMediaRecorderPresCtrl.h"

CPMMEMediaRecorderDelete::CPMMEMediaRecorderDelete(CPMMEMediaBase *media, int browseMode)
    : CPMMERecorderFolderList(media, browseMode),
      m_selectedCount(0),
      m_totalCount(0),
      m_selectedFiles(0),
      m_selectedFolders(0),
      m_selectedTracks(0),
      m_totalFiles(0),
      m_totalTracks(0),
      m_1b8(0),
      m_1bc(0),
      m_1d4(0),
      m_1d8(0),
      m_1dc(0)
{
}
