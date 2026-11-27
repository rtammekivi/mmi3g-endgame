// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tim;

import de.audi.atip.msg.MessageDistributor;
import org.dsi.ifc.timtuner.TIMTimer;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.hmi.modelaccess.MetricsModelApp;
import de.audi.atip.sysapp.SysApp;
import org.dsi.ifc.timtuner.TIMMessage;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import org.dsi.ifc.base.DSIListener;
import de.audi.tghu.info.app.InfoHMIApplication;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.commandlist.CommandListManager;
import de.audi.tghu.tts.TTSManager;
import de.audi.atip.log.LogChannel;
import java.util.Calendar;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.timtuner.DSITIMTuner;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.tghu.info.app.tim.InfoAudioMgmt;
import de.audi.tghu.info.app.tim.TIMMessageRow;
import de.audi.tghu.info.app.tim.TIMTunerDefaultListener;
import de.audi.tghu.info.app.tim.TIMTunerListener;
import de.audi.tghu.info.app.tim.TIMTunerModelListener;
import org.dsi.ifc.timtuner.TIMStatus;
import de.audi.atip.hmi.model.ListCell;
import java.util.Date;

public class AppTIMTuner implements MessageListener
{
    private short timerId1;
    private short timerId2;
    private DSITIMTuner dsiTimTuner;
    private DSIAudioManagement dsiAudioManagement;
    private InfoAudioMgmt audioHandler;
    private TIMActionState actionState;
    private Calendar cal;
    private boolean timEntered;
    private TIMTunerDefaultListener timTunerHandler;
    private TIMTunerListener timTunerListener;
    private TIMTunerModelListener timTunerModelListener;
    private LogChannel logHmi;
    private LogChannel logMain;
    private int oldMessageIndex;
    private boolean reset;
    private boolean sdsCmdActive;
    private TTSManager ttsManager;
    private CommandListManager cmdListManager;
    
    public AppTIMTuner(final LogChannelFactory logChannelFactory, final InfoHMIApplication infoHMIApplication, final TTSManager ttsManager) {
        this.timerId1 = -1;
        this.timerId2 = -1;
        this.timEntered = false;
        this.oldMessageIndex = -1;
        this.reset = true;
        this.sdsCmdActive = false;
        this.logMain = logChannelFactory.getLogChannel("App.TIM.Main");
        this.logHmi = logChannelFactory.getLogChannel("App.TIM.HMI");
        this.ttsManager = ttsManager;
        this.actionState = new TIMActionState(-1, (short)(-1));
        this.timTunerModelListener = new TIMTunerModelListener(this, infoHMIApplication, logChannelFactory);
        this.audioHandler = new InfoAudioMgmt(this, logChannelFactory);
        this.timTunerHandler = new TIMTunerDefaultListener(this, logChannelFactory);
        this.cmdListManager = new CommandListManager(this.logMain, this.timTunerHandler);
        this.timTunerListener = new TIMTunerListener(this.cmdListManager, logChannelFactory);
        this.cal = Calendar.getInstance();
    }
    
    private short getCurrentMsgId() {
        final InfoModelBank models = ModelAccess.getModels();
        final int selected = models.tpMemoList.getSelected();
        final TIMMessageRow timMessageRow = new TIMMessageRow();
        models.tpMemoList.getRow(selected, timMessageRow.getCells());
        return timMessageRow.getMessageID();
    }
    
    void setReset(final boolean reset) {
        this.reset = reset;
    }
    
    boolean isTIMEntered() {
        return this.timEntered;
    }
    
    public TIMTunerDefaultListener getTIMTunerDefaultListener() {
        return this.timTunerHandler;
    }
    
    public CommandListManager getCmdListManager() {
        return this.cmdListManager;
    }
    
    public TIMTunerListener getTIMTunerListener() {
        return this.timTunerListener;
    }
    
    public TIMTunerModelListener getTIMTunerModelListener() {
        return this.timTunerModelListener;
    }
    
