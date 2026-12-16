/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.statemachine.ap.MediaActionProxy;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.AudioManager;
import de.audi.tghu.media.app.CombiHandler;
import de.audi.tghu.media.app.ContentManager;
import de.audi.tghu.media.app.DSIServiceManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaConfiguration;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaFactorySettings;
import de.audi.tghu.media.app.MediaLanguageController;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPowerEventListener;
import de.audi.tghu.media.app.MediaSpeedListener;
import de.audi.tghu.media.app.MediaStorage;
import de.audi.tghu.media.app.SDSHandler;
import de.audi.tghu.media.app.SourceController;
import de.audi.tghu.media.app.av.AVContent;
import de.audi.tghu.media.app.data.DataContent;
import de.audi.tghu.media.app.display.DisplayManager;
import de.audi.tghu.media.app.transfer.TransferController;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.video.VideoContent;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;
import org.dsi.ifc.media.DSIMedia;
import org.dsi.ifc.mediarecorder.DSIMediaRecorder;
import de.audi.atip.sysapp.SpeedThresholdListener;

public class MediaPlayer
implements HMIApplication,
MediaActionProxy,
MessageListener,
I18NTarget,
PowerEventListener {
    public static final int ENABLED = 1;
    public static final int DISABLED = 0;
    public static final int SM_MAIN = 0;
    private static final int MEDIA_MODULE_ID = 2;
    public static final int SK_LAST_MODE_SOURCE = 0;
    public static final int SK_VOICE_ENROLEMENTS = 1;
    protected DSIServiceManager serviceMgr;
    protected Logger logger;
    protected MediaModelBank modelBank = new MediaModelBank();
    protected MediaStorage storage;
    protected MediaConfiguration config;
    protected AudioManager audioMgr;
    private DisplayManager displayMgr;
    public final MediaFactorySettings factorySettings;
    public final MediaLanguageController languageController;
    public final CombiHandler combiHandler;
    private SDSHandler sdsHandler;
    protected ContentManager contentMgr;
    public final SourceController sourceCtrl;
    public final TransferController transCtrl;
    public final MediaSpeedListener speedListener;
    private HardKeyListener hardKeyListener = new HardKeyListener();
    public final MediaPowerEventListener powerEventListener = new MediaPowerEventListener();
    private MessageDistributor msgService;
    private DSIMedia dsiMedia;
    private boolean on = false;

    public MediaPlayer() {
        this.sourceCtrl = null;
        this.transCtrl = null;
        this.combiHandler = null;
        this.speedListener = null;
        this.factorySettings = null;
        this.languageController = null;
    }

    public MediaPlayer(DSIServiceManager dSIServiceManager) {
        this.serviceMgr = dSIServiceManager;
        this.logger = new Logger();
        this.storage = new MediaStorage(this);
        this.storage.registerStorageManager(ATIPServices.getStorageManager());
        this.config = new MediaConfiguration();
        this.config.init();
        this.audioMgr = new AudioManager(this);
        this.combiHandler = new CombiHandler(this);
        this.contentMgr = new ContentManager(this);
        this.sourceCtrl = new SourceController(this);
        this.sourceCtrl.init();
        this.contentMgr.initActiveContent(this.sourceCtrl.getActiveSource().getActiveContentType());
        this.transCtrl = new TransferController(this);
        this.initVirtualButtons();
        this.combiHandler.updateTitleLines();
        this.speedListener = new MediaSpeedListener(this);
        ATIPServices.registerSpeedListener(this.speedListener);
        this.factorySettings = new MediaFactorySettings(this);
        this.languageController = new MediaLanguageController(this);
    }

    protected MediaPlayer(DSIServiceManager dSIServiceManager, SourceController sourceController) {
        this.serviceMgr = dSIServiceManager;
        this.logger = new Logger();
        this.storage = new MediaStorage(this);
        this.storage.registerStorageManager(ATIPServices.getStorageManager());
        this.config = new MediaConfiguration();
        this.config.init();
        this.audioMgr = new AudioManager(this);
        this.combiHandler = new CombiHandler(this);
        this.contentMgr = new ContentManager(this);
        this.sourceCtrl = sourceController;
        this.sourceCtrl.init();
        this.transCtrl = new TransferController(this);
        this.initVirtualButtons();
        this.speedListener = new MediaSpeedListener(this);
        ATIPServices.registerSpeedListener(this.speedListener);
        this.factorySettings = new MediaFactorySettings(this);
        this.languageController = new MediaLanguageController(this);
    }

    private void initVirtualButtons() {
        this.modelBank.hkNextButton.setButtonListener(this.hardKeyListener);
        this.modelBank.hkPrevButton.setButtonListener(this.hardKeyListener);
    }

    public DSIServiceManager getDSIServiceManager() {
        return this.serviceMgr;
    }

    public Logger getLogger() {
        return this.logger;
    }

    public MediaModelBank getModelBank() {
        return this.modelBank;
    }

    public synchronized SDSHandler getSDSHandler() {
        if (this.sdsHandler == null) {
            this.sdsHandler = new SDSHandler(this);
        }
        return this.sdsHandler;
    }

    public MediaConfiguration getConfiguration() {
        return this.config;
    }

    public MediaStorage getStorage() {
        return this.storage;
    }

    public AudioManager getAudioManager() {
        return this.audioMgr;
    }

    public DisplayManager getDisplayManager() {
        if (this.displayMgr == null) {
            this.displayMgr = new DisplayManager(this, this.contentMgr);
        }
        return this.displayMgr;
    }

    public ContentManager getContentManager() {
        return this.contentMgr;
    }

    public int getId() {
        return 2;
    }

    public HMIModel getModel(int n) {
        return this.modelBank.getModel(n);
    }

    public HMIModel[] getModels() {
        return null;
    }

    public ButtonModelGUI getVirtualButton(int n) {
        switch (n) {
            case 2: {
                return (ButtonModelGUI)((Object)this.modelBank.hkNextButton);
            }
            case 1: {
                return (ButtonModelGUI)((Object)this.modelBank.hkPrevButton);
            }
        }
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void screenVisible(int n) {
    }

    public void screenHidden(int n) {
    }

    public void popupVisible(int n) {
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
    }

    public void hmiActivated() {
        this.logger.sm.log(1000000, 131351);
        this.requestAudio();
        this.sourceCtrl.mediaShown();
        this.reinit();
        this.contentMgr.setHMIVisible(0, true);
        this.transCtrl.setHMIVisible(true);
        this.audioMgr.releaseTA();
    }

    public void hmiDeactivated() {
        this.logger.sm.log(1000000, 131352);
        this.contentMgr.setHMIVisible(0, false);
        this.transCtrl.setHMIVisible(false);
    }

    public void combiHMIActivated() {
        this.logger.sm.log(1000000, 131353);
        this.contentMgr.setHMIVisible(1, true);
    }

    public void combiHMIDeactivated() {
        this.logger.sm.log(1000000, 131354);
        this.contentMgr.setHMIVisible(1, false);
    }

    public void audioFocusLost() {
        this.logger.sm.log(1000000, 131355);
        this.sourceCtrl.focusLost();
        this.audioMgr.setAudioFocus(false);
    }

    public void releaseAudio() {
        this.logger.sm.log(1000000, 131356);
        this.audioMgr.releaseAudio();
    }

    public void takeAudio() {
        this.logger.sm.log(1000000, "AP#takeAudio");
        this.requestAudio();
        this.sourceCtrl.audioTaken();
    }

    private void requestAudio() {
        if (!this.audioMgr.hasAudioFocus()) {
            this.audioMgr.setAudioFocus(true);
            this.audioMgr.demute();
        }
        ATIPServices.getSystemApp().getModelBank().combiCurrentAudioSourceChoice.setValue(1);
    }

    public void reinit() {
        this.sourceCtrl.reactivateSource();
    }

    public void persistSettings() {
        this.logger.sm.log(1000000, 131357);
        this.storage.flush();
    }

    public void toggleSource() {
        this.logger.sm.log(1000000, 131358);
        this.sourceCtrl.toggleMedia();
    }

    public void functionWheelActivated(int n) {
    }

    public void functionWheelDeactivated() {
        this.logger.sm.log(1000000, 131359);
        MediaContent mediaContent = this.contentMgr.getActiveContent();
        if (mediaContent != null) {
            mediaContent.resetControls();
        }
    }

    public void displaySetupActivated() {
        this.logger.sm.log(1000000, 131360);
    }

    public void changeToRootFolder() {
        this.logger.sm.log(1000000, 131361);
        switch (this.contentMgr.getActiveContentType()) {
            case 1: {
                ((DataContent)this.contentMgr.getContent(1)).changeToRootFolder(0);
                break;
            }
            default:
        }
    }

    public void changeToParentFolder() {
        this.logger.sm.log(1000000, 131362);
        switch (this.contentMgr.getActiveContentType()) {
            case 1: {
                ((DataContent)this.contentMgr.getContent(1)).changeToParentFolder(0);
                break;
            }
            default:
        }
    }

    public void changeToParentTransferFolder() {
        this.logger.sm.log(1000000, 131363);
        this.transCtrl.changeToParentFolder();
    }

    public void tvMemoryDeleteEntered() {
        this.logger.sm.log(1000000, 131364);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.memoryList.init(2);
    }

    public void tvMemoryLoadEntered() {
        this.logger.sm.log(1000000, 131365);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.memoryList.init(0);
        tVContent.hardKeyListener.setFocusToMemoryList(true);
    }

    public void tvMemoryLoadExited() {
        this.logger.sm.log(1000000, 131366);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.hardKeyListener.setFocusToMemoryList(false);
        tVContent.memoryList.stopFullScreenTimer();
    }

    public void tvSelectEntered() {
    }

    public void tvSelectExited() {
        this.logger.sm.log(1000000, 131367);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.dynamicList.stopFullScreenTimer();
    }

    public void tvMemorySaveEntered() {
        this.logger.sm.log(1000000, 131368);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.memoryList.init(1);
    }

    public void tvPlayEntered() {
        this.logger.sm.log(1000000, 131369);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.showOSD();
    }

    public void tvPlayExited() {
        this.logger.sm.log(1000000, 131370);
    }

    public void tvPlayRadioEntered() {
        this.logger.sm.log(1000000, 131371);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.showOSD();
    }

    public void tvPlayRadioExited() {
        this.logger.sm.log(1000000, 131372);
    }

    public void tvSpeedDisclaimerLeft() {
        this.logger.sm.log(1000000, 131373);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.speedDisclaimerLeft();
    }

    public void tvEPGEntered() {
        this.logger.sm.log(1000000, 131374);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.enableEPG(true);
    }

    public void tvEPGLeft() {
        this.logger.sm.log(1000000, 131375);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.enableEPG(false);
    }

    public void tvEPGDetailsLeft() {
        this.logger.sm.log(1000000, "MediaActionProxy.tvEPGDetailsLeft()");
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.epg.clearDetailData();
    }

    public void tvTeletextEntered() {
        this.logger.sm.log(1000000, 131376);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.resetDisplaySettings();
        tVContent.enableTeletext(true);
    }

    public void tvTeletextLeft() {
        this.logger.sm.log(1000000, 131377);
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.restoreDisplaySettings();
        tVContent.enableTeletext(false);
    }

    public void tvDatabroadcastEntered() {
        this.logger.sm.log(1000000, "MediaPlayer.tvDatabroadcastEntered()");
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.getTVAsia().databroadcast.entered();
    }

    public void tvDatabroadcastLeft() {
        this.logger.sm.log(1000000, "MediaPlayer.tvDatabroadcastLeft()");
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.restoreDisplaySettings();
        tVContent.getTVAsia().databroadcast.left();
    }

    public void tvUpdateLeft() {
        this.logger.sm.log(1000000, "MediaActionProxy.tvUpdateLeft()");
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.getTVAsia().browseListUpdater.abortAutostore();
    }

    public void tvEWSPopupLeft() {
        this.logger.sm.log(1000000, "MediaActionProxy.tvEWSPopupLeft()");
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.getTVAsia().ews.popupLeft();
    }

    public void tempTvEwsEntered() {
        this.logger.sm.log(1000000, "MediaActionProxy.tempTvEwsEntered()");
        TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
        tVContent.getTVAsia().ews.popupEntered();
    }

    public void videoFullScreenEntered() {
        this.logger.sm.log(1000000, 131378);
        switch (this.contentMgr.getActiveContentType()) {
            case 4:
                VideoContent videoContent;
                (videoContent = (VideoContent)this.contentMgr.getContent(4)).setFullScreenMode(true);
                break;
            case 1:
                DataContent dataContent;
                (dataContent = (DataContent)this.contentMgr.getContent(1)).setFullScreenMode(true);
                break;
            case 6:
                AVContent aVContent;
                (aVContent = (AVContent)this.contentMgr.getContent(6)).setFullScreenMode(true);
                break;
            default:
        }
    }

    public void videoFullScreenExited() {
        this.logger.sm.log(1000000, 131379);
        switch (this.contentMgr.getActiveContentType()) {
            case 4:
                VideoContent videoContent;
                (videoContent = (VideoContent)this.contentMgr.getContent(4)).setFullScreenMode(false);
                break;
            case 1:
                DataContent dataContent;
                (dataContent = (DataContent)this.contentMgr.getContent(1)).setFullScreenMode(false);
                break;
            case 6:
                AVContent aVContent;
                (aVContent = (AVContent)this.contentMgr.getContent(6)).setFullScreenMode(false);
                break;
            default:
        }
    }

    public void dvdFullscreenOrDisclaimerEntered() {
    }

    public void dvdFullscreenOrDisclaimerLeft() {
    }

    public void chapterListEntered() {
        this.logger.sm.log(1000000, 131380);
        VideoContent videoContent = (VideoContent)this.contentMgr.getContent(4);
        videoContent.screenChanged(2);
    }

    public void chapterListExit() {
        this.logger.sm.log(1000000, 131381);
        VideoContent videoContent = (VideoContent)this.contentMgr.getContent(4);
        videoContent.screenChanged(3);
    }

    public void videoGroupListEntered() {
        this.logger.sm.log(1000000, 131382);
        VideoContent videoContent = (VideoContent)this.contentMgr.getContent(4);
        videoContent.screenChanged(0);
    }

    public void videoGroupListLeft() {
        this.logger.sm.log(1000000, 131383);
        VideoContent videoContent = (VideoContent)this.contentMgr.getContent(4);
        videoContent.screenChanged(1);
    }

    public void videoChildlockPassInputEntered() {
        this.logger.sm.log(1000000, 131384);
        VideoContent videoContent = (VideoContent)this.contentMgr.getContent(4);
        videoContent.screenChanged(4);
    }

    public void videoChildlockPassNewEntered() {
        this.logger.sm.log(1000000, 131385);
        VideoContent videoContent = (VideoContent)this.contentMgr.getContent(4);
        videoContent.screenChanged(5);
    }

    public void avListEntered() {
        this.logger.sm.log(1000000, 131386);
        AVContent aVContent = (AVContent)this.contentMgr.getContent(6);
        aVContent.avListEntered();
    }

    public void avListLeft() {
        this.logger.sm.log(1000000, 131387);
        AVContent aVContent = (AVContent)this.contentMgr.getContent(6);
        aVContent.avListLeft();
    }

    public void videoSettingLeft(int n) {
        this.logger.sm.log(1000000, 131388, (long)n);
        this.displayMgr.videoSettingLeft(n);
    }

    public void setupEntered(int n) {
    }

    public void importSelectionAborted() {
        this.logger.sm.log(1000000, 131389);
        this.transCtrl.importSelectionAborted();
    }

    public void deletionSelectionAborted() {
        this.logger.sm.log(1000000, 131390);
    }

    public void combiMediaListEntered(int n) {
        this.logger.sm.log(1000000, 131391, (long)n);
        this.combiHandler.combiMediaListEntered(n);
    }

    public void joinListCursors() {
        this.logger.sm.log(1000000, 131392);
        MediaContent mediaContent = this.contentMgr.getActiveContent();
        if (mediaContent != null) {
            mediaContent.joinListCursors(0);
        }
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
        this.msgService = messageDistributor;
    }

    public void processMessage(int n) {
        switch (n) {
            case 39: {
                this.logger.main.log(1000000, 131393);
                if (this.config.isSourceInstalled(6)) {
                    this.factorySettings.reset(3);
                    break;
                }
                this.logger.main.log(1000000, 131394);
                this.factorySettings.reset(0);
                break;
            }
            case 40: {
                this.logger.main.log(1000000, 131395);
                this.factorySettings.reset(0);
                break;
            }
            case 30: {
                MediaContent mediaContent2 = this.contentMgr.getContent(5);
                if (mediaContent2 != null) {
                    mediaContent2.resetSettings();
                }
                MediaContent mediaContent;
                if ((mediaContent = this.contentMgr.getContent(6)) != null) {
                    mediaContent.resetSettings();
                }
                this.getDisplayManager().resetSettings();
                break;
            }
        }
    }

    void sendMessage(int n) {
        if (this.msgService != null) {
            this.logger.main.log(1000000, "send message %1", (long)n);
            this.msgService.sendMessage(n);
        } else {
            this.logger.main.log(1000000, "unable to send message as message service is unavailable");
        }
    }

    public void setLanguage(int n) {
        this.languageController.setLanguage(n);
    }

    public void processPowerEvent(int n) {
        switch (n) {
            case 1: 
            case 2: {
                this.on = true;
                break;
            }
            default: {
                this.on = false;
            }
        }
    }

    public boolean isOn() {
        return this.on;
    }

    public void handleFailedTransaction(HMIModelApp hMIModelApp, Exception exception) {
        this.logger.main.log(10000, 131396, (long)hMIModelApp.getID(), (Throwable)exception);
        hMIModelApp.abortTransaction();
    }

    public DSIMedia getDSIMedia() {
        return this.dsiMedia;
    }

    void restoreAudio() {
        this.logger.main.log(1000000, 131397);
        this.audioMgr.setAudioFocus(true);
        ATIPServices.getSystemApp().getModelBank().combiCurrentAudioSourceChoice.setValue(1);
        this.sourceCtrl.reactivateSourceAudio();
    }

    void restoreLastMode() {
        this.logger.main.log(1000000, 131398);
        this.sourceCtrl.reactivateSource();
    }

    void fullInit() {
        this.logger.main.log(1000000, 131399);
        this.sourceCtrl.fullStartupDSI();
        this.sourceCtrl.initSchleuterSlideshow();
        this.transCtrl.start();
        this.getSDSHandler().fullInit();
    }

    void registerDisplayManager(DSIDisplayManagement dSIDisplayManagement) {
        this.getDisplayManager().registerDSI(dSIDisplayManagement);
    }

    boolean registerAudioManager(DSIAudioManagement dSIAudioManagement) {
        return this.audioMgr.registerAudioManager(dSIAudioManagement);
    }

    void deregisterAudioManager(DSIAudioManagement dSIAudioManagement) {
        this.audioMgr.deregisterAudioManager(dSIAudioManagement);
    }

    boolean registerSource(DSIBase dSIBase, int n) {
        if (dSIBase instanceof DSIMedia) {
            this.dsiMedia = (DSIMedia)dSIBase;
        }
        return this.sourceCtrl.registerSourceDSI(dSIBase, n);
    }

    void deregisterSource(DSIBase dSIBase, int n) {
        this.sourceCtrl.deregisterSourceDSI(dSIBase, n);
    }

    boolean registerRecorder(DSIMediaRecorder dSIMediaRecorder) {
        return this.transCtrl.registerDSI(dSIMediaRecorder);
    }

    void deregisterRecorder(DSIMediaRecorder dSIMediaRecorder) {
        this.transCtrl.unregisterDSI(dSIMediaRecorder);
    }

    private class HardKeyListener
    implements ButtonListener {
        private HardKeyListener() {
        }

        public void keyPressed(final int n) {
            MediaPlayer.this.logger.hmi.log(10000000, 131400, n);
            switch (n) {
                case 20107:
                case 20108: {
                    if (((ChoiceModelApp)ATIPServices.getSystemApp().getModel(70)).getValue() == 0) {
                        if (!MediaPlayer.this.audioMgr.isStandbyMuted()) {
                            final MediaContent activeContent = MediaPlayer.this.contentMgr.getActiveContent();
                            if (activeContent != null) {
                                final ButtonListener hardKeyListener = activeContent.getHardKeyListener();
                                if (hardKeyListener != null) {
                                    hardKeyListener.keyPressed(n);
                                }
                            }
                        }
                    }
                    else {
                        MediaPlayer.this.logger.hmi.log(10000000, 131401, n);
                    }
                    break;
                }
                default: {
                    MediaPlayer.this.logger.hmi.log(100000, 131402, n);
                    break;
                }
            }
        }

        public void keyTyped(final int n) {
            MediaPlayer.this.logger.hmi.log(10000000, 131403, n);
            switch (n) {
                case 20107:
                case 20108: {
                    if (((ChoiceModelApp)ATIPServices.getSystemApp().getModel(70)).getValue() == 0) {
                        if (!MediaPlayer.this.audioMgr.isStandbyMuted()) {
                            final MediaContent activeContent = MediaPlayer.this.contentMgr.getActiveContent();
                            if (activeContent != null) {
                                final ButtonListener hardKeyListener = activeContent.getHardKeyListener();
                                if (hardKeyListener != null) {
                                    hardKeyListener.keyTyped(n);
                                }
                            }
                        }
                    }
                    else {
                        MediaPlayer.this.logger.hmi.log(10000000, 131401, n);
                    }
                    break;
                }
                default: {
                    MediaPlayer.this.logger.hmi.log(100000, 131404, n);
                    break;
                }
            }
        }

        public void keyReleased(final int n) {
            MediaPlayer.this.logger.hmi.log(10000000, 131405, n);
            switch (n) {
                case 20107:
                case 20108: {
                    if (((ChoiceModelApp)ATIPServices.getSystemApp().getModel(70)).getValue() == 0) {
                        final MediaContent activeContent = MediaPlayer.this.contentMgr.getActiveContent();
                        if (activeContent != null) {
                            final ButtonListener hardKeyListener = activeContent.getHardKeyListener();
                            if (hardKeyListener != null) {
                                hardKeyListener.keyReleased(n);
                            }
                        }
                    }
                    else {
                        MediaPlayer.this.logger.hmi.log(10000000, 131401, n);
                    }
                    break;
                }
                default: {
                    MediaPlayer.this.logger.hmi.log(100000, 131406, n);
                    break;
                }
            }
        }
    }
}

