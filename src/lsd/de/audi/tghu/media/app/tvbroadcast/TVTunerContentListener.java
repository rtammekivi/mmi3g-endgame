// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.tvbroadcast;

import org.dsi.ifc.tvtuner.Time;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.EPGShortInfo;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;
import de.audi.tghu.media.app.tvbroadcast.asia.TVAsia;

public class TVTunerContentListener
{
    public static final int TV_MUTE_AUDIO_GOOD = 0;
    public static final int TV_MUTE_NO_AUDIO = 1;
    public static final int TV_MUTE_NO_TV = 2;
    private final TVContent tv;
    
    TVTunerContentListener(final TVContent tv) {
        this.tv = tv;
        this.tv.modelBank.tvMuteStatusChoice.setValue(2);
    }
    
    public short[] getNotifications() {
        if (TVAsia.REGION_ASIA) {
            return new short[] { 6, 12, 11, 8, 3, 4, 2, 9, 1, 5, 13, 14, 7, 10, 19, 18, 17, 20, 21, 23, 25, 26, 24, 22 };
        }
        return new short[] { 6, 12, 11, 8, 3, 4, 2, 9, 1, 5, 13, 14, 7, 10, 19, 18, 17, 20, 21, 23 };
    }
    
    void switchSource(final int n) {
        if (n == 1) {
            if (this.tv.getActiveSource() == 0) {
                this.tv.settings.loadSettings();
            }
        }
        else {
            this.tv.logger.dsi.log(100000, 132153);
        }
    }
    
    void updateTunerState(final int tunerState) {
        this.tv.setTunerState(tunerState);
    }
    
    void updateScreenModeTT(final int n) {
        this.tv.settings.updateTeletextZoomModel(n);
    }
    
    void updateVideoFormat(final int n) {
        if (this.tv.getActiveSource() == 0) {
            this.tv.settings.updateAspectRatioModel(n);
        }
        else {
            this.tv.logger.main.log(10000000, 132154, n, this.tv.getActiveSource());
        }
    }
    
    void updateServiceList(final ServiceInfo[] array) {
        this.tv.dynamicList.fill(array);
    }
    
    void updateSelectedService(final ProgramInfo programInfo) {
        final ProgramInfo correctInvalidService = this.correctInvalidService(programInfo);
        this.tv.storage.setTunedService(correctInvalidService.serviceInfo);
        this.tv.functionWheel.update(correctInvalidService);
        this.tv.memoryList.updateSelectedService(correctInvalidService.serviceInfo);
        this.tv.dynamicList.updateSelectedService(correctInvalidService);
        this.tv.epg.updateSelectedService(correctInvalidService.serviceInfo.id, correctInvalidService.serviceInfo.tvtype);
        this.tv.settings.audioChannels.updateAudioChannels(correctInvalidService.availableAudioFormat, correctInvalidService.selectedAudioFormat);
        switch (correctInvalidService.serviceInfo.tvtype) {
            case 3:
            case 7:
            case 9: {
                this.tv.modelBank.tvPlayChoice.setValue(1);
                break;
            }
            default: {
                this.tv.modelBank.tvPlayChoice.setValue(0);
                break;
            }
        }
        this.tv.osd.update(correctInvalidService);
    }
    
    void updateTVNormArea(final int n) {
        switch (n) {
            case 6:
            case 22:
            case 33:
            case 34: {
                this.tv.mediaPlayer.getDisplayManager().setNTSCMode((byte)1, true);
                break;
            }
            default: {
                this.tv.mediaPlayer.getDisplayManager().setNTSCMode((byte)1, false);
                break;
            }
        }
        this.tv.settings.updateTVNormArea(n);
    }
    
    void updateSelectedSource(final int activeSource) {
        this.tv.setActiveSource(activeSource);
    }
    
    void updateDiversityState(final int n) {
        this.tv.settings.updateDiversityModel(n);
    }
    
    void updateEPGDetailData(final EPGFullInfo epgFullInfo) {
        this.tv.epg.updateEPGPDetails(epgFullInfo);
    }
    
    void updateEPGListData(final EPGShortInfo[] array) {
        this.tv.epg.updateEPGList(array);
    }
    
    void updateEPGProgress(final byte b) {
        this.tv.epg.updateEPGProgress(b);
    }
    
    void updateMuteState(final int n) {
        switch (n) {
            case 1: {
                this.tv.modelBank.tvMuteStatusChoice.setValue(0);
                break;
            }
            case 2: {
                this.tv.modelBank.tvMuteStatusChoice.setValue(1);
                break;
            }
            case 3: {
                this.tv.modelBank.tvMuteStatusChoice.setValue(2);
                break;
            }
            default:
        }
        if (TVAsia.REGION_ASIA) {
            this.tv.getTVAsia().dynamicList.updateMuteState(n);
        }
        this.tv.updateVolumelock();
    }
    
    void updateTerminalMode(final int n) {
        this.tv.videoTextController.updateTerminalMode(n);
    }
    
    void updateTVNormList(final int[] array) {
        this.tv.settings.updateTVNormList(array);
    }
    
    void updateAutostoreRunning(final boolean b) {
        this.tv.getTVAsia().browseListUpdater.updateAutostoreRunning(b);
    }
    
    void updateEWSInfoList(final EWSInfo[] array) {
        this.tv.getTVAsia().ews.updateEWSInfoList(array);
    }
    
    private ProgramInfo correctInvalidService(final ProgramInfo programInfo) {
        if (this.tv.dynamicList.contains(programInfo.serviceInfo)) {
            return programInfo;
        }
        final ServiceInfo tunedService = this.tv.storage.getTunedService();
        if (tunedService == null) {
            this.tv.logger.main.log(1000000, 132155);
            return programInfo;
        }
        if (tunedService.id == programInfo.serviceInfo.id && programInfo.serviceInfo.tvtype == 255) {
            programInfo.serviceInfo.tvtype = tunedService.tvtype;
            programInfo.serviceInfo.name = tunedService.name;
            programInfo.epgQuickInfo = null;
            final Time time = new Time((short)99, (short)99);
            programInfo.nowStartTime = time;
            programInfo.nowEndTime = time;
            this.tv.logger.main.log(1000000, 132156, programInfo);
        }
        return programInfo;
    }
}