    public InfoAudioMgmt getAudioListener() {
        return this.audioHandler;
    }
    
    public void setTIMTunerService(final DSITIMTuner dsiTimTuner) {
        this.dsiTimTuner = dsiTimTuner;
        try {
            this.dsiTimTuner.setNotification(new short[] { 1, 2, 3, 5 }, this.timTunerListener);
        }
        catch (final DSIFatalException ex) {
            this.logMain.log(10000, "[AppTIMTuner#setTIMTunerService] %1: cannot register as listener with %2" + ex, DSITIMTuner.class.getName());
        }
        catch (final DSINonFatalException ex2) {
            this.logMain.log(100000, 327766, ex2, DSITIMTuner.class.getName());
        }
    }
    
    public void setAudioManagementService(final DSIBase dsiBase) {
        this.dsiAudioManagement = (DSIAudioManagement)dsiBase;
        this.audioHandler.setAudioManagementDSI(this.dsiAudioManagement);
    }
    
    public void stop() {
        this.timTunerHandler.stop();
        this.audioHandler.stop();
        this.timTunerModelListener.stop();
        this.audioHandler = null;
        this.timTunerHandler = null;
        this.dsiAudioManagement = null;
        this.dsiTimTuner = null;
        this.timTunerModelListener = null;
        this.logHmi = null;
        this.logMain = null;
    }
    
    public void releaseAudioManagementService() {
        this.dsiAudioManagement = null;
    }
    
    public void releaseTpMemoService() {
        this.dsiTimTuner = null;
    }
    
    public void speakNoTIMAvailable() {
        this.logMain.log(10000000, 327767);
        this.ttsManager.singleSpeak("Keine aufgezeichneten Verkehrsdurchsagen verf\u00fcgbar.");
    }
    
    void checkPlayingTIMMessage() {
        this.logMain.log(10000000, 327768);
        if (this.actionState.getAction() == 0) {
            this.logMain.log(10000000, 327769);
            this.logMain.log(10000000, 327770, this.actionState.getMessageID());
            this.playMessage(this.actionState.getMessageID());
            this.actionState.setAction(-1);
        }
    }
    
    void checkPlayingTIMMessageFastForward() {
        this.logMain.log(10000000, 327771);
        if (this.timTunerHandler.getTIMState().getStatus() == 2) {
            this.logMain.log(10000000, 327772);
            this.playMessageFastForward(this.actionState.getMessageID());
        }
    }
    
    void checkPlayingTIMMessageFastBackward() {
        this.logMain.log(10000000, 327773);
        if (this.timTunerHandler.getTIMState().getStatus() == 2) {
            this.logMain.log(10000000, 327774, this.getCurrentMsgId());
            this.playMessageFastBackward(this.getCurrentMsgId());
        }
    }
    
    void checkStopPlayingTIMMessageFast() {
        this.logMain.log(10000000, 327775);
        if (this.timTunerHandler.getTIMState().getStatus() == 5 || this.timTunerHandler.getTIMState().getStatus() == 4) {
            this.logMain.log(10000000, 327776, this.getCurrentMsgId());
            this.playMessage(this.getCurrentMsgId());
        }
    }
    
    void checkTIMStateTriggeredByHMI(final int n) {
        final InfoModelBank models = ModelAccess.getModels();
        models.tpMemoList.setSelected(n);
        final int status = this.timTunerHandler.getTIMState().getStatus();
        final TIMMessageRow timMessageRow = new TIMMessageRow();
        models.tpMemoList.getRow(n, timMessageRow.getCells());
        final short messageID = timMessageRow.getMessageID();
        switch (status) {
            case 2: {
                this.logMain.log(10000000, 327777, n);
                if (this.oldMessageIndex == n) {
                    this.logMain.log(10000000, 327778, this.oldMessageIndex, n);
                    this.logMain.log(10000000, 327779);
                    this.stopPlayingMessage(messageID);
                    this.logMain.log(10000000, 327780);
                    this.playMessage(messageID);
                    break;
                }
                this.logMain.log(10000000, 327781, this.oldMessageIndex, n);
                final TIMMessageRow row = new TIMMessageRow();
                models.tpMemoList.getRow(this.oldMessageIndex, row.getCells());
                this.logMain.log(10000000, 327782);
                this.playMessage(messageID);
                break;
            }
            case 1: {
                this.logMain.log(10000000, 327783, n, messageID);
                this.playMessage(messageID);
                break;
            }
            case 3: {
                this.logMain.log(10000000, 327784, n, messageID);
                this.actionState.setMessageID(messageID);
                break;
            }
            case 4: 
            case 5: 
            case 6: 
            default: {
                this.logMain.log(10000000, 327785, status);
                break;
            }
        }
        this.oldMessageIndex = n;
    }
    
