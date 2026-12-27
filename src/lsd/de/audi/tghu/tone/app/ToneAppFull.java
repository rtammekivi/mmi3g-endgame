/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.interapp.PhoneService;
import de.audi.atip.interapp.ToneService;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.sds.SDSService;
import de.audi.atip.statemachine.ap.ToneActionProxy;
import de.audi.tghu.tone.app.ATIPServices;
import de.audi.tghu.tone.app.Const;
import de.audi.tghu.tone.app.DSIAudioListenerFull;
import de.audi.tghu.tone.app.DSICarParkingSystemListenerImpl;
import de.audi.tghu.tone.app.DSIHandlerBase;
import de.audi.tghu.tone.app.DSIHandlerFull;
import de.audi.tghu.tone.app.InputGainOffsetHandler;
import de.audi.tghu.tone.app.MenuVolumeHandler;
import de.audi.tghu.tone.app.Showroom;
import de.audi.tghu.tone.app.SoundControl;
import de.audi.tghu.tone.app.SoundSets;
import de.audi.tghu.tone.app.ToneAppBase;
import de.audi.tghu.tone.app.ToneServiceHandler;
import de.audi.tghu.tone.app.VolumeAccessController;
import de.audi.tghu.tone.app.conn.ConnectionStore;
import de.audi.tghu.tone.app.samples.AsiaNaviSamplePlayer;
import de.audi.tghu.tone.app.samples.NaviSamplePlayer;
import de.audi.tghu.tone.app.samples.RingtoneSamplePlayer;
import de.audi.tghu.tone.app.samples.SDSSamplePlayer;
import de.audi.tghu.tone.app.volume.popup.VolumePopup;
import de.audi.tghu.waveplayer.WavePlayer;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.navigation.DSINavigation;
import org.dsi.ifc.sound.DSISound;

