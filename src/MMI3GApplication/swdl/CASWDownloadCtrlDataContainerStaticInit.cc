/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBMutex;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceGetInstance __asm__("d_09ce4814");
extern const char textGetInstance[] __asm__("s_095b8fc8");
extern const CHBTraceInfo traceCASWDownloadCtrlDataContainer __asm__("d_09ce4808");
extern const char textCASWDownloadCtrlDataContainer[] __asm__("s_095b9008");
extern const CHBTraceInfo traceDtorCASWDownloadCtrlDataContainer __asm__("d_09ce47fc");
extern const char textDtorCASWDownloadCtrlDataContainer[] __asm__("s_095b905c");
extern const CHBTraceInfo traceDeleteDeviceTable __asm__("d_09ce47f0");
extern const char textDeleteDeviceTable[] __asm__("s_095b90b4");
extern const CHBTraceInfo traceCheckNecessaryDevicesInDownloadMode __asm__("d_09ce47e4");
extern const char textCheckNecessaryDevicesInDownloadMode[] __asm__("s_095b90fc");
extern const CHBTraceInfo traceDumpDeviceTable __asm__("d_09ce47d8");
extern const char textDumpDeviceTable[] __asm__("s_095b9154");
extern const CHBTraceInfo traceGetNaviDialogText __asm__("d_09ce47cc");
extern const char textGetNaviDialogText[] __asm__("s_095b9198");
extern const CHBTraceInfo traceIsNaviDialogAcknowledge __asm__("d_09ce47c0");
extern const char textIsNaviDialogAcknowledge[] __asm__("s_095b91e0");
extern const CHBTraceInfo traceResetDevicesWithRestingError __asm__("d_09ce47b4");
extern const char textResetDevicesWithRestingError[] __asm__("s_095b922c");
extern const CHBTraceInfo traceSetRestingDevicesToError __asm__("d_09ce47a8");
extern const char textSetRestingDevicesToError[] __asm__("s_095b927c");
extern const CHBTraceInfo traceGetErrorDevicesString __asm__("d_09ce479c");
extern const char textGetErrorDevicesString[] __asm__("s_095b92c8");
extern const CHBTraceInfo traceGetNextDownloadDevice __asm__("d_09ce4790");
extern const char textGetNextDownloadDevice[] __asm__("s_095b9314");
extern const CHBTraceInfo traceDeleteServerNames __asm__("d_09ce4784");
extern const char textDeleteServerNames[] __asm__("s_095b9360");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09ce4778");
extern const char textProcessEvent[] __asm__("s_095b93a8");
extern const CHBTraceInfo traceProcessFileSystemEvent __asm__("d_09ce476c");
extern const char textProcessFileSystemEvent[] __asm__("s_095b93e8");
extern const CHBTraceInfo traceProcessCDFSOpenFinished __asm__("d_09ce4760");
extern const char textProcessCDFSOpenFinished[] __asm__("s_095b9434");
extern const CHBTraceInfo traceProcessFileError __asm__("d_09ce4754");
extern const char textProcessFileError[] __asm__("s_095b9480");
extern const CHBTraceInfo traceProcessCDFSStatus __asm__("d_09ce4748");
extern const char textProcessCDFSStatus[] __asm__("s_095b94c4");
extern const CHBTraceInfo traceProcessReadFinished __asm__("d_09ce473c");
extern const char textProcessReadFinished[] __asm__("s_095b950c");
extern const CHBTraceInfo traceProcessCheckCrc __asm__("d_09ce4730");
extern const char textProcessCheckCrc[] __asm__("s_095b9554");
extern const CHBTraceInfo traceContinueCheckCRC __asm__("d_09ce4724");
extern const char textContinueCheckCRC[] __asm__("s_095b9598");
extern const CHBTraceInfo traceResetDeviceID __asm__("d_09ce4718");
extern const char textResetDeviceID[] __asm__("s_095b95dc");
extern const CHBTraceInfo traceGetDeviceEntryEx __asm__("d_09ce470c");
extern const char textGetDeviceEntryEx[] __asm__("s_095b9620");
extern const CHBTraceInfo traceStartProcessMetaInfo __asm__("d_09ce4700");
extern const char textStartProcessMetaInfo[] __asm__("s_095b9664");
extern const CHBTraceInfo traceTellDownloadFinished __asm__("d_09ce46f4");
extern const char textTellDownloadFinished[] __asm__("s_095b96ac");
extern const CHBTraceInfo traceTellDeviceFinishedDownload __asm__("d_09ce46e8");
extern const char textTellDeviceFinishedDownload[] __asm__("s_095b96f4");
extern const CHBTraceInfo traceTellUpdateProgress __asm__("d_09ce46dc");
extern const char textTellUpdateProgress[] __asm__("s_095b9744");
extern const CHBTraceInfo traceTellNaviDownloadStart __asm__("d_09ce46d0");
extern const char textTellNaviDownloadStart[] __asm__("s_095b978c");
extern const CHBTraceInfo traceTellDeviceIsAlive __asm__("d_09ce46c4");
extern const char textTellDeviceIsAlive[] __asm__("s_095b97d8");
extern const CHBTraceInfo traceTellDeviceIsDead __asm__("d_09ce46b8");
extern const char textTellDeviceIsDead[] __asm__("s_095b9820");
extern const CHBTraceInfo traceTellDevicesNotReconnected __asm__("d_09ce46ac");
extern const char textTellDevicesNotReconnected[] __asm__("s_095b9864");
extern const CHBTraceInfo traceTellDevicesReconnected __asm__("d_09ce46a0");
extern const char textTellDevicesReconnected[] __asm__("s_095b98b4");
extern const CHBTraceInfo traceTellUpdateStartApplication __asm__("d_09ce4694");
extern const char textTellUpdateStartApplication[] __asm__("s_095b9900");
extern const CHBTraceInfo traceTellDownloadTerminated __asm__("d_09ce4688");
extern const char textTellDownloadTerminated[] __asm__("s_095b9950");
extern const CHBTraceInfo traceTellRingNotOK __asm__("d_09ce467c");
extern const char textTellRingNotOK[] __asm__("s_095b999c");
extern const CHBTraceInfo traceProcessMetaInfo __asm__("d_09ce4670");
extern const char textProcessMetaInfo[] __asm__("s_095b99e0");
extern const CHBTraceInfo traceGetMetaInfoEntry __asm__("d_09ce4664");
extern const char textGetMetaInfoEntry[] __asm__("s_095b9a24");
extern const CHBTraceInfo traceCheckMetaFileCRC __asm__("d_09ce4658");
extern const char textCheckMetaFileCRC[] __asm__("s_095b9a68");
extern const CHBTraceInfo traceCheckSignatureAndVariant __asm__("d_09ce464c");
extern const char textCheckSignatureAndVariant[] __asm__("s_095b9aac");
extern const CHBTraceInfo traceCheckRegion __asm__("d_09ce4640");
extern const char textCheckRegion[] __asm__("s_095b9af8");
extern const CHBTraceInfo traceUpdateDeviceTable __asm__("d_09ce4634");
extern const char textUpdateDeviceTable[] __asm__("s_095b9b38");
extern const CHBTraceInfo traceAdjustUpdateInfo __asm__("d_09ce4628");
extern const char textAdjustUpdateInfo[] __asm__("s_095b9b80");
extern const CHBTraceInfo traceChangeSelectionForNoExclusiveBoloUpdate __asm__("d_09ce461c");
extern const char textChangeSelectionForNoExclusiveBoloUpdate[] __asm__("s_095b9bc4");
extern const CHBTraceInfo traceUpdateModuleAmount __asm__("d_09ce4610");
extern const char textUpdateModuleAmount[] __asm__("s_095b9c20");
extern const CHBTraceInfo traceUpdateDeviceAmount __asm__("d_09ce4604");
extern const char textUpdateDeviceAmount[] __asm__("s_095b9c68");
extern const CHBTraceInfo traceGetNumOfServers __asm__("d_09ce45f8");
extern const char textGetNumOfServers[] __asm__("s_095b9cb0");
extern const CHBTraceInfo traceGetServerName __asm__("d_09ce45ec");
extern const char textGetServerName[] __asm__("s_095b9cf4");
extern const CHBTraceInfo traceSetCurrentServer __asm__("d_09ce45e0");
extern const char textSetCurrentServer[] __asm__("s_095b9d38");
extern const CHBTraceInfo traceSetFileSystem __asm__("d_09ce45d4");
extern const char textSetFileSystem[] __asm__("s_095b9d7c");
extern const CHBTraceInfo traceSetInstallationType __asm__("d_09ce45c8");
extern const char textSetInstallationType[] __asm__("s_095b9dc0");
extern const CHBTraceInfo traceUpdateCompatibilityInfo __asm__("d_09ce45bc");
extern const char textUpdateCompatibilityInfo[] __asm__("s_095b9e08");
extern const CHBTraceInfo traceGetInstallationType __asm__("d_09ce45b0");
extern const char textGetInstallationType[] __asm__("s_095b9e54");
extern const CHBTraceInfo traceGetMetaInfoEntryInternal __asm__("d_09ce45a4");
extern const char textGetMetaInfoEntryInternal[] __asm__("s_095b9e9c");
extern const CHBTraceInfo traceGetRelease __asm__("d_09ce4598");
extern const char textGetRelease[] __asm__("s_095b9ee8");
extern const CHBTraceInfo traceSetSelectedModule __asm__("d_09ce458c");
extern const char textSetSelectedModule[] __asm__("s_095b9f28");
extern const CHBTraceInfo traceGetSelectedModule __asm__("d_09ce4580");
extern const char textGetSelectedModule[] __asm__("s_095b9f70");
extern const CHBTraceInfo traceSetSelectedFile __asm__("d_09ce4574");
extern const char textSetSelectedFile[] __asm__("s_095b9fb8");
extern const CHBTraceInfo traceGetSelectedFile __asm__("d_09ce4568");
extern const char textGetSelectedFile[] __asm__("s_095b9ffc");
extern const CHBTraceInfo traceSetSelectedFileType __asm__("d_09ce455c");
extern const char textSetSelectedFileType[] __asm__("s_095ba040");
extern const CHBTraceInfo traceGetSelectedFileType __asm__("d_09ce4550");
extern const char textGetSelectedFileType[] __asm__("s_095ba088");
extern const CHBTraceInfo traceSetSelectedDevice __asm__("d_09ce4544");
extern const char textSetSelectedDevice[] __asm__("s_095ba0d0");
extern const CHBTraceInfo traceGetSelectedDevice __asm__("d_09ce4538");
extern const char textGetSelectedDevice[] __asm__("s_095ba118");
extern const CHBTraceInfo traceSetDownloadStartSelected __asm__("d_09ce452c");
extern const char textSetDownloadStartSelected[] __asm__("s_095ba160");
extern const CHBTraceInfo traceSetRestartSelectedInDeviceSelection __asm__("d_09ce4520");
extern const char textSetRestartSelectedInDeviceSelection[] __asm__("s_095ba1ac");
extern const CHBTraceInfo traceGetDownloadStartSelected __asm__("d_09ce4514");
extern const char textGetDownloadStartSelected[] __asm__("s_095ba204");
extern const CHBTraceInfo traceGetRestartSelectedInDeviceSelection __asm__("d_09ce4508");
extern const char textGetRestartSelectedInDeviceSelection[] __asm__("s_095ba250");
extern const CHBTraceInfo traceSetChooseSpeechSelected __asm__("d_09ce44fc");
extern const char textSetChooseSpeechSelected[] __asm__("s_095ba2a8");
extern const CHBTraceInfo traceGetChooseSpeechSelected __asm__("d_09ce44f0");
extern const char textGetChooseSpeechSelected[] __asm__("s_095ba2f4");
extern const CHBTraceInfo traceGetDeviceCount __asm__("d_09ce44e4");
extern const char textGetDeviceCount[] __asm__("s_095ba340");
extern const CHBTraceInfo traceGetDeviceName __asm__("d_09ce44d8");
extern const char textGetDeviceName[] __asm__("s_095ba384");
extern const CHBTraceInfo traceHasDeviceModules __asm__("d_09ce44cc");
extern const char textHasDeviceModules[] __asm__("s_095ba3c8");
extern const CHBTraceInfo traceGetHwInstance __asm__("d_09ce44c0");
extern const char textGetHwInstance[] __asm__("s_095ba40c");
extern const CHBTraceInfo traceGetNumberOfModules __asm__("d_09ce44b4");
extern const char textGetNumberOfModules[] __asm__("s_095ba450");
extern const CHBTraceInfo traceGetModuleName __asm__("d_09ce44a8");
extern const char textGetModuleName[] __asm__("s_095ba498");
extern const CHBTraceInfo traceGetModuleHwVersion __asm__("d_09ce449c");
extern const char textGetModuleHwVersion[] __asm__("s_095ba4dc");
extern const CHBTraceInfo traceGetApplicationName __asm__("d_09ce4490");
extern const char textGetApplicationName[] __asm__("s_095ba524");
extern const CHBTraceInfo traceGetBootloaderVersion __asm__("d_09ce4484");
extern const char textGetBootloaderVersion[] __asm__("s_095ba56c");
extern const CHBTraceInfo traceGetApplicationVersion __asm__("d_09ce4478");
extern const char textGetApplicationVersion[] __asm__("s_095ba5b4");
extern const CHBTraceInfo traceGetBootloaderNewVersion __asm__("d_09ce446c");
extern const char textGetBootloaderNewVersion[] __asm__("s_095ba600");
extern const CHBTraceInfo traceGetApplicationNewVersion __asm__("d_09ce4460");
extern const char textGetApplicationNewVersion[] __asm__("s_095ba64c");
extern const CHBTraceInfo traceGetBootloaderCurrentVersion __asm__("d_09ce4454");
extern const char textGetBootloaderCurrentVersion[] __asm__("s_095ba698");
extern const CHBTraceInfo traceGetApplicationCurrentVersion __asm__("d_09ce4448");
extern const char textGetApplicationCurrentVersion[] __asm__("s_095ba6e8");
extern const CHBTraceInfo traceGetNoExclusiveBoloUpdate __asm__("d_09ce443c");
extern const char textGetNoExclusiveBoloUpdate[] __asm__("s_095ba738");
extern const CHBTraceInfo traceHaveDevicesToUpdate __asm__("d_09ce4430");
extern const char textHaveDevicesToUpdate[] __asm__("s_095ba784");
extern const CHBTraceInfo traceHaveDangerousBoloUpdate __asm__("d_09ce4424");
extern const char textHaveDangerousBoloUpdate[] __asm__("s_095ba7cc");
extern const CHBTraceInfo traceGetDangerousBoloUpdate __asm__("d_09ce4418");
extern const char textGetDangerousBoloUpdate[] __asm__("s_095ba818");
extern const CHBTraceInfo traceGetDevicesWithDangerousBoloUpdates __asm__("d_09ce440c");
extern const char textGetDevicesWithDangerousBoloUpdates[] __asm__("s_095ba864");
extern const CHBTraceInfo traceTestForVersions __asm__("d_09ce4400");
extern const char textTestForVersions[] __asm__("s_095ba8bc");
extern const CHBTraceInfo traceGetApplicationUpdateSelected __asm__("d_09ce43f4");
extern const char textGetApplicationUpdateSelected[] __asm__("s_095ba900");
extern const CHBTraceInfo traceGetBootloaderUpdateSelected __asm__("d_09ce43e8");
extern const char textGetBootloaderUpdateSelected[] __asm__("s_095ba950");
extern const CHBTraceInfo traceSetApplicationUpdateSelected __asm__("d_09ce43dc");
extern const char textSetApplicationUpdateSelected[] __asm__("s_095ba9a0");
extern const CHBTraceInfo traceSetBootloaderUpdateSelected __asm__("d_09ce43d0");
extern const char textSetBootloaderUpdateSelected[] __asm__("s_095ba9f0");
extern const CHBTraceInfo traceGetDeviceCurrentLanguage __asm__("d_09ce43c4");
extern const char textGetDeviceCurrentLanguage[] __asm__("s_095baa40");
extern const CHBTraceInfo traceSetDeviceTargetLanguage __asm__("d_09ce43b8");
extern const char textSetDeviceTargetLanguage[] __asm__("s_095baa8c");
extern const CHBTraceInfo traceGetDeviceTargetLanguage __asm__("d_09ce43ac");
extern const char textGetDeviceTargetLanguage[] __asm__("s_095baad8");
extern const CHBTraceInfo traceSelectAllPossibleUpdateIfLanguageChanges __asm__("d_09ce43a0");
extern const char textSelectAllPossibleUpdateIfLanguageChanges[] __asm__("s_095bab24");
extern const CHBTraceInfo traceGetDeviceTargetLanguageString __asm__("d_09ce4394");
extern const char textGetDeviceTargetLanguageString[] __asm__("s_095bab80");
extern const CHBTraceInfo traceGetModuleAvailableLanguages __asm__("d_09ce4388");
extern const char textGetModuleAvailableLanguages[] __asm__("s_095babd4");
extern const CHBTraceInfo traceToggleFileSelection __asm__("d_09ce437c");
extern const char textToggleFileSelection[] __asm__("s_095bac24");
extern const CHBTraceInfo traceGetDeviceUpdateAmount __asm__("d_09ce4370");
extern const char textGetDeviceUpdateAmount[] __asm__("s_095bac6c");
extern const CHBTraceInfo traceGetModuleResult __asm__("d_09ce4364");
extern const char textGetModuleResult[] __asm__("s_095bacb8");
extern const CHBTraceInfo traceAbortReadingFromFS __asm__("d_09ce4358");
extern const char textAbortReadingFromFS[] __asm__("s_095bacfc");
extern const CHBTraceInfo traceResetFileSystemCalls __asm__("d_09ce434c");
extern const char textResetFileSystemCalls[] __asm__("s_095bad44");
extern const CHBTraceInfo traceOpenFile __asm__("d_09ce4340");
extern const char textOpenFile[] __asm__("s_095bad8c");
extern const CHBTraceInfo traceOpenSystemFile __asm__("d_09ce4334");
extern const char textOpenSystemFile[] __asm__("s_095badc8");
extern const CHBTraceInfo traceGetModuleIndex __asm__("d_09ce4328");
extern const char textGetModuleIndex[] __asm__("s_095bae0c");
extern const CHBTraceInfo traceCloseFile __asm__("d_09ce431c");
extern const char textCloseFile[] __asm__("s_095bae50");
extern const CHBTraceInfo traceGetFileSize __asm__("d_09ce4310");
extern const char textGetFileSize[] __asm__("s_095bae90");
extern const CHBTraceInfo traceGetBlockInternal __asm__("d_09ce4304");
extern const char textGetBlockInternal[] __asm__("s_095baed0");
extern const CHBTraceInfo traceGetBlock __asm__("d_09ce42f8");
extern const char textGetBlock[] __asm__("s_095baf14");
extern const CHBTraceInfo traceTellDeviceError __asm__("d_09ce42ec");
extern const char textTellDeviceError[] __asm__("s_095baf50");
extern const CHBTraceInfo traceReportSWDLContainerEvent __asm__("d_09ce42e0");
extern const char textReportSWDLContainerEvent[] __asm__("s_095baf94");
extern const CHBTraceInfo traceComputeDeviceCount __asm__("d_09ce42d4");
extern const char textComputeDeviceCount[] __asm__("s_095bafe0");
extern const CHBTraceInfo traceSaveSvmVersions __asm__("d_09ce42c8");
extern const char textSaveSvmVersions[] __asm__("s_095bb028");
extern const CHBTraceInfo traceGetDownloadDeviceCount __asm__("d_09ce42bc");
extern const char textGetDownloadDeviceCount[] __asm__("s_095bb06c");
extern const CHBTraceInfo traceSetRequestEndDownload __asm__("d_09ce42b0");
extern const char textSetRequestEndDownload[] __asm__("s_095bb0b8");
extern const CHBTraceInfo traceGetRequestEndDownload __asm__("d_09ce42a4");
extern const char textGetRequestEndDownload[] __asm__("s_095bb104");
extern const CHBTraceInfo traceSetTerminateDownload __asm__("d_09ce4298");
extern const char textSetTerminateDownload[] __asm__("s_095bb150");
extern const CHBTraceInfo traceGetTerminateDownload __asm__("d_09ce428c");
extern const char textGetTerminateDownload[] __asm__("s_095bb198");
extern const CHBTraceInfo traceGetDownloadDeviceDone __asm__("d_09ce4280");
extern const char textGetDownloadDeviceDone[] __asm__("s_095bb1e0");
extern const CHBTraceInfo traceGetDownloadSuccessCounts __asm__("d_09ce4274");
extern const char textGetDownloadSuccessCounts[] __asm__("s_095bb22c");
extern const CHBTraceInfo traceSetCurrentDeviceName __asm__("d_09ce4268");
extern const char textSetCurrentDeviceName[] __asm__("s_095bb278");
extern const CHBTraceInfo traceSetCurrentHWInstance __asm__("d_09ce425c");
extern const char textSetCurrentHWInstance[] __asm__("s_095bb2c0");
extern const CHBTraceInfo traceSetCurrentVersion __asm__("d_09ce4250");
extern const char textSetCurrentVersion[] __asm__("s_095bb308");
extern const CHBTraceInfo traceGetTargetVersion __asm__("d_09ce4244");
extern const char textGetTargetVersion[] __asm__("s_095bb350");
extern const CHBTraceInfo traceSetTargetVersion __asm__("d_09ce4238");
extern const char textSetTargetVersion[] __asm__("s_095bb394");
extern const CHBTraceInfo traceGetCurrentActivity __asm__("d_09ce422c");
extern const char textGetCurrentActivity[] __asm__("s_095bb3d8");
extern const CHBTraceInfo traceGetError __asm__("d_09ce4220");
extern const char textGetError[] __asm__("s_095bb420");
extern const CHBTraceInfo traceGetSystemFromCD __asm__("d_09ce4214");
extern const char textGetSystemFromCD[] __asm__("s_095bb45c");
extern const CHBTraceInfo traceGetRegionsFromCD __asm__("d_09ce4208");
extern const char textGetRegionsFromCD[] __asm__("s_095bb4a0");
extern const CHBTraceInfo traceGetRegionOfSystem __asm__("d_09ce41fc");
extern const char textGetRegionOfSystem[] __asm__("s_095bb4e4");
extern const CHBTraceInfo traceGetVariantsFromCD __asm__("d_09ce41f0");
extern const char textGetVariantsFromCD[] __asm__("s_095bb52c");
extern const CHBTraceInfo traceGetParserErrorLine __asm__("d_09ce41e4");
extern const char textGetParserErrorLine[] __asm__("s_095bb574");
extern const CHBTraceInfo traceUpdateServerNames __asm__("d_09ce41d8");
extern const char textUpdateServerNames[] __asm__("s_095bb5bc");
extern const CHBTraceInfo traceDeleteDynamicAllocatedStorage __asm__("d_09ce41cc");
extern const char textDeleteDynamicAllocatedStorage[] __asm__("s_095bb604");
extern const CHBTraceInfo traceIsVersionForOneDeviceNOK __asm__("d_09ce41c0");
extern const char textIsVersionForOneDeviceNOK[] __asm__("s_095bb658");
extern const CHBTraceInfo traceCheckForSucceededStartApplication __asm__("d_09ce41b4");
extern const char textCheckForSucceededStartApplication[] __asm__("s_095bb6a4");
extern const CHBTraceInfo traceSetDeviceInfo __asm__("d_09ce41a8");
extern const char textSetDeviceInfo[] __asm__("s_095bb6fc");
extern const CHBTraceInfo traceCheckForDevicePotentiallyRunningInBootloader __asm__("d_09ce419c");
extern const char textCheckForDevicePotentiallyRunningInBootloader[] __asm__("s_095bb740");
extern const CHBTraceInfo traceGetSummaryTable __asm__("d_09ce4190");
extern const char textGetSummaryTable[] __asm__("s_095bb7a0");
extern const CHBTraceInfo traceRebootMmi __asm__("d_09ce4184");
extern const char textRebootMmi[] __asm__("s_095bb7e4");
extern const CHBTraceInfo traceGetNaviControlIsShown __asm__("d_09ce4178");
extern const char textGetNaviControlIsShown[] __asm__("s_095bb824");
extern const CHBTraceInfo traceSetNaviControlIsShown __asm__("d_09ce416c");
extern const char textSetNaviControlIsShown[] __asm__("s_095bb870");
extern const CHBTraceInfo traceString2LangEnum __asm__("d_09ce4160");
extern const char textString2LangEnum[] __asm__("s_095bb8bc");
extern const CHBTraceInfo traceRemoveLeadingZeroFromCRC __asm__("d_09ce4154");
extern const char textRemoveLeadingZeroFromCRC[] __asm__("s_095bb900");
extern const CHBTraceInfo traceCheckDelayDownloadAvailable __asm__("d_09ce4148");
extern const char textCheckDelayDownloadAvailable[] __asm__("s_095bb94c");
extern const CHBTraceInfo traceRunningTornado __asm__("d_09ce413c");
extern const char textRunningTornado[] __asm__("s_095bb99c");
extern const CHBTraceInfo traceOverwriteBsp __asm__("d_09ce4130");
extern const char textOverwriteBsp[] __asm__("s_095bb9e0");
extern const CHBTraceInfo traceResetStateOfDevices __asm__("d_09ce4124");
extern const char textResetStateOfDevices[] __asm__("s_095bba20");
extern const CHBTraceInfo traceSendingStartAppAfterDetectingUnfinishedDL __asm__("d_09ce4118");
extern const char textSendingStartAppAfterDetectingUnfinishedDL[] __asm__("s_095bba68");
extern const CHBTraceInfo traceIsSendingStartAppAfterDetectingUnfinishedDLActive __asm__("d_09ce410c");
extern const char textIsSendingStartAppAfterDetectingUnfinishedDLActive[] __asm__("s_095bbac8");
extern const CHBTraceInfo traceIsSendingStartAppAfterDetectingUnfinishedDLDisabled __asm__("d_09ce4100");
extern const char textIsSendingStartAppAfterDetectingUnfinishedDLDisabled[] __asm__("s_095bbb30");
extern const CHBTraceInfo traceDisableSendingStartAppAfterDetectingUnfinishedDL __asm__("d_09ce40f4");
extern const char textDisableSendingStartAppAfterDetectingUnfinishedDL[] __asm__("s_095bbb98");
extern const CHBTraceInfo traceSetSelectedSummaryDeviceName __asm__("d_09ce40e8");
extern const char textSetSelectedSummaryDeviceName[] __asm__("s_095bbbfc");
extern const CHBTraceInfo traceSetSelectedSummaryHWInstance __asm__("d_09ce40dc");
extern const char textSetSelectedSummaryHWInstance[] __asm__("s_095bbc4c");
extern const CHBTraceInfo traceGetSelectedSummaryDeviceName __asm__("d_09ce40d0");
extern const char textGetSelectedSummaryDeviceName[] __asm__("s_095bbc9c");
extern const CHBTraceInfo traceGetSelectedSummaryHWInstance __asm__("d_09ce40c4");
extern const char textGetSelectedSummaryHWInstance[] __asm__("s_095bbcec");
extern const CHBTraceInfo traceGetSelectedSummaryRetry __asm__("d_09ce40b8");
extern const char textGetSelectedSummaryRetry[] __asm__("s_095bbd3c");
extern const CHBTraceInfo traceSetSelectedSummaryReboot __asm__("d_09ce40ac");
extern const char textSetSelectedSummaryReboot[] __asm__("s_095bbd88");
extern const CHBTraceInfo traceGetSelectedSummaryDevice __asm__("d_09ce40a0");
extern const char textGetSelectedSummaryDevice[] __asm__("s_095bbdd4");
extern const CHBTraceInfo traceIncreaseRetryCounter __asm__("d_09ce4094");
extern const char textIncreaseRetryCounter[] __asm__("s_095bbe20");
extern const CHBTraceInfo traceGetRetryCounter __asm__("d_09ce4088");
extern const char textGetRetryCounter[] __asm__("s_095bbe68");
extern const CHBTraceInfo traceGetCurrentErrorInfo __asm__("d_09ce407c");
extern const char textGetCurrentErrorInfo[] __asm__("s_095bbeac");
extern const CHBTraceInfo traceSetSelectedSummaryRetry __asm__("d_09ce4070");
extern const char textSetSelectedSummaryRetry[] __asm__("s_095bbef4");
extern const CHBTraceInfo traceSelectFailedUpdateForFile __asm__("d_09ce4064");
extern const char textSelectFailedUpdateForFile[] __asm__("s_095bbf40");
extern const CHBTraceInfo traceGetSelectedSummaryReboot __asm__("d_09ce4058");
extern const char textGetSelectedSummaryReboot[] __asm__("s_095bbf90");
extern const CHBTraceInfo traceSetSelectedSummaryDevice __asm__("d_09ce404c");
extern const char textSetSelectedSummaryDevice[] __asm__("s_095bbfdc");
extern const CHBTraceInfo traceSetCurrentErrorInfo __asm__("d_09ce4040");
extern const char textSetCurrentErrorInfo[] __asm__("s_095bc028");
extern const CHBTraceInfo traceIsDisableFlashProtection __asm__("d_09ce4034");
extern const char textIsDisableFlashProtection[] __asm__("s_095bc070");
extern const CHBTraceInfo traceGetEnableUserDefinedMode __asm__("d_09ce4028");
extern const char textGetEnableUserDefinedMode[] __asm__("s_095bc0bc");
extern const CHBTraceInfo traceAddTests __asm__("d_09ce401c");
extern const char textAddTests[] __asm__("s_095bc108");
extern const CHBTraceInfo traceTestInitProcess __asm__("d_09ce4010");
extern const char textTestInitProcess[] __asm__("s_095bc144");
extern const CHBTraceInfo traceTestStartProcessMetaInfo1 __asm__("d_09ce4004");
extern const char textTestStartProcessMetaInfo1[] __asm__("s_095bc188");
extern const CHBTraceInfo traceTestStartProcessMetaInfo2 __asm__("d_09ce3ff8");
extern const char textTestStartProcessMetaInfo2[] __asm__("s_095bc1d8");
extern const CHBTraceInfo traceTestStartProcessMetaInfo3 __asm__("d_09ce3fec");
extern const char textTestStartProcessMetaInfo3[] __asm__("s_095bc228");
extern const CHBTraceInfo traceRunTest __asm__("d_09ce3fe0");
extern const char textRunTest[] __asm__("s_095bc278");
extern const CHBTraceInfo traceTestRunning __asm__("d_09ce3fd4");
extern const char textTestRunning[] __asm__("s_095bc2b4");
extern const CHBTraceInfo traceRegisterTestRun __asm__("d_09ce3fc8");
extern const char textRegisterTestRun[] __asm__("s_095bc2f4");
extern const CHBTraceInfo traceDeregisterTestRun __asm__("d_09ce3fbc");
extern const char textDeregisterTestRun[] __asm__("s_095bc338");
extern const CHBTraceInfo traceSaveAutoStartOptions __asm__("d_09ce3fb0");
extern const char textSaveAutoStartOptions[] __asm__("s_095bc380");
extern const CHBTraceInfo traceSetNaviDialogText __asm__("d_09ce3fa4");
extern const char textSetNaviDialogText[] __asm__("s_095bc3c8");
extern const CHBTraceInfo traceSetNaviDialogAcknowledge __asm__("d_09ce3f98");
extern const char textSetNaviDialogAcknowledge[] __asm__("s_095bc410");
extern const CHBTraceInfo traceSetOneDisconnectedDeviceToError __asm__("d_09ce3f8c");
extern const char textSetOneDisconnectedDeviceToError[] __asm__("s_095bc45c");
extern const CHBTraceInfo traceProcessCRBTimerEvent __asm__("d_09ce3f80");
extern const char textProcessCRBTimerEvent[] __asm__("s_095bc4b0");
extern const CHBTraceInfo traceEnterSwdlMenu __asm__("d_09ce3f74");
extern const char textEnterSwdlMenu[] __asm__("s_095bc4f8");
extern const CHBTraceInfo traceStopVirtualCDOrRepeatedUpdate __asm__("d_09ce3f68");
extern const char textStopVirtualCDOrRepeatedUpdate[] __asm__("s_095bc53c");
extern const CHBTraceInfo traceCheckForVirtualCDOrRepeatedUpdateStopped __asm__("d_09ce3f5c");
extern const char textCheckForVirtualCDOrRepeatedUpdateStopped[] __asm__("s_095bc590");
extern const CHBTraceInfo traceCheckForDevicePotentiallyRunningInBootloaderCheckingDLState __asm__("d_09ce3f50");
extern const char textCheckForDevicePotentiallyRunningInBootloaderCheckingDLState[] __asm__("s_095bc5ec");
extern const CHBTraceInfo traceStartCheckCRC __asm__("d_09ce3f44");
extern const char textStartCheckCRC[] __asm__("s_095bc65c");
extern const CHBTraceInfo traceCheckForDevicePotentiallyRunningInBootloaderCheckingDeviceDescription __asm__("d_09ce3f38");
extern const char textCheckForDevicePotentiallyRunningInBootloaderCheckingDeviceDescription[] __asm__("s_095bc6a0");
extern const CHBTraceInfo traceSetDeviceHelper __asm__("d_09ce3f2c");
extern const char textSetDeviceHelper[] __asm__("s_095bc71c");
extern const CHBTraceInfo traceGetIncompleteDLDetails __asm__("d_09ce3f20");
extern const char textGetIncompleteDLDetails[] __asm__("s_095bc760");
extern const CHBTraceInfo traceGetTransferEepromFilesOverMostFlagFileName __asm__("d_09ce3f14");
extern const char textGetTransferEepromFilesOverMostFlagFileName[] __asm__("s_095bc7ac");
extern const CHBTraceInfo traceGetAutoStartSwdlFlagFileName __asm__("d_09ce3f08");
extern const char textGetAutoStartSwdlFlagFileName[] __asm__("s_095bc80c");
extern const CHBTraceInfo traceGetVirtualCDsFlagFileName __asm__("d_09ce3efc");
extern const char textGetVirtualCDsFlagFileName[] __asm__("s_095bc85c");
extern const CHBTraceInfo traceGetRestartVirtualCDsFlagFileName __asm__("d_09ce3ef0");
extern const char textGetRestartVirtualCDsFlagFileName[] __asm__("s_095bc8ac");
extern const CHBTraceInfo traceGetServerFlagFileName __asm__("d_09ce3ee4");
extern const char textGetServerFlagFileName[] __asm__("s_095bc900");
extern const CHBTraceInfo traceCheckForFlagFilesAndStartTimersAfterRestart __asm__("d_09ce3ed8");
extern const char textCheckForFlagFilesAndStartTimersAfterRestart[] __asm__("s_095bc94c");
extern const CHBTraceInfo traceCheckForRestartVirtualCDsInFfs __asm__("d_09ce3ecc");
extern const char textCheckForRestartVirtualCDsInFfs[] __asm__("s_095bc9ac");
extern const CHBTraceInfo traceCheckForRepeatCounterinFfs __asm__("d_09ce3ec0");
extern const char textCheckForRepeatCounterinFfs[] __asm__("s_095bca00");
extern const CHBTraceInfo traceRemoveFileHelper __asm__("d_09ce3eb4");
extern const char textRemoveFileHelper[] __asm__("s_095bca50");
extern const CHBTraceInfo traceUpdateModuleEntryForBootloader __asm__("d_09ce3ea8");
extern const char textUpdateModuleEntryForBootloader[] __asm__("s_095bca94");
extern const CHBTraceInfo traceUpdateModuleEntryForApplication __asm__("d_09ce3e9c");
extern const char textUpdateModuleEntryForApplication[] __asm__("s_095bcae8");
extern const CHBTraceInfo traceUpdateModuleEntry __asm__("d_09ce3e90");
extern const char textUpdateModuleEntry[] __asm__("s_095bcb3c");
extern const CHBTraceInfo traceGetUpdateAmountString __asm__("d_09ce3e84");
extern const char textGetUpdateAmountString[] __asm__("s_095bcb84");
extern const CHBTraceInfo traceGetModuleResultString __asm__("d_09ce3e78");
extern const char textGetModuleResultString[] __asm__("s_095bcbd0");
extern const CHBTraceInfo traceResetTotalResult __asm__("d_09ce3e6c");
extern const char textResetTotalResult[] __asm__("s_095bcc1c");
extern const CHBTraceInfo traceAddResultOfModule __asm__("d_09ce3e60");
extern const char textAddResultOfModule[] __asm__("s_095bcc60");
extern const CHBTraceInfo traceGetTotalResult __asm__("d_09ce3e54");
extern const char textGetTotalResult[] __asm__("s_095bcca8");
extern const CHBTraceInfo traceUseTransparentDecompression __asm__("d_09ce3e48");
extern const char textUseTransparentDecompression[] __asm__("s_095bccec");
extern const CHBTraceInfo traceReadDataFromStream __asm__("d_09ce3e3c");
extern const char textReadDataFromStream[] __asm__("s_095bcd3c");
extern const CHBTraceInfo traceContinueRepositioningFromStream __asm__("d_09ce3e30");
extern const char textContinueRepositioningFromStream[] __asm__("s_095bcd84");
extern const CHBTraceInfo traceDeleteCache __asm__("d_09ce3e24");
extern const char textDeleteCache[] __asm__("s_095bcdd8");
extern const CHBTraceInfo traceSetMMISimulationFilesMissing __asm__("d_09ce3e18");
extern const char textSetMMISimulationFilesMissing[] __asm__("s_095bce18");
extern const CHBTraceInfo traceAreMMISimulationFilesMissing __asm__("d_09ce3e0c");
extern const char textAreMMISimulationFilesMissing[] __asm__("s_095bce68");
extern const CHBTraceInfo traceGetShortSummaryOfUpdates __asm__("d_09ce3e00");
extern const char textGetShortSummaryOfUpdates[] __asm__("s_095bceb8");
extern const CHBTraceInfo traceGetCurrentMetafileCRC __asm__("d_09ce3df4");
extern const char textGetCurrentMetafileCRC[] __asm__("s_095bcf04");
extern const CHBTraceInfo traceGetCommonSectionCausedManagerVersionConflict __asm__("d_09ce3de8");
extern const char textGetCommonSectionCausedManagerVersionConflict[] __asm__("s_095bcf50");
extern const CHBTraceInfo traceGetDeviceCausedManagerVersionConflict __asm__("d_09ce3ddc");
extern const char textGetDeviceCausedManagerVersionConflict[] __asm__("s_095bcfb0");
extern const CHBTraceInfo traceGetRequestedManagerVersionCausingConflict __asm__("d_09ce3dd0");
extern const char textGetRequestedManagerVersionCausingConflict[] __asm__("s_095bd00c");
extern const CHBTraceInfo traceGetCurrentManagerVersion __asm__("d_09ce3dc4");
extern const char textGetCurrentManagerVersion[] __asm__("s_095bd06c");
extern const CHBTraceInfo traceIsRequestedManagerVersionAvailable __asm__("d_09ce3db8");
extern const char textIsRequestedManagerVersionAvailable[] __asm__("s_095bd0b8");
extern const CHBTraceInfo traceCheckRequestOfManagerVersion __asm__("d_09ce3dac");
extern const char textCheckRequestOfManagerVersion[] __asm__("s_095bd110");
extern const CHBTraceInfo traceGetTickDateTime __asm__("d_09ce3da0");
extern const char textGetTickDateTime[] __asm__("s_095bd160");
extern const CHBTraceInfo traceGetTickTime __asm__("d_09ce3d94");
extern const char textGetTickTime[] __asm__("s_095bd1a4");
extern const CHBTraceInfo traceIsClockValid __asm__("d_09ce3d88");
extern const char textIsClockValid[] __asm__("s_095bd1e4");
extern const CHBTraceInfo traceGetCurrentDateTimeString __asm__("d_09ce3d7c");
extern const char textGetCurrentDateTimeString[] __asm__("s_095bd224");
extern const CHBTraceInfo traceGetCurrentTimeString __asm__("d_09ce3d70");
extern const char textGetCurrentTimeString[] __asm__("s_095bd270");
extern const CHBTraceInfo traceFindSourceTagForEepromUpdate __asm__("d_09ce3d64");
extern const char textFindSourceTagForEepromUpdate[] __asm__("s_095bd2b8");
extern const CHBTraceInfo traceGetDeviceTable __asm__("d_09ce3d58");
extern const char textGetDeviceTable[] __asm__("s_095bd308");
extern const CHBTraceInfo traceIsVirtualCDActive __asm__("d_09ce3d4c");
extern const char textIsVirtualCDActive[] __asm__("s_095bd34c");
extern const CHBTraceInfo traceIsAutoStartSwdlActive __asm__("d_09ce3d40");
extern const char textIsAutoStartSwdlActive[] __asm__("s_095bd394");
extern const CHBTraceInfo traceCreateLogDir __asm__("d_09ce3d34");
extern const char textCreateLogDir[] __asm__("s_095bd3e0");
extern const CHBTraceInfo traceInitVirtualCDIndexFlagFile __asm__("d_09ce3d28");
extern const char textInitVirtualCDIndexFlagFile[] __asm__("s_095bd420");
extern const CHBTraceInfo traceInitTransferEepromFilesAfterRestartFlagFile __asm__("d_09ce3d1c");
extern const char textInitTransferEepromFilesAfterRestartFlagFile[] __asm__("s_095bd470");
extern const CHBTraceInfo traceInitRestartVirtualCDFlagFile __asm__("d_09ce3d10");
extern const char textInitRestartVirtualCDFlagFile[] __asm__("s_095bd4d0");
extern const CHBTraceInfo traceUnlockForBeckerStaff __asm__("d_09ce3d04");
extern const char textUnlockForBeckerStaff[] __asm__("s_095bd520");
extern const CHBTraceInfo traceIsUnlockedForBeckerStaff __asm__("d_09ce3cf8");
extern const char textIsUnlockedForBeckerStaff[] __asm__("s_095bd568");
extern const CHBTraceInfo traceIncrementVirtualCDCounter __asm__("d_09ce3cec");
extern const char textIncrementVirtualCDCounter[] __asm__("s_095bd5b4");
extern const CHBTraceInfo traceIncrementRepeatCounter __asm__("d_09ce3ce0");
extern const char textIncrementRepeatCounter[] __asm__("s_095bd604");
extern const CHBTraceInfo traceInitRepeatCounter __asm__("d_09ce3cd4");
extern const char textInitRepeatCounter[] __asm__("s_095bd650");
extern const CHBTraceInfo traceGetRepeatCounterFileName __asm__("d_09ce3cc8");
extern const char textGetRepeatCounterFileName[] __asm__("s_095bd698");
extern const CHBTraceInfo traceRebootSystem __asm__("d_09ce3cbc");
extern const char textRebootSystem[] __asm__("s_095bd6e4");
extern const CHBTraceInfo traceGetStringOfInt32 __asm__("d_09ce3cb0");
extern const char textGetStringOfInt32[] __asm__("s_095bd724");
extern const CHBTraceInfo traceSetFlashTimeout __asm__("d_09ce3ca4");
extern const char textSetFlashTimeout[] __asm__("s_095bd768");
extern const CHBTraceInfo traceSetLameClientsAsIgnoredDevices __asm__("d_09ce3c98");
extern const char textSetLameClientsAsIgnoredDevices[] __asm__("s_095bd7ac");
extern const CHBTraceInfo traceSaveCounter __asm__("d_09ce3c8c");
extern const char textSaveCounter[] __asm__("s_095bd800");
extern const CHBTraceInfo traceIsDeviceNeededForUpdate __asm__("d_09ce3c80");
extern const char textIsDeviceNeededForUpdate[] __asm__("s_095bd840");
extern const CHBTraceInfo traceGetFpgaVersion __asm__("d_09ce3c74");
extern const char textGetFpgaVersion[] __asm__("s_095bd88c");
extern const CHBTraceInfo traceGetEmergencyIfsVersion __asm__("d_09ce3c68");
extern const char textGetEmergencyIfsVersion[] __asm__("s_095bd8d0");
extern const CHBTraceInfo traceGetStringOfErrorCode __asm__("d_09ce3c5c");
extern const char textGetStringOfErrorCode[] __asm__("s_095bd91c");
extern const CHBTraceInfo traceSetSummaryForAllDevices __asm__("d_09ce3c50");
extern const char textSetSummaryForAllDevices[] __asm__("s_095bd964");
extern const CHBTraceInfo traceGetSummaryForAllDevices __asm__("d_09ce3c44");
extern const char textGetSummaryForAllDevices[] __asm__("s_095bd9b0");
extern const CHBTraceInfo traceVersion2String __asm__("d_09ce3c38");
extern const char textVersion2String[] __asm__("s_095bd9fc");
extern CHBMutex mutex __asm__("d_09ce3c30");

