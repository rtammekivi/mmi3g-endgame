/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"



void CSWDLDevCtrlSelection::requestSetInstallationType(const int &type)
{
    CSPHSwdlSelectionStub::requestSetInstallationType(type);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    int selected;
    if (type == 0)
        selected = 1;
    else
        selected = 0;
    container->selectRelease(selected);
    container->versions()->clear();
    container->metaInfo()->setPrepared(1);
    container->metaInfo()->clearCopyState();
    container->updateCompatibilityInfo();
    CSPHSwdlProgressClient::request(0xc0000002, true);
    CSPHSwdlProgressClient::request(0xc0000002, false);
}
