/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CHBClient_08108aecC2Ev=0x08108aec _ZN18CHBClient_08108aecD2Ev=0x08108b10 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN20CSGNavMessageHandlerI21CNavDestinationExportEC1EPS0_MS0_FvP10CHBMessageEi=0x08dc0b64 _ZN20CSGNavMessageHandlerI21CNavDestinationExportED1Ev=0x08dc0ba4 _ZN20CSGNavMessageHandlerI21CNavDestinationExportEC1Ev=0x08dc0ce4 _ZN20CSGNavMessageHandlerI21CNavDestinationExportED0Ev=0x08dc0d4c _ZN20CSGNavMessageHandlerI21CNavDestinationExportEaSERKS1_=0x08dc19cc _Z10hbListCopyI20CSGNavMessageHandlerI21CNavDestinationExportEEvPT_PKS3_i=0x08dc19ec _ZN7CHBListI20CSGNavMessageHandlerI21CNavDestinationExportEE6insertEiiPKS2_=0x08dc1a68 _ZTV20CSGNavMessageHandlerI21CNavDestinationExportE=0x098509c8 _ZN20CSGNavMessageHandlerI21CNavDestinationImportEC1EPS0_MS0_FvP10CHBMessageEi=0x08dc35ec _ZN20CSGNavMessageHandlerI21CNavDestinationImportED1Ev=0x08dc362c _ZN20CSGNavMessageHandlerI21CNavDestinationImportEC1Ev=0x08dc3748 _ZN20CSGNavMessageHandlerI21CNavDestinationImportED0Ev=0x08dc37b0 _ZN20CSGNavMessageHandlerI21CNavDestinationImportEaSERKS1_=0x08dc4088 _Z10hbListCopyI20CSGNavMessageHandlerI21CNavDestinationImportEEvPT_PKS3_i=0x08dc4178 _ZN7CHBListI20CSGNavMessageHandlerI21CNavDestinationImportEE6insertEiiPKS2_=0x08dc41f4 _ZTV20CSGNavMessageHandlerI21CNavDestinationImportE=0x09850f44 _ZN7CHBListI20CSGNavMessageHandlerI21CNavDestinationImportEE6removeEii=0x08dc40a8 _ZN20CSGNavMessageHandlerI15CNavRouteClientEC1EPS0_MS0_FvP10CHBMessageEi=0x08dc7054 _ZN20CSGNavMessageHandlerI15CNavRouteClientED1Ev=0x08dc7094 _ZN20CSGNavMessageHandlerI15CNavRouteClientEC1Ev=0x08dc7218 _ZN20CSGNavMessageHandlerI15CNavRouteClientED0Ev=0x08dc7280 _ZN20CSGNavMessageHandlerI15CNavRouteClientEaSERKS1_=0x08dc7d0c _Z10hbListCopyI20CSGNavMessageHandlerI15CNavRouteClientEEvPT_PKS3_i=0x08dc805c _ZN7CHBListI20CSGNavMessageHandlerI15CNavRouteClientEE6insertEiiPKS2_=0x08dc80d8 _ZTV20CSGNavMessageHandlerI15CNavRouteClientE=0x09851248 _ZN7CHBListI20CSGNavMessageHandlerI15CNavRouteClientEE6removeEii=0x08dc7d2c */
#include "CSGNavMessageHandler.h"
#include "CHBList.h"

void *operator new[](unsigned) throw();
void operator delete(void *);
void operator delete[](void *);

class CNavDestinationExport;
class CNavDestinationImport;
class CNavRouteClient;

template CSGNavMessageHandler<CNavDestinationExport>::CSGNavMessageHandler();
template CSGNavMessageHandler<CNavDestinationExport>::CSGNavMessageHandler(CNavDestinationExport *target, Handler handler, int id);
template CSGNavMessageHandler<CNavDestinationExport>::~CSGNavMessageHandler();
template void CSGNavMessageHandler<CNavDestinationExport>::operator=(const CSGNavMessageHandler &other);
template void CHBList<CSGNavMessageHandler<CNavDestinationExport> >::insert(int index, int n, const CSGNavMessageHandler<CNavDestinationExport> *values);

template CSGNavMessageHandler<CNavDestinationImport>::CSGNavMessageHandler();
template CSGNavMessageHandler<CNavDestinationImport>::CSGNavMessageHandler(CNavDestinationImport *target, Handler handler, int id);
template CSGNavMessageHandler<CNavDestinationImport>::~CSGNavMessageHandler();
template void CSGNavMessageHandler<CNavDestinationImport>::operator=(const CSGNavMessageHandler &other);
template void CHBList<CSGNavMessageHandler<CNavDestinationImport> >::insert(int index, int n, const CSGNavMessageHandler<CNavDestinationImport> *values);
template void CHBList<CSGNavMessageHandler<CNavDestinationImport> >::remove(int first, int last);

template CSGNavMessageHandler<CNavRouteClient>::CSGNavMessageHandler();
template CSGNavMessageHandler<CNavRouteClient>::CSGNavMessageHandler(CNavRouteClient *target, Handler handler, int id);
template CSGNavMessageHandler<CNavRouteClient>::~CSGNavMessageHandler();
template void CSGNavMessageHandler<CNavRouteClient>::operator=(const CSGNavMessageHandler &other);
template void CHBList<CSGNavMessageHandler<CNavRouteClient> >::insert(int index, int n, const CSGNavMessageHandler<CNavRouteClient> *values);
template void CHBList<CSGNavMessageHandler<CNavRouteClient> >::remove(int first, int last);
