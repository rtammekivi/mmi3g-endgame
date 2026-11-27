/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sdsmanager.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.GCFList;
import de.audi.atip.sds.SDSCall;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.statemachine.ap.SDSManagerActionProxy;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.sdsmanager.app.AppSDSManager;
import de.audi.tghu.sdsmanager.app.SDSAdapter;
import de.audi.tghu.sdsmanager.app.SDSAudioHandler;
import de.audi.tghu.sdsmanager.app.SDSDispatcher;
import de.audi.tghu.sdsmanager.app.SDSStorageHandler;
import de.audi.tghu.sdsmanager.app.TemicSDSApplication;
import de.audi.tghu.settings.app.LanguageProcessor;
import de.audi.tghu.settings.app.SettingsModelBank;
import java.util.NoSuchElementException;
import java.util.StringTokenizer;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sss.DSISSSListener;

final class TemicSDSAdapter
extends SDSAdapter
implements SpeedThresholdListener,
DSISSSListener,
ChoiceListener,
TimerListener,
MessageListener,
PowerEventListener {
    private static SystemModelBank sysModels = SysApp.getInstance().getModelBank();
    private static final int CMD_TYPE_NONE = 0;
    private static final int CMD_TYPE_CALL = 1;
    private static final int CMD_TYPE_ABRT = 2;
    private static final long ABORT_TIMEOUT = 30000L;
    private static final long RESUME_TIMEOUT = 1500L;
    private String srcAddr;
    private String callNumber;
    private int commandID;
    private String gcfName;
    private String gcfParameters;
    private int eventID;
    private int categoryID;
    private String devicesGCFString;
    private boolean beepOn;
    private boolean expertMode;
    private final boolean quickMode;
    private boolean gcfReady;
    private boolean waitingforLanguage;
    private boolean ddsEventConsumed;
    private boolean helpActive;
    private Timer resumeTimer;
    private Timer abortTimer;
    private int resumeContextID;
    private SettingsModelBank settingsModels;
    private SDSManagerActionProxy vcHandler;
    private SDSStorageHandler storageHandler;
    private boolean registeringSDSCalls;
    private boolean volumeSettingActive;

    TemicSDSAdapter(SDSManagerActionProxy sDSManagerActionProxy, LogChannel logChannel, SettingsModelBank settingsModelBank) {
        super((LogChannel)logChannel);
        this.commandID = SDSCallContainer.NOT_FOUND.id;
        this.quickMode = true;
        this.gcfReady = false;
        this.waitingforLanguage = false;
        this.ddsEventConsumed = false;
        this.helpActive = false;
        this.resumeContextID = GCFContainer.SYSTEM_VIDEO_DEFAULT.id;
        this.registeringSDSCalls = false;
        this.volumeSettingActive = false;
        this.vcHandler = sDSManagerActionProxy;
        SDSAdapter.attributes = new short[]{1, 2};
        this.settingsModels = settingsModelBank;
        this.storageHandler = new SDSStorageHandler((LogChannel)this.lc, (StorageManager)Framework.getStorageManager());
        this.initDialogSettingsFromStorage();
        this.setupDevices();
        this.registerListeners();
        this.abortTimer = new Timer((String)"TemicSDSAdapterAbortTimer", (int)5, (LogChannel)logChannel, (TimerListener)this, (long)30000L, (boolean)true);
        this.resumeTimer = new Timer((String)"TemicSDSAdapterResumeTimer", (int)5, (LogChannel)logChannel, (TimerListener)this, (long)1500L, (boolean)true);
    }

    private void initDialogSettingsFromStorage() {
        this.beepOn = this.storageHandler.loadBeepOn();
        this.settingsModels.sdsPromptChoice.setValue((int)(this.beepOn ? 1 : 0));
        this.expertMode = this.storageHandler.loadExpertMode();
        this.settingsModels.sdsExpertModeChoice.setValue((int)(this.expertMode ? 1 : 0));
        this.settingsModels.sdsPosttrainingRecordedChoice.setValue((int)0);
        this.settingsModels.sdsPosttrainingSpeedChoice.setValue((int)0);
    }

    private void initDialogSettings() {
        this.storageHandler.storeBeepOn((boolean)true);
        this.beepOn = true;
        this.settingsModels.sdsPromptChoice.setValue((int)1);
        this.storageHandler.storeExpertMode((boolean)false);
        this.expertMode = false;
        this.settingsModels.sdsExpertModeChoice.setValue((int)0);
        this.settingsModels.sdsPosttrainingRecordedChoice.setValue((int)0);
        this.settingsModels.sdsPosttrainingSpeedChoice.setValue((int)0);
    }

    private void setupDevices() {
        if (SysConst.getSysConst(34) == 1) {
            super.lc.log(10000000, 1310898);
            super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_ADDB.id });
        }
        if (SysConst.getSysConst(22) != 0) {
            super.lc.log(10000000, 1310899);
            if (SysConst.getSysConst(37) == 1) {
                super.lc.log(10000000, 1310900);
                super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_MEDIA_CD.id });
            }
            if (SysConst.getSysConst(39) == 1) {
                super.lc.log(10000000, 1310901);
                super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_MEDIA_CDC_1.id, GCFContainer.SYSTEM_DEVICE_MEDIA_CDC_2.id });
            }
            if (SysConst.getSysConst(38) == 1) {
                if (!AppSDSManager.isAsiaVariant()) {
                    super.lc.log(10000000, 1310902);
                    super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_MEDIA_DVD.id });
                }
                else {
                    super.lc.log(10000000, 1310903);
                }
            }
            if (SysConst.getSysConst(40) == 1) {
                super.lc.log(10000000, 1310904);
                super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_MEDIA_DVDC_1.id, GCFContainer.SYSTEM_DEVICE_MEDIA_DVDC_2.id });
            }
            if (SysConst.getSysConst(35) == 1) {
                super.lc.log(10000000, 1310905);
                super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_MEDIA_JUKEBOX.id });
            }
            if (SysConst.getSysConst(45) != 0 || SysConst.getSysConst(46) == 1) {
                super.lc.log(10000000, 1310906);
                super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_TV.id });
            }
        }
        if (SysConst.getSysConst(23) == 1) {
            super.lc.log(10000000, 1310907);
            super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_NAVI.id });
        }
        if (SysConst.getSysConst(24) == 1) {
            super.lc.log(10000000, 1310908);
            super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_PHONE.id });
        }
        if (SysConst.getSysConst(25) != 0) {
            if (SysConst.getSysConst(31) == 1) {
                super.lc.log(10000000, 1310909);
                super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_TUNER_DAB.id });
            }
            else if (SysConst.getSysConst(32) == 1) {
                super.lc.log(10000000, 1310910);
                super.addDevices(new int[] { GCFContainer.SYSTEM_DEVICE_TUNER_SAT.id });
            }
        }
    }

    private void registerListeners() {
        this.settingsModels.sdsDeleteAllNameTagsButton.setButtonListener((ButtonListener)this);
        this.settingsModels.sdsPosttrainingAbortButton.setButtonListener((ButtonListener)this);
        this.settingsModels.sdsPosttrainingButton.setButtonListener((ButtonListener)this);
        this.settingsModels.sdsPosttrainingResetButton.setButtonListener((ButtonListener)this);
        TemicSDSAdapter.sysModels.sdsPttSpeechCdReadyButton.setButtonListener((ButtonListener)this);
        TemicSDSAdapter.sysModels.sdsPttUpdateButton.setButtonListener((ButtonListener)this);
        this.settingsModels.sdsPromptChoice.setChoiceListener((ChoiceListener)this);
        this.settingsModels.sdsExpertModeChoice.setChoiceListener((ChoiceListener)this);
        SysApp sysApp = SysApp.getInstance();
        this.lc.log((int)10000000, (int)1310911);
        sysApp.registerCallback((SpeedThresholdListener)this, (int)1);
    }

    private void registerSDSCalls() {
        super.lc.log(10000000, 1310912);
        this.registeringSDSCalls = true;
        this.sendGCFCommand("CTRL REGS SDSHMI GCF_VERSION='1.0' INFO='Speech Service of EBA' VERSION='1.0' CONFIG={}; ");
        SDSCall call;
        for (int size = SDSCall.size(), i = 1; i < size; ++i) {
            super.lc.log(10000000, 1310913, i, size - 1);
            call = SDSCall.getCall(i);
            super.lc.log(10000000, 1310914, call);
            if (call == null || call.name.equals("")) {
                super.lc.log(10000, 1310915, call);
            }
            else if (!AppSDSManager.isAsiaVariant() && call.isAsiaCall()) {
                super.lc.log(100000, 1310916, call);
            }
            else {
                this.sendGCFCommand(call.getGCFCommandRegShort());
            }
        }
        this.sendGCFCommand("CTRL REGF SDSHMI;");
        this.registeringSDSCalls = false;
        super.lc.log(10000000, 1310917);
    }

    private void sendGCFCommand(String string) {
        if (!AppSDSManager.getInstance().isSDSAvailable()) {
            this.lc.log((int)10000, (int)1310918, (boolean)this.gcfReady, (Object)string);
            return;
        }
        if (!this.gcfReady) {
            this.lc.log((int)10000, (int)1310919, (boolean)this.gcfReady, (Object)string);
            return;
        }
        try {
            this.dsiSSS.gcfCommand((String)string);
        }
        catch (DSIFatalException dSIFatalException) {
            this.lc.log((int)10000, (int)1310920, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.lc.log((int)10000, (int)1310921, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log((int)10000, (int)1310922);
        }
        this.lc.log((int)10000000, (int)1310923, (Object)string);
    }

    void sendGCFResponse(int n, String string, String string2) {
        if (n == SDSCallContainer.NOT_FOUND.id) {
            this.lc.log((int)10000, (int)1310924, (Object)string, (Object)string2, (long)((long)n));
            return;
        }
        if (this.commandID == SDSCallContainer.NOT_FOUND.id) {
            this.lc.log((int)100000, (int)1310925, (Object)string2);
        }
        if (!this.ignoreForDownlink((int)n)) {
            SDSAudioHandler.getInstance().setKeepDownlink((boolean)TemicSDSAdapter.checkForDownlink((String)string2));
        }
        String string3 = GCFConst.removeSuffix((String)string2, (String)"@@@KeepEntertainmentOff@@@");
        String string4 = this.gcfName;
        SDSCall sDSCall = SDSCall.getCall((int)n);
        if (sDSCall != null) {
            string4 = sDSCall.name;
        }
        this.commandID = SDSCallContainer.NOT_FOUND.id;
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append((String)"RESP ").append((String)this.srcAddr).append((char)':').append((String)string).append((char)' ').append((String)string4).append((char)' ').append((String)string3).append((char)';');
        this.sendGCFCommand((String)stringBuffer.toString());
    }

    private static boolean checkForDownlink(final String s) {
        return s != null && s.endsWith("@@@KeepEntertainmentOff@@@");
    }

    private boolean ignoreForDownlink(final int n) {
        return n == SDSCallContainer.SYSTEM_TEFILERELEASE.id || n == SDSCallContainer.SYSTEM_SESSIONEND.id;
    }

    void sendGCFEvent(GCFConst gCFConst) {
        this.eventID = gCFConst.id;
        if (this.eventID == GCFContainer.VOLUME.id) {
            this.setSDSVolumeSettingActive((boolean)true);
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append((String)"EVNT GDM NAME=").append((String)gCFConst.name).append((char)';').toString();
        this.lc.log((int)10000000, (int)1310926, (Object)stringBuffer);
        this.sendGCFCommand((String)stringBuffer.toString());
    }

    public void abortSDSSession() {
        this.lc.log((int)10000000, (int)1310927);
        AppSDSManager.getInstance().abortSDSSession((boolean)false);
    }

    public void abortSDSSession(boolean bl) {
        this.lc.log((int)10000000, (int)1310928, (boolean)bl);
        AppSDSManager.getInstance().abortSDSSession((boolean)bl);
    }

    public void sendResult(int n, int n2) {
        this.lc.log((int)10000000, (int)1310929, (long)((long)n), (long)((long)n2));
        if (n != this.commandID) {
            this.lc.log((int)100000, (int)1310930, (long)((long)n), (long)((long)this.commandID));
            return;
        }
        SDSCall sDSCall = SDSCall.getCall((int)n);
        String string = sDSCall.getDummyParameters();
        this.sendGCFResponse((int)n, (String)this.callNumber, (String)this.getParameter((int)n, (int)n2, (String)string));
    }

    public void sendResult(int n, String string, int n2) {
        this.lc.log((int)10000000, (int)1310931, (Object)string, (long)((long)n), (long)((long)n2));
        if (n != this.commandID) {
            this.lc.log((int)100000, (int)1310932, (long)((long)n), (long)((long)this.commandID));
        }
        String string2 = SDSCall.getCall((int)n).getDummyParameters();
        this.sendGCFResponse((int)n, (String)string, (String)this.getParameter((int)n, (int)n2, (String)string2));
    }

    public void sendResult(int n, String string) {
        this.lc.log((int)10000000, (int)1310933, (Object)string, (long)((long)n));
        if (n != this.commandID) {
            this.lc.log((int)10000, (int)1310930, (long)((long)n), (long)((long)this.commandID));
            return;
        }
        this.sendGCFResponse((int)n, (String)this.callNumber, (String)string);
    }

    public void sendResult(int n, String string, String string2) {
        this.lc.log((int)10000000, (int)1310934, (Object)string, (Object)string2, (long)((long)n));
        if (n != this.commandID) {
            this.lc.log((int)100000, (int)1310932, (long)((long)n), (long)((long)this.commandID));
        }
        this.sendGCFResponse((int)n, (String)string, (String)string2);
    }

    private String getParameter(int n, int n2, String string) {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append((String)GCFConst.getName((int)n, (int)GCFContainer.SDS_RESULT_NAME.id)).append((String)"=").append((String)GCFConst.getName((int)n, (int)n2)).append((char)' ').append((String)string);
        return stringBuffer.toString();
    }

    public void sendSDSEvent(int n) {
        this.sendSDSEvent((int)n, (int)0);
    }

    public void sendSDSEvent(int n, int n2) {
        this.lc.log((int)10000000, (int)1310935, (long)((long)n), (long)((long)n2));
        GCFConst gCFConst = this.retrieveGCFEvent((int)n);
        if (gCFConst == null) {
            this.lc.log((int)100000, (int)1310937, (long)((long)n));
            return;
        }
        this.lc.log((int)10000000, (int)1310938, (Object)gCFConst);
        this.categoryID = n2;
        if (TemicSDSAdapter.isDDSConsumer((int)n)) {
            this.lc.log((int)10000000, (int)1310939);
            this.ddsEventConsumed = true;
        }
        AppSDSManager.getInstance().setWaitForActiveState((boolean)true);
        this.sendGCFEvent((GCFConst)gCFConst);
    }

    private static boolean isDDSConsumer(final int n) {
        return n == GCFContainer.SELECT.id || n == GCFContainer.SILENT_ABORT.id || n == GCFContainer.PAUSE_RELEASE.id || n == GCFContainer.VE_READOUT.id;
    }

    private GCFConst retrieveGCFEvent(int n) {
        GCFConst gCFConst;
        AppSDSManager appSDSManager = AppSDSManager.getInstance();
        try {
            gCFConst = GCFConst.getGCFConst(n);
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            this.lc.log(10000, 1310940, (long)n);
            return null;
        }
        if ((n == GCFContainer.ABORT.id || n == GCFContainer.SILENT_ABORT.id || n == GCFContainer.PAUSE_RELEASE.id) && this.abortTimer.isRunning()) {
            this.lc.log(10000000, "retrieveGCFEvent: gcfEvent=%1, canceling abort timer!", (Object)gCFConst);
            this.abortTimer.cancel();
        }
        if (appSDSManager.isPTTBlocked() && TemicSDSAdapter.startsDialog(n)) {
            this.lc.log(10000000, 1310941, (Object)gCFConst);
            return null;
        }
        if ((appSDSManager.isADBLoading() || appSDSManager.isMPLoading()) && TemicSDSAdapter.startsDialog(n)) {
            this.lc.log(10000000, 1310942, (Object)gCFConst);
            return null;
        }
        if (this.isSDSVolumeSettingActive() && n == GCFContainer.PAUSE.id) {
            this.lc.log(10000000, 1310943, (Object)gCFConst);
            return null;
        }
        if (this.isSDSInactive() && n == GCFContainer.PAUSE.id) {
            this.lc.log(10000000, 1310944, (Object)gCFConst);
        }
        if (this.waitingforLanguage && n != GCFContainer.LANGUAGE_CHANGE.id) {
            this.lc.log(10000000, 1310946, (Object)gCFConst);
            return null;
        }
        if (this.isSDSPaused() && (n == GCFContainer.ABORT.id || n == GCFContainer.SILENT_ABORT.id)) {
            this.lc.log(10000000, "retrieveGCFEvent: Session aborted while paused, releasing audio connections!");
            SDSAudioHandler.getInstance().releaseSDSAudioConnection(true);
        }
        if (n == GCFContainer.PAUSE.id) {
            this.lc.log(10000000, 1310949);
            if (!this.abortTimer.isRunning()) {
                this.abortTimer.start();
            }
        }
        return gCFConst;
    }

    private static boolean startsDialog(final int n) {
        return n == GCFContainer.POSTTRAINING.id || n == GCFContainer.VE_READOUT.id;
    }

    public void sendSDSResumeEvent(int n, boolean bl) {
        if (this.retrieveGCFEvent((int)GCFContainer.PAUSE_RELEASE.id) == null) {
            this.lc.log((int)100000, (int)1310951);
            return;
        }
        if (this.resumeContextID == n) {
            this.lc.log((int)10000, (int)1310952, (Object)GCFConst.getGCFConst((int)n));
            return;
        }
        this.lc.log((int)10000000, (int)1310953);
        this.ddsEventConsumed = true;
        if (bl) {
            this.lc.log((int)10000000, (int)1310954);
            this.resumeSDS();
            return;
        }
        this.lc.log((int)10000000, (int)1310955, (long)1500L);
        if (!this.resumeTimer.isRunning()) {
            this.resumeTimer.start();
        }
    }

    private void resumeSDS() {
        this.lc.log((int)10000000, (int)1310956);
        AppSDSManager.getInstance().setWaitForActiveState((boolean)true);
        this.resumeContextID = GCFContainer.SYSTEM_VIDEO_DEFAULT.id;
        this.sendSDSEvent((int)GCFContainer.PAUSE_RELEASE.id);
    }

    public boolean startDDSPress() {
        this.lc.log((int)10000000, (int)1310957);
        this.ddsEventConsumed = this.consumeDDSEvent();
        return AppSDSManager.getInstance().getDialogActiveState();
    }

    private boolean consumeDDSEvent() {
        final int retrieveVideoContextID = SDSDispatcher.getInstance().retrieveVideoContextID();
        if (retrieveVideoContextID == 24) {
            super.lc.log(10000000, 1310958);
            return true;
        }
        if (retrieveVideoContextID == 25) {
            super.lc.log(10000000, 1310959);
            return true;
        }
        return false;
    }

    public void endDDSPress() {
        this.lc.log((int)10000000, (int)1310960);
        if (this.ddsEventConsumed) {
            this.lc.log((int)10000000, (int)1310961);
            return;
        }
        this.lc.log((int)10000000, (int)1310962);
        AppSDSManager.getInstance().abortSDSSession((boolean)false);
    }

    public int getActiveCommandID() {
        SDSCall sDSCall = SDSCall.getCall((int)this.commandID);
        this.lc.log((int)10000000, (int)1310963, (Object)(sDSCall == null ? "UNK" : sDSCall.name), (long)((long)this.commandID));
        return this.commandID;
    }

    void startSession() {
        this.lc.log((int)10000000, (int)1310747);
        this.sendGCFEvent((GCFConst)GCFContainer.PTT);
    }

    void abortSession(boolean bl) {
        this.lc.log((int)10000000, (int)1310964, (boolean)bl);
        ChoiceModelApp choiceModelApp = TemicSDSAdapter.sysModels.sdsStatusChoice;
        choiceModelApp.setValue((int)0);
        this.lc.log((int)10000000, (int)1310965, (long)((long)choiceModelApp.getValue()));
        this.sendSDSEvent((int)(bl ? GCFContainer.SILENT_ABORT.id : GCFContainer.ABORT.id));
    }

    void sendPTTChoice() {
        this.lc.log((int)10000000, (int)1310966);
        this.sendGCFEvent((GCFConst)GCFContainer.PTT);
    }

    protected void devicesChanged() {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_DEVICES_GET_RESULT.appendObject((StringBuffer)stringBuffer, (Object)GCFContainer.SYSTEM_RESULT_OK);
        stringBuffer.append((Object)GCFContainer.SYSTEM_DEVICES_LIST).append((String)"={");
        int n = 0;
        int n2 = this.devices.size();
        for (n = 0; n < n2; ++n) {
            stringBuffer.append((Object)GCFConst.getGCFConst((int)((Integer)this.devices.get((int)n)).intValue())).append((char)',');
        }
        if (n > 0) {
            stringBuffer.setLength((int)(stringBuffer.length() - 1));
        }
        stringBuffer.append((char)'}');
        this.devicesGCFString = stringBuffer.toString();
    }

    public boolean isSDSPaused() {
        return this.eventID == GCFContainer.PAUSE.id;
    }

    public boolean isSDSReady() {
        return this.gcfReady;
    }

    boolean isSDSWaitingForLanguage() {
        return this.waitingforLanguage;
    }

    public void resetSDS() {
        this.lc.log((int)10000000, (int)1310967);
        this.initDialogSettings();
        AppSDSManager appSDSManager = AppSDSManager.getInstance();
        appSDSManager.setLanguageLoading((boolean)false);
        this.sendSDSEvent((int)GCFContainer.VE_DELETE_ALL.id);
        this.sendSDSEvent((int)GCFContainer.POSTTRAINING_DELETE.id);
        AppSDSManager.getInstance().abortSDSSession((boolean)false);
    }

    boolean isSDSHelpActive() {
        return this.helpActive;
    }

    void setLanguage(final String language) {
        super.lc.log(10000000, 1310968, language);
        try {
            super.dsiSSS.setLanguage(language);
        }
        catch (final DSIFatalException ex) {
            super.lc.log(10000, 1310969, ex);
        }
        catch (final DSINonFatalException ex2) {
            super.lc.log(10000, 1310970, ex2);
        }
        catch (final NullPointerException ex3) {
            super.lc.log(10000, 1310971);
        }
    }

    boolean isSDSEnding() {
        return this.commandID == SDSCallContainer.SYSTEM_SESSIONEND.id;
    }

    boolean isSDSAborting() {
        return this.eventID == GCFContainer.ABORT.id;
    }

    public boolean isSDSInactive() {
        boolean bl = AppSDSManager.getInstance().getDialogActiveState();
        this.lc.log((int)10000000, (int)1310972, (Object)(bl ? "" : "in"));
        return !bl;
    }

    boolean isSDSVolumeSettingActive() {
        return this.isVolumeSettingActive();
    }

    public void setSDSVolumeSettingActive(boolean bl) {
        this.setVolumeSettingActive((boolean)bl);
    }

    boolean isRegisteringSDSCalls() {
        return this.registeringSDSCalls;
    }

    public void gcfCommand(String string) {
        this.lc.log((int)10000000, (int)1310974, (Object)string);
        int n = this.parseCommand((String)string);
        if (n == 0) {
            this.lc.log((int)10000, (int)1310975, (Object)string);
            return;
        }
        if (this.isSDSEnding() || this.isSDSInactive()) {
            SDSAudioHandler.getInstance().sendPendingStopAudioDone();
        }
        if (this.commandID == SDSCallContainer.NOT_FOUND.id) {
            this.lc.log((int)10000, (int)0x140100, (Object)this.gcfName);
            return;
        }
        if (n == 2) {
            this.lc.log((int)10000000, (int)0x140101, (Object)this.gcfName);
            this.sendResult((int)this.commandID, (String)this.callNumber, (int)GCFContainer.SDS_OK.id);
            return;
        }
        AppSDSManager.getInstance().retrieveRecognizerMode((int)this.commandID, (String)this.gcfParameters);
        if (!SDSDispatcher.getInstance().dispatchSDSCommand((int)this.commandID, (String)this.callNumber, (String)this.gcfParameters, (int)this.categoryID)) {
            this.sendResult((int)this.commandID, (String)this.callNumber, (int)GCFContainer.SDS_ERROR.id);
        }
        this.lc.log((int)10000000, (int)1310978, (Object)string);
    }

    private int parseCommand(String string) {
        int n = 0;
        if (string == null) {
            this.lc.log((int)10000, (int)1310979);
            return n;
        }
        String string2 = string;
        int n2 = string2.length() - 1;
        if (string2.charAt((int)n2) == ';') {
            string2 = string2.substring((int)0, (int)n2);
        }
        StringTokenizer stringTokenizer = new StringTokenizer((String)string2, (String)" \t\n\r");
        try {
            String string3 = stringTokenizer.nextToken();
            if (string3.equals((Object)"CALL")) {
                n = 1;
            } else if (string3.equals((Object)"ABRT")) {
                n = 2;
            } else {
                this.lc.log((int)100000, (int)0x140104, (Object)string2);
                return n;
            }
            this.srcAddr = stringTokenizer.nextToken((String)" \t\n\r:");
            this.callNumber = stringTokenizer.nextToken();
            this.gcfName = stringTokenizer.nextToken((String)" \t\n\r");
            int n3 = SDSCall.getID((String)this.gcfName);
            this.commandID = n3 == -1 ? SDSCallContainer.NOT_FOUND.id : n3;
            this.gcfParameters = stringTokenizer.hasMoreTokens() ? stringTokenizer.nextToken((String)"") : null;
        }
        catch (NoSuchElementException noSuchElementException) {
            this.lc.log((int)10000, (int)1310981, (Object)string2);
        }
        return n;
    }

    public void updateGcfState(final int n, final int n2) {
        super.lc.log(10000000, 1310982, n);
        if (n2 != 1) {
            super.lc.log(10000000, 1310983, n2);
            return;
        }
        switch (n) {
            case 0: {
                this.gcfReady = false;
                break;
            }
            case 1: {
                final boolean gcfReady = this.gcfReady;
                this.gcfReady = true;
                final ChoiceModelApp sdsStatusChoice = TemicSDSAdapter.sysModels.sdsStatusChoice;
                sdsStatusChoice.setValue(0);
                super.lc.log(10000000, 1310984, sdsStatusChoice.getValue());
                if (!gcfReady) {
                    super.lc.log(10000000, 1310985);
                    ATIPThreadPool.getDefault().execute(new SDSCallRegistrator());
                    break;
                }
                break;
            }
            default: {
                super.lc.log(10000, 1310986, n);
                break;
            }
        }
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
        this.lc.log((int)10000000, (int)1310987, (Object)GCFList.strArrayToGCFListStr(stringArray));
        if (n != 1) {
            this.lc.log((int)10000000, (int)1310988, (long)((long)n));
            return;
        }
        AppSDSManager.getInstance().setLanguages(stringArray);
    }

    String getLanguageGCFString() {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_LANGUAGE_GET_RESULT.appendObject((StringBuffer)stringBuffer, (Object)GCFContainer.SYSTEM_RESULT_OK);
        GCFContainer.SYSTEM_LANGUAGE.appendString((StringBuffer)stringBuffer, (String)AppSDSManager.getInstance().getLanguage());
        return stringBuffer.toString();
    }

    public void setLanguage(int n) {
        this.lc.log((int)10000000, (int)1310989, (long)((long)n));
    }

    public void asyncException(int n, String string, int n2) {
        this.lc.log((int)100000, (int)1310990, (Object)new Integer((int)n), (Object)string, (Object)new Integer((int)n2));
    }

    public void itemSelected(final int n, final int n2, final int n3) {
        super.lc.log(10000000, 1310991);
        switch (n) {
            case 110101: {
                this.beepOn = (n2 != 0);
                this.storageHandler.storeBeepOn(this.beepOn);
                this.settingsModels.sdsPromptChoice.setValue(n2);
                super.lc.log(10000000, 1310992, this.beepOn);
                this.sendGCFEvent(GCFContainer.SETTINGS_CHANGE);
                break;
            }
            case 110090: {
                this.expertMode = (n2 != 0);
                this.storageHandler.storeExpertMode(this.expertMode);
                this.settingsModels.sdsExpertModeChoice.setValue(n2);
                this.sendGCFEvent(GCFContainer.SETTINGS_CHANGE);
                super.lc.log(10000000, 1310993, this.expertMode);
                break;
            }
            default: {
                super.lc.log(10000, 1310994, n);
                break;
            }
        }
    }

    public void keyPressed(int n) {
        this.lc.log((int)10000000, (int)1310995, (long)((long)n));
    }

    public void keyReleased(int n) {
        this.lc.log((int)10000000, (int)1310995, (long)((long)n));
    }

    public void keyTyped(final int n) {
        super.lc.log(10000000, 1310996, n);
        final AppSDSManager instance = AppSDSManager.getInstance();
        switch (n) {
            case 110089: {
                super.lc.log(10000000, 1310997);
                this.sendSDSEvent(GCFContainer.VE_DELETE_ALL.id);
                this.settingsModels.sdsDeleteAllNameTagsButton.fireEvent(0);
                break;
            }
            case 110095: {
                super.lc.log(10000000, 1310998);
                this.sendSDSEvent(GCFContainer.POSTTRAINING_ABORT.id);
                break;
            }
            case 110093: {
                this.keyTypedSDSPostTrainingButton();
                break;
            }
            case 110098: {
                super.lc.log(10000000, 1310999);
                this.sendSDSEvent(GCFContainer.POSTTRAINING_DELETE.id);
                this.settingsModels.sdsPosttrainingResetButton.fireEvent(0);
                break;
            }
            case 319: {
                super.lc.log(10000000, "TemicSDSAdapter#keyTyped: PTTSpeechCDReadyButton typed!");
                LanguageProcessor.startLangChangeFromPopup();
                TemicSDSAdapter.sysModels.settingsLangInfoDirectJumpChoice.setValue(1);
                instance.removeCurrentPopup();
                TemicSDSAdapter.sysModels.sdsPttSpeechCdReadyButton.fireEvent(0);
                break;
            }
            case 320: {
                super.lc.log(10000000, "TemicSDSAdapter#keyTyped: PTTUpdateButton typed!");
                LanguageProcessor.startLangChangeFromPopup();
                TemicSDSAdapter.sysModels.settingsLangInfoDirectJumpChoice.setValue(1);
                instance.removeCurrentPopup();
                TemicSDSAdapter.sysModels.sdsPttUpdateButton.fireEvent(0);
                break;
            }
            default: {
                super.lc.log(10000, 1311000, n);
                break;
            }
        }
    }

    private void keyTypedSDSPostTrainingButton() {
        this.lc.log((int)10000000, (int)1311001);
        ChoiceModelApp choiceModelApp = this.settingsModels.sdsPosttrainingSuccessfulChoice;
        choiceModelApp.setValue((int)0);
        if (this.settingsModels.sdsPosttrainingSpeedChoice.getValue() == 1) {
            this.lc.log((int)10000000, (int)1311002);
            choiceModelApp.setStatus((int)1);
            this.settingsModels.sdsPosttrainingButton.fireEvent((int)0);
            return;
        }
        this.lc.log((int)10000000, (int)1311003);
        TemicSDSApplication.resetPostTrainingData();
        this.lc.log((int)10000000, (int)1311004);
        this.sendSDSEvent((int)GCFContainer.POSTTRAINING.id);
        choiceModelApp.setStatus((int)0);
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
        this.lc.log((int)10000000, (int)1311005, (Object)messageDistributor);
    }

    public void processMessage(final int n) {
        super.lc.log(10000000, 1311006, n);
        switch (n) {
            case 28: {
                super.lc.log(10000000, 1311007);
                this.resetSDS();
                break;
            }
            case 34: {
                super.lc.log(10000000, "processMessage: Units changed, sending SDS event!");
                this.sendGCFEvent(GCFContainer.SETTINGS_CHANGE);
                break;
            }
            default: {
                super.lc.log(10000000, 1311008, n);
                break;
            }
        }
    }

    public void exceedsUpperThreshold() {
        this.lc.log((int)10000000, (int)1311009);
        this.settingsModels.sdsPosttrainingSpeedChoice.setValue((int)1);
        this.sendSDSEvent((int)GCFContainer.CAR_MOVING.id);
    }

    public void belowLowerThreshold() {
        this.lc.log((int)10000000, (int)1311010);
        this.settingsModels.sdsPosttrainingSpeedChoice.setValue((int)0);
    }

    public void fireTimer(Timer timer) {
        if (timer == this.resumeTimer) {
            this.lc.log((int)10000000, (int)1311011);
            this.resumeSDS();
        }
        else {
            if (timer == this.abortTimer) {
                this.lc.log((int)10000000, (int)1311012);
                this.abortSDSSession((boolean)true);
            }
            else {
                this.lc.log((int)10000, (int)1311013, (Object)timer);
            }
        }
    }

    public void cancelTimer(Timer timer) {
        this.lc.log((int)10000000, (int)1311014, (Object)timer);
    }

    public void addVideoContext(int n) {
        this.lc.log((int)10000000, (int)1311015, (long)((long)n));
        this.vcHandler.enterVideoContext((int)n);
    }

    public void removeVideoContext(int n) {
        this.lc.log((int)10000000, (int)1311016, (long)((long)n));
        this.vcHandler.exitVideoContext((int)n);
    }

    public void processPowerEvent(final int n) {
        super.lc.log(10000000, 1311017, n);
        switch (n) {
            case 3: {
                super.lc.log(10000000, "processPowerEvent: Standby reached, aborting SDS session!");
                this.abortSDSSession();
                break;
            }
            case 4: {
                super.lc.log(10000000, "processPowerEvent: Standby/shutdown reached, sending shutdown event and aborting SDS session!");
                this.sendGCFEvent(GCFContainer.DIALOG_SHUTDOWN);
                this.abortSDSSession();
                break;
            }
            default: {
                super.lc.log(100000, 1311019, n);
                break;
            }
        }
    }

    String getDevicesGCFString() {
        return this.devicesGCFString;
    }

    boolean getBeepOn() {
        return this.beepOn;
    }

    boolean getExpertMode() {
        return this.expertMode;
    }

    boolean getQuickMode() {
        this.getClass();
        return true;
    }

    int getCommandID() {
        return this.commandID;
    }

    void setCommandID(int n) {
        this.commandID = n;
    }

    void setGCFReady(boolean bl) {
        this.gcfReady = bl;
    }

    int getEventID() {
        return this.eventID;
    }

    int getCategoryID() {
        return this.categoryID;
    }

    public void setWaitingforLanguage(boolean bl) {
        this.waitingforLanguage = bl;
        this.lc.log((int)10000000, (int)1311020, (boolean)this.waitingforLanguage);
    }

    Timer getAbortTimer() {
        return this.abortTimer;
    }

    Timer getResumeTimer() {
        return this.resumeTimer;
    }

    SettingsModelBank getSettingsModels() {
        return this.settingsModels;
    }

    boolean getHelpActive() {
        return this.helpActive;
    }

    void setHelpActive(boolean bl) {
        this.helpActive = bl;
    }

    boolean isVolumeSettingActive() {
        this.lc.log((int)10000000, (String)"isVolumeSettingActive: volumeSettingActive=%1!", (boolean)this.volumeSettingActive);
        return this.volumeSettingActive;
    }

    void setVolumeSettingActive(boolean bl) {
        this.volumeSettingActive = bl;
        this.lc.log((int)10000000, (String)"setVolumeSettingActive: volumeSettingActive=%1!", (boolean)this.volumeSettingActive);
    }

    class SDSCallRegistrator
    implements Runnable {
        SDSCallRegistrator() {
        }

        public void run() {
            Thread.currentThread().setName((String)(Thread.currentThread().getName() + "SDSCallRegistrator"));
            ((TemicSDSAdapter)TemicSDSAdapter.this).registerSDSCalls();
        }
    }
}