public class ToneAppFull
extends ToneAppBase
implements ToneActionProxy,
MessageListener {
    final DSIAudioListenerFull audioListener = new DSIAudioListenerFull(this);
    final DSIHandlerFull dsi = new DSIHandlerFull(this);
    final SoundControl soundControl = new SoundControl(this);
    final RingtoneSamplePlayer ringtoneSample;
    final SDSSamplePlayer sdsSample;
    final NaviSamplePlayer naviSample;
    final MenuVolumeHandler menuVolumeHandler;
    final VolumePopup volumePopup;
    final SoundSets soundsetHandler = new SoundSets(this);
    final InputGainOffsetHandler inputGainOffset;
    final VolumeAccessController volSliderController;
    final DSICarParkingSystemListenerImpl dsiCarParkingSystemListener;
    final Showroom showroom;
    public final ToneServiceHandler toneServices;

    ToneAppFull(ToneAppBase toneAppBase) {
        super(toneAppBase);
        this.volumePopup = new VolumePopup(this.hmiService, this.connStore, ATIPServices.getSystemModelBank());
        this.menuVolumeHandler = new MenuVolumeHandler(this);
        this.ringtoneSample = new RingtoneSamplePlayer(this);
        this.sdsSample = new SDSSamplePlayer(this);
        this.naviSample = Const.REGION_ASIA ? new AsiaNaviSamplePlayer(this) : new NaviSamplePlayer(this);
        this.volSliderController = new VolumeAccessController(this);
        this.dsiCarParkingSystemListener = new DSICarParkingSystemListenerImpl(this);
        this.inputGainOffset = new InputGainOffsetHandler(this);
        this.toneServices = new ToneServiceHandler(this);
        this.showroom = new Showroom(this);
        this.soundListener.setToneApp(this);
    }

    short[] getSoundNotifications() {
        return new short[]{23, 5, 16, 4, 15, 24, 8, 6, 17, 12, 1, 21, 11, 22, 7, 18, 9, 19, 3, 14, 2, 13, 10, 20};
    }

    void setDSISound(DSISound dSISound) {
        super.setDSISound(dSISound);
        this.menuVolumeHandler.requestLimits();
    }

    void setDSISoundNotifications() {
        DSISound dSISound = this.getDSIHandler().dsiSound;
        boolean bl = this.audioListener.isAMAvailable();
        this.logger.dsisound.log(1000000, "ToneAppFull.setDSISoundNotifications() AMavailable:%1 DSISound:%2", bl, (Object)dSISound);
        if (dSISound != null && bl) {
            super.setDSISoundNotifications();
        }
    }

    DSIAudioManagementListener getDSIAudioManagementListener() {
        return this.audioListener;
    }

    public DSIHandlerBase getDSIHandler() {
        return this.dsi;
    }

    Object addService(Object object) {
        this.logger.app.log(1000000, 655608, object);
        if (object == null) {
            return null;
        }
        if (object instanceof SDSService) {
            this.sdsSample.registerService((SDSService)object);
            this.volSliderController.enableSDSSlider(true);
            return object;
        }
        if (object instanceof WavePlayer) {
            this.ringtoneSample.registerRingTonePlayer(((WavePlayer)object).getRingTonePlayer());
            this.volSliderController.enableRingtoneSlider(true);
            return object;
        }
        if (object instanceof DSINavigation) {
            this.naviSample.registerDSI((DSINavigation)object);
            this.volSliderController.enableNaviSlider(true);
            return object;
        }
        if (object instanceof ToneService) {
            this.toneServices.add((ToneService)object);
            return object;
        }
        if (object instanceof PhoneService) {
            this.ringtoneSample.register((PhoneService)object);
            return object;
        }
        return super.addService(object);
    }

    void removeService(Object obj) {
        this.logger.app.log(1000000, 655609, obj);
        if (obj instanceof SDSService) {
            this.sdsSample.deregisterService();
            this.volSliderController.enableSDSSlider(false);
        }
        else {
            if (obj instanceof WavePlayer) {
                this.ringtoneSample.deregisterRingTonePlayer();
                this.volSliderController.enableRingtoneSlider(false);
            } else if (obj instanceof DSINavigation) {
                this.naviSample.deregisterDSI();
                this.volSliderController.enableNaviSlider(false);
            } else {
                if (obj instanceof ToneService) {
                } else {
                    super.removeService(obj);
                }
            }
        }
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void processMessage(int n) {
        switch (n) {
            case 31: {
                this.logger.app.log(10000000, 655612);
                this.dsi.revertToFactorySettings(ConnectionStore.getPhoneConnections(), "Phone");
                break;
            }
            case 29: {
                this.logger.app.log(10000000, 655613);
                this.dsi.revertToFactorySettings(1);
                break;
            }
            case 27: {
                this.logger.app.log(10000000, 655614);
                this.dsi.revertToFactorySettings(116);
                this.dsi.revertToFactorySettings(117);
                break;
            }
            default: {
                this.logger.app.log(10000000, 655615, (long)n);
            }
        }
    }

    public void screenHidden(int n) {
        this.logger.hmi.log(10000000, 655616, (long)n);
        this.menuVolumeHandler.screenHidden();
    }

    public void screenVisible(int n) {
        this.logger.hmi.log(10000000, 655617, (long)n);
        this.menuVolumeHandler.screenVisible();
    }

    public void volumeNavEntered() {
        this.logger.hmi.log(10000000, 655618);
        this.menuVolumeHandler.naviAnnouncementVolumeScreen((byte)0);
    }

    public void volumeNavExited() {
        this.logger.hmi.log(10000000, 655619);
        this.menuVolumeHandler.naviAnnouncementVolumeScreen((byte)1);
    }

    public void volumeSDSEntered() {
        this.logger.hmi.log(10000000, 655620);
        this.menuVolumeHandler.sdsVolumeScreen((byte)0);
    }

    public void volumeSDSExited() {
        this.logger.hmi.log(10000000, 655621);
        this.menuVolumeHandler.sdsVolumeScreen((byte)1);
    }

    public void volumeTelEntered() {
        this.logger.hmi.log(10000000, 655622);
        this.menuVolumeHandler.ringtoneVolumeScreen((byte)0);
    }

    public void volumeTelExited() {
        this.logger.hmi.log(10000000, 655623);
        this.menuVolumeHandler.ringtoneVolumeScreen((byte)1);
    }

    public void volumeTPEntered() {
        this.logger.hmi.log(10000000, 655624);
        this.menuVolumeHandler.trafficAnnouncementVolumeScreen((byte)0);
    }

    public void volumeTPExited() {
        this.logger.hmi.log(10000000, 655625);
        this.menuVolumeHandler.trafficAnnouncementVolumeScreen((byte)1);
    }

    public void volumeLoweredEntertainmentEntered() {
        this.logger.hmi.log(10000000, 655626);
        this.menuVolumeHandler.loweredVolumeScreen((byte)0);
    }

    public void volumeLoweredEntertainmentExited() {
        this.logger.hmi.log(10000000, 655627);
        this.menuVolumeHandler.loweredVolumeScreen((byte)1);
    }

    public void enteredLocalSetup(int n) {
        this.logger.hmi.log(10000000, 655628, (long)n);
        switch (n) {
            case 1: {
                ATIPServices.getSystemModelBank().amplifierSoftkeyChoice.setValue(1);
                this.modelBank.amplifierTitleChoice.setValue(1);
                break;
            }
            case 2: {
                this.modelBank.amplifierTitleChoice.setValue(2);
                break;
            }
            default:
        }
    }

    public void applicationEntered(int n) {
    }

    public void applicationLeft() {
    }

    public void tunerVolumeEntered() {
        this.logger.hmi.log(10000000, 655629);
        this.menuVolumeHandler.trafficAnnouncementVolumeScreen((byte)0);
    }

    public void tunerVolumeLeft() {
        this.logger.hmi.log(10000000, 655630);
        this.menuVolumeHandler.trafficAnnouncementVolumeScreen((byte)1);
    }

    public void phoneVolumeEntered() {
        this.logger.hmi.log(10000000, 655631);
        this.menuVolumeHandler.ringtoneVolumeScreen((byte)0);
    }

    public void phoneVolumeLeft() {
        this.logger.hmi.log(10000000, 655632);
        this.menuVolumeHandler.ringtoneVolumeScreen((byte)1);
    }

    public void phoneCallVolumeEntered() {
        this.logger.hmi.log(10000000, "ToneAppFull.phoneCallVolumeEntered()");
        this.menuVolumeHandler.phoneCallVolumeScreen((byte)0);
    }

    public void phoneCallVolumeLeft() {
        this.logger.hmi.log(10000000, "ToneAppFull.phoneCallVolumeLeft()");
        this.menuVolumeHandler.phoneCallVolumeScreen((byte)1);
    }

    public void infoLoweredEntertainmentVolumeEntered() {
        this.logger.hmi.log(10000000, 655633);
        this.menuVolumeHandler.loweredVolumeScreen((byte)0);
    }

    public void infoLoweredEntertainmentVolumeLeft() {
        this.logger.hmi.log(10000000, 655634);
        this.menuVolumeHandler.loweredVolumeScreen((byte)1);
    }

    public void infoNaviAnnVolumeEntered() {
        this.logger.hmi.log(10000000, 655635);
        this.menuVolumeHandler.naviAnnouncementVolumeScreen((byte)0);
    }

    public void infoNaviAnnVolumeLeft() {
        this.logger.hmi.log(10000000, 655636);
        this.menuVolumeHandler.naviAnnouncementVolumeScreen((byte)1);
    }

    public void infoTrafficAnnVolumeEntered() {
        this.logger.hmi.log(10000000, 655637);
        this.menuVolumeHandler.trafficAnnouncementVolumeScreen((byte)0);
    }

    public void infoTrafficAnnVolumeLeft() {
        this.logger.hmi.log(10000000, 655638);
        this.menuVolumeHandler.trafficAnnouncementVolumeScreen((byte)1);
    }

    public void carLoweredEntertainmentEntered() {
        this.logger.hmi.log(10000000, 655639);
        this.menuVolumeHandler.loweredVolumeScreen((byte)0);
    }

    public void carLoweredEntertainmentLeft() {
        this.logger.hmi.log(10000000, 655640);
        this.menuVolumeHandler.loweredVolumeScreen((byte)1);
    }

    public void naviAnnVolumeEntered() {
        this.logger.hmi.log(10000000, 655641);
        this.menuVolumeHandler.naviAnnouncementVolumeScreen((byte)0);
    }

    public void naviAnnVolumeLeft() {
        this.logger.hmi.log(10000000, 655641);
        this.menuVolumeHandler.naviAnnouncementVolumeScreen((byte)1);
    }

    public void naviLoweredEntertainmentEntered() {
        this.logger.hmi.log(10000000, 655642);
        this.menuVolumeHandler.loweredVolumeScreen((byte)0);
    }

    public void naviLoweredEntertainmentLeft() {
        this.logger.hmi.log(10000000, 655643);
        this.menuVolumeHandler.loweredVolumeScreen((byte)1);
    }

    public void mediaLoweredEntertainmentEntered() {
        this.logger.hmi.log(10000000, 655644);
        this.menuVolumeHandler.loweredVolumeScreen((byte)0);
    }

    public void mediaLoweredEntertainmentLeft() {
        this.logger.hmi.log(10000000, 655645);
        this.menuVolumeHandler.loweredVolumeScreen((byte)1);
    }

    public void mediaAuxLevelEntered() {
        this.logger.hmi.log(10000000, 655646);
    }

    public void mediaAuxLevelLeft() {
        this.logger.hmi.log(10000000, 655647);
    }

    public void enteredVolumeSetup() {
    }

    public void storeValues() {
    }

    public void enteredLocalSetup() {
    }

    public void exitedLocalSetup() {
    }

    public void hmiActivated() {
    }
}