    public void playNextMessage() {
        this.logMain.log(10000000, 327786);
        final InfoModelBank models = ModelAccess.getModels();
        final int length = models.tpMemoList.getLength();
        if (length > 0) {
            this.logMain.log(10000000, 327787, length);
            final int selected = models.tpMemoList.getSelected();
            int selected2 = selected + 1;
            if (selected2 >= length) {
                this.oldMessageIndex = selected;
                selected2 = 0;
                this.logMain.log(10000000, 327788, selected2);
            }
            else {
                this.logMain.log(10000000, 327789, selected2);
                this.oldMessageIndex = selected;
            }
            final TIMMessageRow timMessageRow = new TIMMessageRow();
            models.tpMemoList.getRow(selected2, timMessageRow.getCells());
            models.tpMemoList.setSelected(selected2);
            this.logMain.log(10000000, 327790, selected2);
            this.playMessage(timMessageRow.getMessageID());
        }
        else {
            this.logMain.log(10000000, 327791);
        }
    }
    
    public void playPreviousMessage() {
        this.logMain.log(10000000, 327792);
        final InfoModelBank models = ModelAccess.getModels();
        final int length = models.tpMemoList.getLength();
        if (length > 0) {
            this.logMain.log(10000000, 327793, length);
            final int selected = models.tpMemoList.getSelected();
            int selected2 = selected - 1;
            if (selected2 < 0) {
                this.oldMessageIndex = selected;
                selected2 = length - 1;
                this.logMain.log(10000000, 327794, selected2);
            }
            else {
                this.logMain.log(10000000, 327795, selected2);
                this.oldMessageIndex = selected;
            }
            final TIMMessageRow timMessageRow = new TIMMessageRow();
            models.tpMemoList.getRow(selected2, timMessageRow.getCells());
            models.tpMemoList.setSelected(selected2);
            this.logMain.log(10000000, 327796, selected2);
            this.playMessage(timMessageRow.getMessageID());
        }
        else {
            this.logMain.log(10000000, 327797);
        }
    }
    
    boolean playFirstMessage() {
        this.logHmi.log(10000000, 327798);
        final InfoModelBank models = ModelAccess.getModels();
        final int length = models.tpMemoList.getLength();
        if (length > 0) {
            this.logHmi.log(10000000, 327799, length);
            final TIMMessageRow timMessageRow = new TIMMessageRow();
            final int selected = models.tpMemoList.getSelected();
            if (selected >= 0) {
                models.tpMemoList.getRow(selected, timMessageRow.getCells());
                this.logHmi.log(10000000, 327800, selected);
                this.stopPlayingMessage(timMessageRow.getMessageID());
            }
            final TIMMessageRow timMessageRow2 = new TIMMessageRow();
            models.tpMemoList.getRow(0, timMessageRow2.getCells());
            final short messageID = timMessageRow2.getMessageID();
            this.logHmi.log(10000000, 327801, messageID);
            models.tpMemoList.setSelected(0);
            this.oldMessageIndex = 0;
            this.actionState.setAction(0);
            this.actionState.setMessageID(messageID);
            this.audioHandler.requestAudioConnection();
            return true;
        }
        this.logHmi.log(10000000, 327802);
        return false;
    }
    
