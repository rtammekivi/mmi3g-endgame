/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CHBByteListC1Ev=0x08085636 _ZN11CHBByteListD1Ev=0x0808588c */
#include "CAMFMTunerPresCtrl.h"

enum EHDFunction {
    HD_HARDWARE_CHECK = 0xca0,
    HD_STATION_SELECT = 0xca2,
    HD_PROGRAM_DATA = 0xc31,
    HD_STATION_INFO = 0xf0c,
    HD_STATUS = 0xf0d,
    HD_BER = 0xf0e,
    HD_PERFORMANCE = 0xf0f,
    HD_CALIBRATION = 0xf11,
    HD_SOFTWARE_VERSION = 0xf13,
    HD_BER_SWITCH = 0xf1c,
    HD_BLENDING = 0xf22
};

extern const CHBTraceInfo traceStatus __asm__("d_09cfaa84");
extern const char sProcessStatusHDStationSelect[] __asm__("s_0962dd14");
extern const char sProcessStatusHDBlendingExtendedThresholdsSPSMuteSPSDemute[] __asm__("s_0962dd34");
extern const char sProcessStatusHDStatusPrimaryServiceModeAcquiredDigitalSignalPassedSISCRCAcquiredDigitalAudio[] __asm__("s_0962dd90");
extern const char sYes[] __asm__("s_0962d000");
extern const char sNo[] __asm__("s_0962d004");
extern const char sProcessStatusHDStationInfo[] __asm__("s_0962de10");
extern const char sHDSoftwareVersion[] __asm__("s_0962de30");
extern const char sHDHardwareCheck[] __asm__("s_0962de64");
extern const char sAvailable[] __asm__("s_0962de48");
extern const char sNotAvailable[] __asm__("s_0962de54");
extern const char sDEVICETYPERUHDDetected[] __asm__("s_0962de7c");
extern const char sProcessStatusHDBer[] __asm__("s_0962de98");
extern const char sProcessStatusHDBerSwitch[] __asm__("s_0962def8");
extern const char sOFF[] __asm__("s_0962c730");
extern const char sON[] __asm__("s_0962c734");
extern const char sProcessStatusHDPerformanceSisFrmAcqTimeAudioAcqTimeSigToNoiRatAnalogAudioTimeBlendingCounter[] __asm__("s_0962df18");
extern const char sProcessStatusHDCalibration[] __asm__("s_0962df98");
extern const char sProcessStatusHDPSDInfo1[] __asm__("s_0962dfbc");
extern const char sProcessStatusHDPSDInfo2SizeBinaryStream[] __asm__("s_0962dff4");
extern const char sDefault[] __asm__("s_0962c558");

struct SReceivedAs {
    unsigned char value;
};

void trimProgramData(SProgramDataHD &data) __asm__("FUN_087dbf54");