void staticInitASWDownloadCtrlDataContainer(int initialize, int priority) __asm__("FUN_08683834");

void staticInitASWDownloadCtrlDataContainer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetInstance, textGetInstance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCASWDownloadCtrlDataContainer, textCASWDownloadCtrlDataContainer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDtorCASWDownloadCtrlDataContainer, textDtorCASWDownloadCtrlDataContainer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDeleteDeviceTable, textDeleteDeviceTable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckNecessaryDevicesInDownloadMode, textCheckNecessaryDevicesInDownloadMode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDumpDeviceTable, textDumpDeviceTable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetNaviDialogText, textGetNaviDialogText);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsNaviDialogAcknowledge, textIsNaviDialogAcknowledge);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResetDevicesWithRestingError, textResetDevicesWithRestingError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRestingDevicesToError, textSetRestingDevicesToError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetErrorDevicesString, textGetErrorDevicesString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetNextDownloadDevice, textGetNextDownloadDevice);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDeleteServerNames, textDeleteServerNames);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessFileSystemEvent, textProcessFileSystemEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessCDFSOpenFinished, textProcessCDFSOpenFinished);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessFileError, textProcessFileError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessCDFSStatus, textProcessCDFSStatus);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessReadFinished, textProcessReadFinished);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessCheckCrc, textProcessCheckCrc);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceContinueCheckCRC, textContinueCheckCRC);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResetDeviceID, textResetDeviceID);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceEntryEx, textGetDeviceEntryEx);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartProcessMetaInfo, textStartProcessMetaInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellDownloadFinished, textTellDownloadFinished);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellDeviceFinishedDownload, textTellDeviceFinishedDownload);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellUpdateProgress, textTellUpdateProgress);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellNaviDownloadStart, textTellNaviDownloadStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellDeviceIsAlive, textTellDeviceIsAlive);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellDeviceIsDead, textTellDeviceIsDead);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellDevicesNotReconnected, textTellDevicesNotReconnected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellDevicesReconnected, textTellDevicesReconnected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellUpdateStartApplication, textTellUpdateStartApplication);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellDownloadTerminated, textTellDownloadTerminated);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellRingNotOK, textTellRingNotOK);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessMetaInfo, textProcessMetaInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetMetaInfoEntry, textGetMetaInfoEntry);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckMetaFileCRC, textCheckMetaFileCRC);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckSignatureAndVariant, textCheckSignatureAndVariant);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckRegion, textCheckRegion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateDeviceTable, textUpdateDeviceTable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceAdjustUpdateInfo, textAdjustUpdateInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceChangeSelectionForNoExclusiveBoloUpdate, textChangeSelectionForNoExclusiveBoloUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateModuleAmount, textUpdateModuleAmount);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateDeviceAmount, textUpdateDeviceAmount);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetNumOfServers, textGetNumOfServers);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetServerName, textGetServerName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetCurrentServer, textSetCurrentServer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetFileSystem, textSetFileSystem);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetInstallationType, textSetInstallationType);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateCompatibilityInfo, textUpdateCompatibilityInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetInstallationType, textGetInstallationType);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetMetaInfoEntryInternal, textGetMetaInfoEntryInternal);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRelease, textGetRelease);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedModule, textSetSelectedModule);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedModule, textGetSelectedModule);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedFile, textSetSelectedFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedFile, textGetSelectedFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedFileType, textSetSelectedFileType);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedFileType, textGetSelectedFileType);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedDevice, textSetSelectedDevice);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedDevice, textGetSelectedDevice);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetDownloadStartSelected, textSetDownloadStartSelected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRestartSelectedInDeviceSelection, textSetRestartSelectedInDeviceSelection);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDownloadStartSelected, textGetDownloadStartSelected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRestartSelectedInDeviceSelection, textGetRestartSelectedInDeviceSelection);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetChooseSpeechSelected, textSetChooseSpeechSelected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetChooseSpeechSelected, textGetChooseSpeechSelected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceCount, textGetDeviceCount);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceName, textGetDeviceName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHasDeviceModules, textHasDeviceModules);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetHwInstance, textGetHwInstance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetNumberOfModules, textGetNumberOfModules);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetModuleName, textGetModuleName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetModuleHwVersion, textGetModuleHwVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetApplicationName, textGetApplicationName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetBootloaderVersion, textGetBootloaderVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetApplicationVersion, textGetApplicationVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetBootloaderNewVersion, textGetBootloaderNewVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetApplicationNewVersion, textGetApplicationNewVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetBootloaderCurrentVersion, textGetBootloaderCurrentVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetApplicationCurrentVersion, textGetApplicationCurrentVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetNoExclusiveBoloUpdate, textGetNoExclusiveBoloUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHaveDevicesToUpdate, textHaveDevicesToUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHaveDangerousBoloUpdate, textHaveDangerousBoloUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDangerousBoloUpdate, textGetDangerousBoloUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDevicesWithDangerousBoloUpdates, textGetDevicesWithDangerousBoloUpdates);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTestForVersions, textTestForVersions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetApplicationUpdateSelected, textGetApplicationUpdateSelected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetBootloaderUpdateSelected, textGetBootloaderUpdateSelected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetApplicationUpdateSelected, textSetApplicationUpdateSelected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetBootloaderUpdateSelected, textSetBootloaderUpdateSelected);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceCurrentLanguage, textGetDeviceCurrentLanguage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetDeviceTargetLanguage, textSetDeviceTargetLanguage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceTargetLanguage, textGetDeviceTargetLanguage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSelectAllPossibleUpdateIfLanguageChanges, textSelectAllPossibleUpdateIfLanguageChanges);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceTargetLanguageString, textGetDeviceTargetLanguageString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetModuleAvailableLanguages, textGetModuleAvailableLanguages);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceToggleFileSelection, textToggleFileSelection);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceUpdateAmount, textGetDeviceUpdateAmount);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetModuleResult, textGetModuleResult);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceAbortReadingFromFS, textAbortReadingFromFS);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResetFileSystemCalls, textResetFileSystemCalls);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOpenFile, textOpenFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOpenSystemFile, textOpenSystemFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetModuleIndex, textGetModuleIndex);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCloseFile, textCloseFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetFileSize, textGetFileSize);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetBlockInternal, textGetBlockInternal);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetBlock, textGetBlock);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTellDeviceError, textTellDeviceError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReportSWDLContainerEvent, textReportSWDLContainerEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceComputeDeviceCount, textComputeDeviceCount);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSaveSvmVersions, textSaveSvmVersions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDownloadDeviceCount, textGetDownloadDeviceCount);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRequestEndDownload, textSetRequestEndDownload);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRequestEndDownload, textGetRequestEndDownload);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetTerminateDownload, textSetTerminateDownload);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetTerminateDownload, textGetTerminateDownload);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDownloadDeviceDone, textGetDownloadDeviceDone);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDownloadSuccessCounts, textGetDownloadSuccessCounts);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetCurrentDeviceName, textSetCurrentDeviceName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetCurrentHWInstance, textSetCurrentHWInstance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetCurrentVersion, textSetCurrentVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetTargetVersion, textGetTargetVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetTargetVersion, textSetTargetVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetCurrentActivity, textGetCurrentActivity);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetError, textGetError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSystemFromCD, textGetSystemFromCD);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRegionsFromCD, textGetRegionsFromCD);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRegionOfSystem, textGetRegionOfSystem);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetVariantsFromCD, textGetVariantsFromCD);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetParserErrorLine, textGetParserErrorLine);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateServerNames, textUpdateServerNames);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDeleteDynamicAllocatedStorage, textDeleteDynamicAllocatedStorage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsVersionForOneDeviceNOK, textIsVersionForOneDeviceNOK);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckForSucceededStartApplication, textCheckForSucceededStartApplication);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetDeviceInfo, textSetDeviceInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckForDevicePotentiallyRunningInBootloader, textCheckForDevicePotentiallyRunningInBootloader);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSummaryTable, textGetSummaryTable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRebootMmi, textRebootMmi);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetNaviControlIsShown, textGetNaviControlIsShown);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetNaviControlIsShown, textSetNaviControlIsShown);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceString2LangEnum, textString2LangEnum);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRemoveLeadingZeroFromCRC, textRemoveLeadingZeroFromCRC);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckDelayDownloadAvailable, textCheckDelayDownloadAvailable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRunningTornado, textRunningTornado);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOverwriteBsp, textOverwriteBsp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResetStateOfDevices, textResetStateOfDevices);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendingStartAppAfterDetectingUnfinishedDL, textSendingStartAppAfterDetectingUnfinishedDL);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsSendingStartAppAfterDetectingUnfinishedDLActive, textIsSendingStartAppAfterDetectingUnfinishedDLActive);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsSendingStartAppAfterDetectingUnfinishedDLDisabled, textIsSendingStartAppAfterDetectingUnfinishedDLDisabled);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDisableSendingStartAppAfterDetectingUnfinishedDL, textDisableSendingStartAppAfterDetectingUnfinishedDL);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedSummaryDeviceName, textSetSelectedSummaryDeviceName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedSummaryHWInstance, textSetSelectedSummaryHWInstance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedSummaryDeviceName, textGetSelectedSummaryDeviceName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedSummaryHWInstance, textGetSelectedSummaryHWInstance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedSummaryRetry, textGetSelectedSummaryRetry);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedSummaryReboot, textSetSelectedSummaryReboot);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedSummaryDevice, textGetSelectedSummaryDevice);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIncreaseRetryCounter, textIncreaseRetryCounter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRetryCounter, textGetRetryCounter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetCurrentErrorInfo, textGetCurrentErrorInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedSummaryRetry, textSetSelectedSummaryRetry);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSelectFailedUpdateForFile, textSelectFailedUpdateForFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSelectedSummaryReboot, textGetSelectedSummaryReboot);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSelectedSummaryDevice, textSetSelectedSummaryDevice);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetCurrentErrorInfo, textSetCurrentErrorInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsDisableFlashProtection, textIsDisableFlashProtection);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetEnableUserDefinedMode, textGetEnableUserDefinedMode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceAddTests, textAddTests);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTestInitProcess, textTestInitProcess);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTestStartProcessMetaInfo1, textTestStartProcessMetaInfo1);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTestStartProcessMetaInfo2, textTestStartProcessMetaInfo2);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTestStartProcessMetaInfo3, textTestStartProcessMetaInfo3);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRunTest, textRunTest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTestRunning, textTestRunning);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRegisterTestRun, textRegisterTestRun);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDeregisterTestRun, textDeregisterTestRun);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSaveAutoStartOptions, textSaveAutoStartOptions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetNaviDialogText, textSetNaviDialogText);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetNaviDialogAcknowledge, textSetNaviDialogAcknowledge);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetOneDisconnectedDeviceToError, textSetOneDisconnectedDeviceToError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessCRBTimerEvent, textProcessCRBTimerEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceEnterSwdlMenu, textEnterSwdlMenu);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStopVirtualCDOrRepeatedUpdate, textStopVirtualCDOrRepeatedUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckForVirtualCDOrRepeatedUpdateStopped, textCheckForVirtualCDOrRepeatedUpdateStopped);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckForDevicePotentiallyRunningInBootloaderCheckingDLState, textCheckForDevicePotentiallyRunningInBootloaderCheckingDLState);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartCheckCRC, textStartCheckCRC);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckForDevicePotentiallyRunningInBootloaderCheckingDeviceDescription, textCheckForDevicePotentiallyRunningInBootloaderCheckingDeviceDescription);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetDeviceHelper, textSetDeviceHelper);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetIncompleteDLDetails, textGetIncompleteDLDetails);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetTransferEepromFilesOverMostFlagFileName, textGetTransferEepromFilesOverMostFlagFileName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetAutoStartSwdlFlagFileName, textGetAutoStartSwdlFlagFileName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetVirtualCDsFlagFileName, textGetVirtualCDsFlagFileName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRestartVirtualCDsFlagFileName, textGetRestartVirtualCDsFlagFileName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetServerFlagFileName, textGetServerFlagFileName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckForFlagFilesAndStartTimersAfterRestart, textCheckForFlagFilesAndStartTimersAfterRestart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckForRestartVirtualCDsInFfs, textCheckForRestartVirtualCDsInFfs);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckForRepeatCounterinFfs, textCheckForRepeatCounterinFfs);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRemoveFileHelper, textRemoveFileHelper);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateModuleEntryForBootloader, textUpdateModuleEntryForBootloader);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateModuleEntryForApplication, textUpdateModuleEntryForApplication);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateModuleEntry, textUpdateModuleEntry);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetUpdateAmountString, textGetUpdateAmountString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetModuleResultString, textGetModuleResultString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResetTotalResult, textResetTotalResult);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceAddResultOfModule, textAddResultOfModule);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetTotalResult, textGetTotalResult);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUseTransparentDecompression, textUseTransparentDecompression);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadDataFromStream, textReadDataFromStream);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceContinueRepositioningFromStream, textContinueRepositioningFromStream);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDeleteCache, textDeleteCache);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetMMISimulationFilesMissing, textSetMMISimulationFilesMissing);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceAreMMISimulationFilesMissing, textAreMMISimulationFilesMissing);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetShortSummaryOfUpdates, textGetShortSummaryOfUpdates);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetCurrentMetafileCRC, textGetCurrentMetafileCRC);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetCommonSectionCausedManagerVersionConflict, textGetCommonSectionCausedManagerVersionConflict);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceCausedManagerVersionConflict, textGetDeviceCausedManagerVersionConflict);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRequestedManagerVersionCausingConflict, textGetRequestedManagerVersionCausingConflict);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetCurrentManagerVersion, textGetCurrentManagerVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsRequestedManagerVersionAvailable, textIsRequestedManagerVersionAvailable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckRequestOfManagerVersion, textCheckRequestOfManagerVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetTickDateTime, textGetTickDateTime);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetTickTime, textGetTickTime);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsClockValid, textIsClockValid);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetCurrentDateTimeString, textGetCurrentDateTimeString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetCurrentTimeString, textGetCurrentTimeString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindSourceTagForEepromUpdate, textFindSourceTagForEepromUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetDeviceTable, textGetDeviceTable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsVirtualCDActive, textIsVirtualCDActive);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsAutoStartSwdlActive, textIsAutoStartSwdlActive);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCreateLogDir, textCreateLogDir);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInitVirtualCDIndexFlagFile, textInitVirtualCDIndexFlagFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInitTransferEepromFilesAfterRestartFlagFile, textInitTransferEepromFilesAfterRestartFlagFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInitRestartVirtualCDFlagFile, textInitRestartVirtualCDFlagFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUnlockForBeckerStaff, textUnlockForBeckerStaff);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsUnlockedForBeckerStaff, textIsUnlockedForBeckerStaff);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIncrementVirtualCDCounter, textIncrementVirtualCDCounter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIncrementRepeatCounter, textIncrementRepeatCounter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInitRepeatCounter, textInitRepeatCounter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRepeatCounterFileName, textGetRepeatCounterFileName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRebootSystem, textRebootSystem);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetStringOfInt32, textGetStringOfInt32);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetFlashTimeout, textSetFlashTimeout);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetLameClientsAsIgnoredDevices, textSetLameClientsAsIgnoredDevices);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSaveCounter, textSaveCounter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsDeviceNeededForUpdate, textIsDeviceNeededForUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetFpgaVersion, textGetFpgaVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetEmergencyIfsVersion, textGetEmergencyIfsVersion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetStringOfErrorCode, textGetStringOfErrorCode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSummaryForAllDevices, textSetSummaryForAllDevices);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetSummaryForAllDevices, textGetSummaryForAllDevices);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceVersion2String, textVersion2String);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceVersion2String);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSummaryForAllDevices);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSummaryForAllDevices);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetStringOfErrorCode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetEmergencyIfsVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetFpgaVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsDeviceNeededForUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSaveCounter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetLameClientsAsIgnoredDevices);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetFlashTimeout);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetStringOfInt32);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRebootSystem);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRepeatCounterFileName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInitRepeatCounter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIncrementRepeatCounter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIncrementVirtualCDCounter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsUnlockedForBeckerStaff);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUnlockForBeckerStaff);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInitRestartVirtualCDFlagFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInitTransferEepromFilesAfterRestartFlagFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInitVirtualCDIndexFlagFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCreateLogDir);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsAutoStartSwdlActive);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsVirtualCDActive);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceTable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindSourceTagForEepromUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetCurrentTimeString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetCurrentDateTimeString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsClockValid);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetTickTime);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetTickDateTime);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckRequestOfManagerVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsRequestedManagerVersionAvailable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetCurrentManagerVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRequestedManagerVersionCausingConflict);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceCausedManagerVersionConflict);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetCommonSectionCausedManagerVersionConflict);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetCurrentMetafileCRC);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetShortSummaryOfUpdates);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceAreMMISimulationFilesMissing);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetMMISimulationFilesMissing);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDeleteCache);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceContinueRepositioningFromStream);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadDataFromStream);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUseTransparentDecompression);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetTotalResult);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceAddResultOfModule);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResetTotalResult);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetModuleResultString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetUpdateAmountString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateModuleEntry);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateModuleEntryForApplication);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateModuleEntryForBootloader);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRemoveFileHelper);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckForRepeatCounterinFfs);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckForRestartVirtualCDsInFfs);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckForFlagFilesAndStartTimersAfterRestart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetServerFlagFileName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRestartVirtualCDsFlagFileName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetVirtualCDsFlagFileName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetAutoStartSwdlFlagFileName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetTransferEepromFilesOverMostFlagFileName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetIncompleteDLDetails);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetDeviceHelper);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckForDevicePotentiallyRunningInBootloaderCheckingDeviceDescription);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartCheckCRC);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckForDevicePotentiallyRunningInBootloaderCheckingDLState);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckForVirtualCDOrRepeatedUpdateStopped);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStopVirtualCDOrRepeatedUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceEnterSwdlMenu);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessCRBTimerEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetOneDisconnectedDeviceToError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetNaviDialogAcknowledge);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetNaviDialogText);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSaveAutoStartOptions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDeregisterTestRun);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRegisterTestRun);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTestRunning);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRunTest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTestStartProcessMetaInfo3);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTestStartProcessMetaInfo2);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTestStartProcessMetaInfo1);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTestInitProcess);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceAddTests);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetEnableUserDefinedMode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsDisableFlashProtection);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetCurrentErrorInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedSummaryDevice);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedSummaryReboot);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSelectFailedUpdateForFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedSummaryRetry);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetCurrentErrorInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRetryCounter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIncreaseRetryCounter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedSummaryDevice);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedSummaryReboot);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedSummaryRetry);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedSummaryHWInstance);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedSummaryDeviceName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedSummaryHWInstance);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedSummaryDeviceName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDisableSendingStartAppAfterDetectingUnfinishedDL);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsSendingStartAppAfterDetectingUnfinishedDLDisabled);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsSendingStartAppAfterDetectingUnfinishedDLActive);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendingStartAppAfterDetectingUnfinishedDL);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResetStateOfDevices);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOverwriteBsp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRunningTornado);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckDelayDownloadAvailable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRemoveLeadingZeroFromCRC);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceString2LangEnum);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetNaviControlIsShown);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetNaviControlIsShown);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRebootMmi);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSummaryTable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckForDevicePotentiallyRunningInBootloader);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetDeviceInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckForSucceededStartApplication);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsVersionForOneDeviceNOK);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDeleteDynamicAllocatedStorage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateServerNames);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetParserErrorLine);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetVariantsFromCD);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRegionOfSystem);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRegionsFromCD);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSystemFromCD);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetCurrentActivity);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetTargetVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetTargetVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetCurrentVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetCurrentHWInstance);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetCurrentDeviceName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDownloadSuccessCounts);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDownloadDeviceDone);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetTerminateDownload);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetTerminateDownload);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRequestEndDownload);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRequestEndDownload);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDownloadDeviceCount);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSaveSvmVersions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceComputeDeviceCount);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReportSWDLContainerEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellDeviceError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetBlock);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetBlockInternal);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetFileSize);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCloseFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetModuleIndex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOpenSystemFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOpenFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResetFileSystemCalls);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceAbortReadingFromFS);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetModuleResult);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceUpdateAmount);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceToggleFileSelection);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetModuleAvailableLanguages);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceTargetLanguageString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSelectAllPossibleUpdateIfLanguageChanges);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceTargetLanguage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetDeviceTargetLanguage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceCurrentLanguage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetBootloaderUpdateSelected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetApplicationUpdateSelected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetBootloaderUpdateSelected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetApplicationUpdateSelected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTestForVersions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDevicesWithDangerousBoloUpdates);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDangerousBoloUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHaveDangerousBoloUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHaveDevicesToUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetNoExclusiveBoloUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetApplicationCurrentVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetBootloaderCurrentVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetApplicationNewVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetBootloaderNewVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetApplicationVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetBootloaderVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetApplicationName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetModuleHwVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetModuleName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetNumberOfModules);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetHwInstance);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHasDeviceModules);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceCount);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetChooseSpeechSelected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetChooseSpeechSelected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRestartSelectedInDeviceSelection);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDownloadStartSelected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRestartSelectedInDeviceSelection);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetDownloadStartSelected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedDevice);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedDevice);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedFileType);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedFileType);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetSelectedModule);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSelectedModule);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRelease);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetMetaInfoEntryInternal);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetInstallationType);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateCompatibilityInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetInstallationType);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetFileSystem);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetCurrentServer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetServerName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetNumOfServers);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateDeviceAmount);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateModuleAmount);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceChangeSelectionForNoExclusiveBoloUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceAdjustUpdateInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateDeviceTable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckRegion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckSignatureAndVariant);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckMetaFileCRC);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetMetaInfoEntry);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessMetaInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellRingNotOK);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellDownloadTerminated);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellUpdateStartApplication);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellDevicesReconnected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellDevicesNotReconnected);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellDeviceIsDead);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellDeviceIsAlive);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellNaviDownloadStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellUpdateProgress);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellDeviceFinishedDownload);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTellDownloadFinished);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartProcessMetaInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetDeviceEntryEx);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResetDeviceID);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceContinueCheckCRC);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessCheckCrc);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessReadFinished);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessCDFSStatus);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessFileError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessCDFSOpenFinished);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessFileSystemEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDeleteServerNames);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetNextDownloadDevice);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetErrorDevicesString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRestingDevicesToError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResetDevicesWithRestingError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsNaviDialogAcknowledge);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetNaviDialogText);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDumpDeviceTable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckNecessaryDevicesInDownloadMode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDeleteDeviceTable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDtorCASWDownloadCtrlDataContainer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCASWDownloadCtrlDataContainer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetInstance);
}