    void resetFactorySettings() {
        if (this.dsiTimTuner == null) {
            this.logMain.log(10000, 327803);
        }
        try {
            this.logMain.log(10000000, 327804);
            this.dsiTimTuner.reset(1);
        }
        catch (final DSIFatalException ex) {
            this.logMain.log(10000, 327805, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.logMain.log(10000, 327805, ex2);
        }
    }
    
    void playMessage(final short n) {
        if (this.dsiTimTuner == null) {
            this.logMain.log(10000, 327806);
        }
        try {
            this.logMain.log(10000000, 327807, n);
            this.dsiTimTuner.playback(2, n);
        }
        catch (final DSIFatalException ex) {
            this.logMain.log(10000, 327808, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.logMain.log(10000, 327808, ex2);
        }
    }
    
    void playCurrentMsgFromStart() {
        if (this.dsiTimTuner == null) {
            this.logMain.log(10000, 327809);
        }
        try {
            this.logMain.log(10000000, 327810, this.getCurrentMsgId());
            this.dsiTimTuner.playback(2, this.getCurrentMsgId());
        }
        catch (final DSIFatalException ex) {
            this.logMain.log(10000, 327811, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.logMain.log(10000, 327811, ex2);
        }
    }
    
    void playMessageFastForward(final short n) {
        if (this.dsiTimTuner == null) {
            this.logMain.log(10000, 327812);
        }
        try {
            this.logMain.log(10000000, 327813, n);
            this.dsiTimTuner.playback(4, n);
        }
        catch (final DSIFatalException ex) {
            this.logMain.log(10000, 327814, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.logMain.log(10000, 327814, ex2);
        }
    }
    
    void playMessageFastBackward(final short n) {
        if (this.dsiTimTuner == null) {
            this.logMain.log(10000, 327815);
        }
        try {
            this.logMain.log(10000000, 327816, n);
            this.dsiTimTuner.playback(5, n);
        }
        catch (final DSIFatalException ex) {
            this.logMain.log(10000, 327817, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.logMain.log(10000, 327817, ex2);
        }
    }
    
    void stopPlayingMessage(final short n) {
        if (this.dsiTimTuner == null) {
            this.logMain.log(10000, 327818);
        }
        try {
            this.logMain.log(10000000, 327819, n);
            this.dsiTimTuner.playback(1, n);
        }
        catch (final DSIFatalException ex) {
            this.logMain.log(10000, 327820, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.logMain.log(10000, 327820, ex2);
        }
    }
    
    void pausePlayingMessage(final short n) {
        if (this.dsiTimTuner == null) {
            this.logMain.log(10000, 327821);
        }
        try {
            this.logMain.log(10000000, 327822, n);
            this.dsiTimTuner.playback(3, n);
        }
        catch (final DSIFatalException ex) {
            this.logMain.log(10000, 327823, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.logMain.log(10000, 327823, ex2);
        }
    }
    
    void audioConnectionPaused() {
        InfoModelBank infoModelBank = ModelAccess.getModels();
        int n = this.timTunerHandler.getTIMState().getStatus();
        if (n == 2) {
            this.logMain.log(10000000, 327824);
            this.logMain.log(10000000, 327825);
            int n2 = infoModelBank.tpMemoList.getSelected();
            TIMMessageRow tIMMessageRow = new TIMMessageRow();
            infoModelBank.tpMemoList.getRow(n2, tIMMessageRow.getCells());
            this.actionState.setAction(0);
            this.actionState.setMessageID(tIMMessageRow.getMessageID());
            this.pausePlayingMessage(tIMMessageRow.getMessageID());
        }
    }
    
    public synchronized void fillMessageList(final TIMMessage[] array) {
        final InfoModelBank models = ModelAccess.getModels();
        for (int i = 0; i < array.length; ++i) {
            this.logMain.log(10000000, "[AppTIMTuner#fillMessageList] Msg: %1", array[i]);
            final TIMMessageRow row = new TIMMessageRow(array[i].getName(), array[i].getRecordTimeHour(), array[i].getRecordTimeMinutes(), array[i].getMessageID(), array[i].getLengthMinutes() * 60 + array[i].getLengthSeconds());
            models.tpMemoList.addRow(row.getCells());
            this.logMain.log(10000000, "[AppTIMTuner#fillMessageList] New TpMemo message added, name: %1", array[i].getName());
        }
    }
    
    public synchronized void updateTimeFormatInTimList() {
        final InfoModelBank models = ModelAccess.getModels();
        final int length = models.tpMemoList.getLength();
        final TIMMessageRow timMessageRow = new TIMMessageRow();
        for (int i = 0; i < length; ++i) {
            models.tpMemoList.getRow(i, timMessageRow.getCells());
            timMessageRow.updateTimeFormat();
            models.tpMemoList.setRow(i, timMessageRow.getCells());
        }
    }
    
    void timStateChangedToPlay() {
        this.logMain.log(10000000, 327826);
        if (this.sdsCmdActive == true) {
            this.logMain.log(10000000, 327827);
            this.sdsCmdActive = false;
        } else {
            this.logMain.log(10000000, 327828);
        }
    }
    
    public boolean playMessageTriggeredBySDS() {
        this.logMain.log(10000000, 327829);
        if (ModelAccess.getModels().tpMemoList.getLength() > 0) {
            this.logMain.log(10000000, 327830);
            this.sdsCmdActive = true;
            return this.playFirstMessage();
        }
        this.logMain.log(10000000, 327831);
        return true;
    }
    
    public void tpMemoListReset() {
        this.logHmi.log(10000000, 327832);
        this.reset = true;
    }
    
    public void tpMemoListEntered() {
        this.logHmi.log((int)10000000, (int)327833, (boolean)this.reset);
        SysApp.getInstance().getModelBank().tmcReadoutActiveChoice.setValue((int)1);
        this.timEntered = true;
        InfoModelBank infoModelBank = ModelAccess.getModels();
        int n = infoModelBank.tpInfoAvailableChoice.getValue();
        if (n == 0) {
            this.logHmi.log((int)10000000, (int)327834);
            this.reset = false;
            return;
        }
        if (n == 2) {
            this.logHmi.log((int)10000000, (int)327835);
            this.reset = false;
            return;
        }
        if (this.reset == true) {
            this.logHmi.log((int)10000000, (int)327836);
            this.reset = false;
            this.playFirstMessage();
            return;
        }
        int n2 = infoModelBank.tpMemoList.getSelected();
        TIMMessageRow tIMMessageRow = new TIMMessageRow();
        this.logHmi.log((int)10000000, (int)327837, (long)((long)n2));
        infoModelBank.tpMemoList.getRow((int)n2, tIMMessageRow.getCells());
        short s = tIMMessageRow.getMessageID();
        this.logHmi.log((int)10000000, (int)327838, (long)((long)n2), (long)((long)s));
        this.actionState.setAction((int)0);
        this.actionState.setMessageID((short)s);
        this.audioHandler.requestAudioConnection();
        this.oldMessageIndex = n2;
    }
    
    public void tpMemoListLeft() {
        this.timEntered = false;
        InfoModelBank infoModelBank = ModelAccess.getModels();
        SysApp.getInstance().getModelBank().tmcReadoutActiveChoice.setValue(0);
        if (infoModelBank.infoTPmemoSetupResetChoice.getValue() == 0) {
            infoModelBank.infoTPmemoSetupResetChoice.setValue(1);
        } else if (infoModelBank.infoTPmemoSetupResetChoice.getValue() == 1) {
            infoModelBank.infoTPmemoSetupResetChoice.setValue(0);
        }
        if (infoModelBank.tpMemoList.getLength() > 0) {
            this.logHmi.log(10000000, 327839);
            int n = infoModelBank.tpMemoList.getSelected();
            TIMStatus tIMStatus = this.timTunerHandler.getTIMState();
            int n2 = tIMStatus.getStatus();
            this.logHmi.log(10000000, 327840, (long)n2, (long)n);
            switch (n2) {
                case 2: {
                    this.logHmi.log(10000000, 327841, (long)n);
                    TIMMessageRow tIMMessageRow = new TIMMessageRow();
                    infoModelBank.tpMemoList.getRow(n, tIMMessageRow.getCells());
                    this.pausePlayingMessage(tIMMessageRow.getMessageID());
                    break;
                }
                case 0: 
                case 1: 
                case 3: 
                case 4: 
                case 5: 
                case 6: 
                default: {
                    this.logHmi.log(10000000, 327842, (long)n2);
                    break;
                }
            }
        } else {
            this.logHmi.log(10000000, 327843);
        }
        SystemModelBank systemModelBank = SysApp.getInstance().getModelBank();
        if (systemModelBank.phoneCallActiveChoice.getValue() != 0) {
            this.logHmi.log(10000000, 327844);
        } else {
            this.logHmi.log(10000000, 327845);
            this.audioHandler.releaseAudioConnection();
        }
    }
    
    public void hmiActivated() {
        this.logHmi.log(10000000, 327846);
    }
    
    public void hmiDeactivated() {
        this.logHmi.log(10000000, 327847);
    }
    
    void setTimer(MetricsModelApp metricsModelApp, int n, short s) {
        this.logHmi.log(10000000, 327848);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        DateMetric dateMetric = (DateMetric)metricsModelApp.getMetric();
        int n2 = infoModelBank.tmcTimerstatusChoice.getValue();
        if (n2 == 0) {
            n2 = 3;
        } else if (n2 == 3) {
            n2 = 0;
        }
        boolean bl = false;
        this.cal.setTime(dateMetric.getDate());
        short s2 = (short)this.cal.get(11);
        short s3 = (short)this.cal.get(12);
        if ((n2 & n) == n) {
            bl = true;
        } else {
            bl = false;
        }
        TIMTimer tIMTimer = new TIMTimer(s, s3, s2, bl);
        this.setTimerOnDSI(tIMTimer);
    }
    
    private void setTimerOnDSI(final TIMTimer timer) {
        if (this.dsiTimTuner == null) {
            this.logHmi.log(10000, 327849);
            return;
        }
        try {
            this.logHmi.log(10000000, 327850, timer.toString());
            this.dsiTimTuner.setTimer(timer);
        }
        catch (final DSIFatalException ex) {
            this.logHmi.log(10000, 327851, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.logHmi.log(10000, 327851, ex2);
        }
    }
    
    short getTimerId1() {
        return this.timerId1;
    }
    
    void setTimerId1(final short timerId1) {
        this.timerId1 = timerId1;
    }
    
    short getTimerId2() {
        return this.timerId2;
    }
    
    void setTimerId2(final short timerId2) {
        this.timerId2 = timerId2;
    }
    
    public void addMessageDistributor(final MessageDistributor messageDistributor) {
    }
    
    public void processMessage(final int n) {
        if (n == 25) {
            this.logHmi.log(10000000, 327852);
            this.resetFactorySettings();
        }
        else if (n == 34) {
            this.logHmi.log(10000000, "[AppTIMTuner#processMessage] Called, changing units.");
            this.updateTimeFormatInTimList();
        }
    }
    
    class TIMActionState
    {
        private int action;
        private short messageID;
        static final int WANT_PLAY = 0;
        static final int UNDEFINED = -1;
        
        public TIMActionState(final int action, final short messageID) {
            this.action = action;
            this.messageID = messageID;
        }
        
        public int getAction() {
            return this.action;
        }
        
        public void setAction(final int action) {
            this.action = action;
        }
        
        public short getMessageID() {
            return this.messageID;
        }
        
        public void setMessageID(final short messageID) {
            this.messageID = messageID;
        }
    }
}