void CAMFMTunerPresCtrl::processStatus(const SLogDevInfoEvent &event)
{
    CHBTrace trace(&traceStatus);
    switch (event.functionId) {
    case HD_STATION_SELECT:
        trace.info(sProcessStatusHDStationSelect);
        break;
    case HD_BLENDING: {
        SBlendingData &blending = getBlendingData();
        blending.spsMute = (unsigned char)m_hdDevice->blending()->spsMute.value();
        blending.spsDemute = (unsigned char)m_hdDevice->blending()->spsDemute.value();
        blending.mps = (unsigned char)m_hdDevice->blending()->mps.value();
        blending.am = (unsigned char)m_hdDevice->blending()->am.value();
        trace.info(sProcessStatusHDBlendingExtendedThresholdsSPSMuteSPSDemute,
                   blending.spsMute, blending.spsDemute, blending.mps, blending.am);
        notifyEngineeringChanged(0xc000000f);
        break;
    }
    case HD_STATUS: {
        SStatusHD &status = getStatusHD();
        status.primaryServiceMode = m_hdDevice->status()->primaryServiceMode.value();
        status.signalAcquired = m_hdDevice->status()->signalAcquired.value();
        status.sisCrcPassed = m_hdDevice->status()->sisCrcPassed.value();
        status.audioAcquired = m_hdDevice->status()->audioAcquired.value();
        status.m_16 = m_hdDevice->status()->m_508.value();
        status.m_20 = m_hdDevice->status()->m_528.value();
        status.m_21 = m_hdDevice->status()->m_552.value();
        status.m_22 = m_hdDevice->status()->m_576.value();
        status.m_24 = m_hdDevice->status()->m_600.value();
        if (trace.isEnabled(64))
            trace.debug(sProcessStatusHDStatusPrimaryServiceModeAcquiredDigitalSignalPassedSISCRCAcquiredDigitalAudio,
                        status.primaryServiceMode, status.signalAcquired == 1 ? sYes : sNo,
                        status.sisCrcPassed == 1 ? sYes : sNo,
                        status.audioAcquired == 1 ? sYes : sNo);
        notifyEngineeringChanged(0xc0000011);
        break;
    }
    case HD_STATION_INFO:
        trace.info(sProcessStatusHDStationInfo);
        handleActiveHDStation();
        handleAdditionalStationInfoHD();
        break;
    case HD_SOFTWARE_VERSION: {
        CHBString &version = getSoftwareVersion();
        version = m_hdDevice->softwareVersion()->version.value();
        if (trace.isEnabled(64))
            trace.debug(sHDSoftwareVersion, version.c_str());
        notifyEngineeringChanged(0xc0000012);
        break;
    }
    case HD_HARDWARE_CHECK:
        if (trace.isEnabled(64))
            trace.debug(sHDHardwareCheck,
                        m_hdDevice->hardwareCheck()->active.value() == 1 ? sAvailable : sNotAvailable);
        if (m_hdDevice->hardwareCheck()->active.value() == 1) {
            trace.info(sDEVICETYPERUHDDetected);
            setDeviceState(4);
        }
        break;
    case HD_BER: {
        SBerHD &ber = getBerHD();
        ber.first0 = m_hdDevice->ber()->entries[0].first.value();
        ber.second0 = m_hdDevice->ber()->entries[0].second.value();
        ber.rate0 = m_hdDevice->ber()->entries[0].rate.value();
        ber.first1 = m_hdDevice->ber()->entries[1].first.value();
        ber.second1 = m_hdDevice->ber()->entries[1].second.value();
        ber.rate1 = m_hdDevice->ber()->entries[1].rate.value();
        ber.first2 = m_hdDevice->ber()->entries[2].first.value();
        ber.second2 = m_hdDevice->ber()->entries[2].second.value();
        ber.rate2 = m_hdDevice->ber()->entries[2].rate.value();
        ber.first3 = m_hdDevice->ber()->entries[3].first.value();
        ber.second3 = m_hdDevice->ber()->entries[3].second.value();
        ber.rate3 = m_hdDevice->ber()->entries[3].rate.value();
        ber.first4 = m_hdDevice->ber()->entries[4].first.value();
        ber.second4 = m_hdDevice->ber()->entries[4].second.value();
        ber.rate4 = m_hdDevice->ber()->entries[4].rate.value();
        if (trace.isEnabled(64))
            trace.debug(sProcessStatusHDBer,
                        ber.first0, ber.second0, ber.rate0, ber.first1, ber.second1, ber.rate1,
                        ber.first2, ber.second2, ber.rate2, ber.first3, ber.second3, ber.rate3, ber.first4,
                        ber.second4, ber.rate4);
        notifyEngineeringChanged(0xc0000013);
        break;
    }
    case HD_BER_SWITCH: {
        int &berSwitch = getBerSwitch();
        berSwitch = m_hdDevice->berSwitch()->active.value();
        trace.info(sProcessStatusHDBerSwitch, berSwitch == 0 ? sOFF : sON);
        notifyEngineeringChanged(0xc0000015);
        break;
    }
    case HD_PERFORMANCE: {
        SPerformanceHD &performance = getPerformanceHD();
        performance.sisAcquisitionTime = m_hdDevice->performance()->sisAcquisitionTime.value();
        performance.audioAcquisitionTime = m_hdDevice->performance()->audioAcquisitionTime.value();
        performance.signalToNoise = m_hdDevice->performance()->signalToNoise.value();
        performance.analogAudioTime = m_hdDevice->performance()->analogAudioTime.value();
        performance.blendingCounter = m_hdDevice->performance()->blendingCounter.value();
        if (trace.isEnabled(64))
            trace.debug(sProcessStatusHDPerformanceSisFrmAcqTimeAudioAcqTimeSigToNoiRatAnalogAudioTimeBlendingCounter,
                        performance.sisAcquisitionTime, performance.audioAcquisitionTime, performance.signalToNoise,
                        performance.analogAudioTime, performance.blendingCounter);
        notifyEngineeringChanged(0xc0000014);
        break;
    }
    case HD_CALIBRATION: {
        int &calibration = getCalibration();
        calibration = m_hdDevice->calibration()->active.value();
        trace.info(sProcessStatusHDCalibration, calibration == 0 ? sOFF : sON);
        notifyEngineeringChanged(0xc0000016);
        break;
    }
    case HD_PROGRAM_DATA: {
        SProgramDataHD &data = getProgramData();
        CHBByteList logo;
        CHDProgramDataAttribute *attribute = m_hdDevice->programData();
        unsigned size = attribute->logo.value().size;
        const unsigned char *bytes = attribute->logo.value().data();
        for (unsigned i = 0; i < size; i++)
            logo.append(bytes[i]);
        const CHBString &owner = attribute->owner.value();
        int id = attribute->id.value();
        const CHBString &commentTitle = attribute->commentTitle.value();
        const CHBString &comment = attribute->comment.value();
        const CHBString &price = attribute->price.value();
        const CHBString &validUntil = attribute->validUntil.value();
        const CHBString &contactUrl = attribute->contactUrl.value();
        SReceivedAs receivedAs;
        receivedAs.value = attribute->receivedAs.value();
        const CHBString &seller = attribute->seller.value();
        const CHBString &description = attribute->description.value();
        const CHBString &logoType = attribute->logoType.value();
        data.set(owner, id, commentTitle, comment, price, validUntil, contactUrl, receivedAs.value, seller,
                 description, logoType, logo);
        trimProgramData(data);
        trace.info(sProcessStatusHDPSDInfo1, data.owner.c_str(), data.id,
                   data.commentTitle.c_str(), data.comment.c_str(), data.price.c_str(), data.validUntil.c_str());
        const char *contact = data.contactUrl.c_str();
        unsigned char received = data.receivedAs;
        int logoSize = data.logo.count;
        trace.info(sProcessStatusHDPSDInfo2SizeBinaryStream, contact, received,
                   data.seller.c_str(), data.description.c_str(), data.logoType.c_str(), logoSize);
        notifyChanged(0xc000000c);
        break;
    }
    default:
        trace.info(sDefault, event.functionId);
        break;
    }
}
