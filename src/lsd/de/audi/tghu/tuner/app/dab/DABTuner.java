/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.dab;

import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.dab.DABBrowserHandler;
import de.audi.tghu.tuner.app.dab.DABStationListHandler;
import de.audi.tghu.tuner.app.dab.GUIHandlerDAB;
import de.audi.tghu.tuner.ifc.IDABTuner;
import de.audi.tghu.tuner.ifc.ITunerGUIHandler;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.dabtuner.AudioStatus;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.DSIDABTuner;
import org.dsi.ifc.dabtuner.DSIDABTunerListener;
import org.dsi.ifc.dabtuner.DataServiceInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.FrequencyInfo;
import org.dsi.ifc.dabtuner.RadioText;
import org.dsi.ifc.dabtuner.ServiceInfo;
import de.audi.tghu.tuner.app.TunerModelBank;
import de.audi.tghu.tuner.ifc.ISimpleTuner;

public class DABTuner
extends AbstractTuner
implements IDABTuner,
DSIDABTunerListener,
TimerListener {
    public static final int ENS_TUNE_MODE_NEXT = 1;
    public static final int ENS_TUNE_MODE_PREV = 2;
    public static final int ENS_TUNE_MODE_SET = 3;
    private static ServiceInfo activeService;
    private static ServiceInfo bufferedService;
    private static EnsembleInfo activeEnsemble;
    private static EnsembleInfo bufferedEnsemble;
    private static ComponentInfo activeComponent;
    private static ComponentInfo bufferedComponent;
    private GUIHandlerDAB guiHandler;
    private boolean dabDetected = false;
    private Timer radioTextTimer;
    private DSIDABTuner dabDsi;
    private int curSyncState = 4;
    private int curLinkState = 1;
    private boolean found;
    boolean selectOrSeekRunning = false;
    private static DataServiceInfo[] bufferedDataServiceList;
    private static DABTuner instance;
    private boolean ignoreSyncState = false;
    private static LogChannel logTunerDabDSI;
    private int scanIndex = -1;
    private short[] attributes = new short[]{21, 20, 13, 5, 6, 7, 9, 15, 14, 12, 10, 3, 1, 4, 2, 11, 18, 8, 22, 8, 19, 2, 11};
    private static final char LINE_BREAK_DELIMITER = '\n';
    private static final char HEADER_DELIMITER = '\u000b';
    private static final char SEPARATOR_DELIMITER = '\u001f';
    private static final String REPLACE_LINE_BREAK = "\n";
    private static final String REPLACE_HEADER = "\n";
    private static final String REPLACE_WORD_SEPARATOR = "-";

    public DABTuner() {
        new DABTuner(0);
    }

    private DABTuner(int n) {
        instance = this;
        AppTuner.getInstance();
        this.guiHandler = new GUIHandlerDAB(this);
        AbstractTuner.getModelPool().funcDABTextChoice.setStatus(0);
    }

    public static synchronized DABTuner getInstance() {
        if (instance == null) {
            instance = new DABTuner(0);
            if (Utilities.isWindows()) {
                AbstractTuner.getModelPool().dabAvailableChoice.setValue(1);
            }
        }
        return instance;
    }

    public void setDeviceService(DSIBase dSIBase) {
        if (dSIBase instanceof DSIDABTuner) {
            this.dabDsi = (DSIDABTuner)dSIBase;
            this.found = true;
            this.init();
        } else {
            logTunerDabDSI.log(1000000, 65856);
            DABBrowserHandler.getInstance().setDeviceService(dSIBase);
        }
    }

    public synchronized ITunerGUIHandler getGUIHandler() {
        if (this.guiHandler == null) {
            this.guiHandler = new GUIHandlerDAB(this);
        }
        return this.guiHandler;
    }

    public void asyncException(int n, String string, int n2) {
        logTunerDabDSI.log(1000000, 65857, (Object)string, (long)n, (long)n2);
    }

    public void dabSelected() {
        String text = null;
        String text2 = null;
        if (getActiveComponent() != null && getActiveComponent().SID != 0L && getActiveComponent().EnsID != 0) {
            text = getActiveComponent().FullName;
            text2 = getActiveComponent().ShortName;
        }
        if (text == null) {
            if (getActiveService() == null) {
                text = "";
            }
            else {
                text = getActiveService().getFullName();
            }
        }
        if (text2 == null) {
            if (getActiveService() == null) {
                text2 = "";
            }
            else {
                text2 = getActiveService().getShortName();
            }
        }
        if (text == null) {
            DABTuner.logTunerDabDSI.log(1000000, 65858);
            text = "";
        }
        else {
            DABTuner.logTunerDabDSI.log(10000000, 65859, text);
        }
        if (text2 == null) {
            DABTuner.logTunerDabDSI.log(1000000, "No active service, set emptystrig for combiStationName");
            text2 = "";
        }
        else {
            DABTuner.logTunerDabDSI.log(10000000, "dabSelected: setCombiStationName to %1", text2);
        }
        AbstractTuner.getModelPool().dabStationNameLabel.setText(text);
        if (AbstractTuner.getBandState().getActiveTuner() == 5) {
            AbstractTuner.getModelPool().combiStationNameLabel.setText(text2);
        }
        AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(5);
        TunerAudioMgmt.getInstance().requestAudioChannel(26);
        TunerAudioMgmt.getInstance().demute();
        if (TunerStatus.scanModeIsActive) {
            AbstractTuner.getModelPool().scanModeLabel.setText(" Scan");
        }
        if (!this.guiHandler.isInitialized()) {
            this.guiHandler.init();
        }
        AbstractTuner.getMemoryState().unblockList();
        if (getActiveService() != null) {
            AbstractTuner.getMemoryState().highlightInMemoryList(getActiveService(), true);
        }
        this.guiHandler.flushModelGroup();
        TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
        TunerProxyManager.getInstance().getSDSHandler().updateTEFContent(this.guiHandler.getDabListHandler().getEnsembles());
    }

    public void deinit() {
        DABTuner.setActiveService(null);
        this.dabDsi = null;
        this.guiHandler.deinit();
    }

    public void init() {
        if (TunerStatus.activeScreen == 10024) {
            this.setComponentUsage(true);
        }
        this.setComponentUsage(false);
        Object[] objectArray = AbstractTuner.getStorage().loadLastDABService();
        DABTuner.setActiveService((ServiceInfo)objectArray[0]);
        DABTuner.setActiveEnsemble((EnsembleInfo)objectArray[1]);
        DABStationListHandler dABStationListHandler = this.guiHandler.getDabListHandler();
        if (!DABTuner.getActiveEnsemble().FullName.equals("")) {
            dABStationListHandler.setDummyEnsembleName(DABTuner.getActiveEnsemble().EnsID, new String[]{DABTuner.getActiveEnsemble().FullName, DABTuner.getActiveEnsemble().ShortName});
        }
        if (!DABTuner.getActiveService().FullName.equals("")) {
            dABStationListHandler.setDummyServiceName(DABTuner.getActiveService().EnsID, new String[]{DABTuner.getActiveService().FullName, DABTuner.getActiveService().ShortName});
        }
        dABStationListHandler.setEnsembles(new EnsembleInfo[]{DABTuner.getActiveEnsemble()});
        dABStationListHandler.setServices(new ServiceInfo[]{DABTuner.getActiveService()});
        dABStationListHandler.setComponents(new ComponentInfo[0]);
        DABTuner.setActiveComponent(new ComponentInfo());
        DABTuner.getActiveComponent().EnsID = -1;
        DABTuner.setBufferedComponent(DABTuner.getActiveComponent());
        this.updateSelectedEnsemble(DABTuner.getActiveEnsemble(), 1);
        this.updateSelectedService(DABTuner.getActiveService(), 1);
        TunerObjectContainer tunerObjectContainer = new TunerObjectContainer(0, DABTuner.getActiveService(), 0, 0);
        this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
        this.guiHandler.flushModelGroup();
        int[] nArray = AbstractTuner.getStorage().loadDABSetup();
        this.guiHandler.itemSelected(10129, nArray[0], 0);
        this.guiHandler.itemSelected(10130, nArray[1], 0);
        if (DABTuner.getActiveService() != null) {
            if (DABTuner.getActiveService().SID != 0L) {
                AbstractTuner.logTunerMain.log(1000000, 65860);
                this.selectService(2, DABTuner.getActiveService().SID, DABTuner.getActiveService().EnsID, DABTuner.getActiveService().EnsECC, 0);
            } else {
                AbstractTuner.logTunerMain.log(1000000, 65861);
            }
        } else {
            AbstractTuner.logTunerMain.log(1000000, 65862);
        }
        try {
            logTunerDabDSI.log(10000000, 65863);
            this.dabDsi.setNotification(this.attributes, (DSIListener)this);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
    }

    public void seekStation(int n) {
        try {
            if (this.dabDsi != null) {
                AbstractTuner.getModelPool().funcDABInfoServiceList.setStatus(0);
                AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setValue(-1);
                AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setStatus(1);
                this.dabDsi.seekService(n);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
        TunerAudioMgmt.getInstance().demute();
    }

    public void seekStep(int n, int n2) {
        logTunerDabDSI.log(100000, 65864);
    }

    public void tune(Object obj) {
        TunerObjectContainer tunerObjectContainer = (TunerObjectContainer) obj;
        switch (tunerObjectContainer.type) {
            case 0:
                ServiceInfo serviceInfo = (ServiceInfo) tunerObjectContainer.object;
                selectService(2, serviceInfo.SID, serviceInfo.EnsID, serviceInfo.EnsECC, 0);
                break;
            case 1:
                ComponentInfo componentInfo = (ComponentInfo) tunerObjectContainer.object;
                selectService(3, componentInfo.SID, componentInfo.EnsID, componentInfo.EnsECC, componentInfo.SCIDI);
                break;
            default:
        }
    }

    public void updateAudioStatus(AudioStatus audioStatus, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65865);
            return;
        }
        logTunerDabDSI.log(10000000, 65866, (Object)audioStatus);
    }

    public void updateComponentList(ComponentInfo[] componentInfoArray, int n) {
        int n2;
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65867);
            return;
        }
        logTunerDabDSI.log(10000000, 65868, (long)componentInfoArray.length);
        if (logTunerDabDSI.getCurrentLogThreshold() == 100000000) {
            for (n2 = 0; n2 < componentInfoArray.length; ++n2) {
                if (componentInfoArray[n2] == null) continue;
                logTunerDabDSI.log(10000000, 65869, (Object)componentInfoArray[n2], (long)n2);
            }
        }
        for (n2 = 0; n2 < componentInfoArray.length; ++n2) {
            if (componentInfoArray[n2] == null) continue;
            ComponentInfo componentInfo = componentInfoArray[n2];
            int n3 = Utilities.getNewBitMask(componentInfo.FullName, componentInfo.AbbreviationMatrix);
            if (componentInfo.AbbreviationMatrix != n3) {
                logTunerDabDSI.log(1000000, "updateComponentList: %1 channge AbbrMx %2 -> %3", (Object)componentInfo.FullName, (long)componentInfo.AbbreviationMatrix, (long)n3);
                componentInfo.AbbreviationMatrix = n3;
                componentInfo.FullName = componentInfo.FullName.trim();
            }
        }
        this.guiHandler.getDabListHandler().setComponents(componentInfoArray);
    }

    public void updateDRCSwitchStatus(boolean bl, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65870);
            return;
        }
        logTunerDabDSI.log(10000000, 65871, bl);
    }

    public void updateEnsembleList(EnsembleInfo[] ensembleInfoArray, int n) {
        int n2;
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65872);
            return;
        }
        logTunerDabDSI.log(10000000, 65873, (long)ensembleInfoArray.length);
        if (logTunerDabDSI.getCurrentLogThreshold() == 100000000) {
            for (n2 = 0; n2 < ensembleInfoArray.length; ++n2) {
                if (ensembleInfoArray[n2] == null) continue;
                logTunerDabDSI.log(10000000, 65875, (Object)ensembleInfoArray[n2], (long)n2);
            }
        }
        for (n2 = 0; n2 < ensembleInfoArray.length; ++n2) {
            if (ensembleInfoArray[n2] == null) continue;
            if (!ensembleInfoArray[n2].FullName.trim().equals("")) {
                this.guiHandler.getDabListHandler().setDummyEnsembleName(ensembleInfoArray[n2].EnsID, new String[]{ensembleInfoArray[n2].FullName, ensembleInfoArray[n2].ShortName});
            }
        }
        this.guiHandler.getDabListHandler().setEnsembles(ensembleInfoArray);
        TunerProxyManager.getInstance().getSDSHandler().updateTEFContent(ensembleInfoArray);
    }

    public void updateLinkingStatus(int n, int n2) {
        if (n2 != 1) {
            logTunerDabDSI.log(1000000, 65876);
            return;
        }
        logTunerDabDSI.log(10000000, 65877, (long)n);
        this.curLinkState = n;
        this.guiHandler.getDabListHandler().setLinkingState(n);
    }

    public void updateLinkingSwitchStatus(int n, int n2) {
        if (n2 != 1) {
            logTunerDabDSI.log(1000000, 65878);
            return;
        }
        logTunerDabDSI.log(10000000, 65879, (long)n);
        AbstractTuner.getModelPool().tunSetupDABStationTraceChoice.setValue(n == 3 ? 0 : 1);
        AbstractTuner.getStorage().storeDABSetup();
    }

    public void updateQuality(short s, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65880);
            return;
        }
        logTunerDabDSI.log(10000000, 65881, (long)s);
    }

    public void updateRadioText(RadioText radioText, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65882);
            return;
        }
        radioText.Text = radioText.Text.trim();
        if (radioText.Text.equals("")) {
            logTunerDabDSI.log(10000000, 65883, (Object)radioText);
            return;
        }
        if ((long)radioText.SID == DABTuner.getActiveService().SID) {
            logTunerDabDSI.log(10000000, 65884, (Object)radioText);
            String string = DABTuner.replaceTextDAB(radioText.getText());
            AbstractTuner.getModelPool().funcDABTextLabel.setText(string);
            AbstractTuner.getModelPool().funcDABTextChoice.setValue(1);
            AbstractTuner.getModelPool().funcDABTextChoice.setStatus(1);
        } else {
            logTunerDabDSI.log(10000000, 65885, (Object)radioText);
        }
    }

    public static String replaceTextDAB(String string) {
        String string2 = DABTuner.replaceDelimiter(string, '\u000b', "\n");
        string2 = DABTuner.replaceDelimiter(string2, '\n', "\n");
        string2 = DABTuner.replaceDelimiter(string2, '\u001f', REPLACE_WORD_SEPARATOR);
        return string2;
    }

    public static String replaceDelimiter(String string, char c, String string2) {
        char[] cArray = string.toCharArray();
        StringBuffer stringBuffer = new StringBuffer();
        int n = 0;
        for (int i = 0; i < cArray.length; ++i) {
            if (cArray[i] == c) {
                stringBuffer.append(cArray, n, i - n);
                stringBuffer.append(string2);
                n = i + 1;
            }
        }
        stringBuffer.append(cArray, n, cArray.length - n);
        return stringBuffer.toString();
    }

    public void updateSelectedComponent(ComponentInfo componentInfo, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65886);
            return;
        }
        logTunerDabDSI.log(1000000, 65887, (Object)componentInfo);
        if (componentInfo.IsPrimaryService) {
            logTunerDabDSI.log(1000000, 65888);
            return;
        }
        if (!this.selectOrSeekRunning && !this.guiHandler.getDabListHandler().isListBlocked()) {
            TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
            tunerObjectContainer.type = 1;
            tunerObjectContainer.object = componentInfo;
            this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
            this.guiHandler.flushModelGroup();
        }
        DABTuner.setBufferedComponent(componentInfo);
    }

    public void updateSelectedEnsemble(EnsembleInfo ensembleInfo, int n) {
        if (n != 1 || ensembleInfo == null) {
            logTunerDabDSI.log(1000000, 65889);
            return;
        }
        logTunerDabDSI.log(1000000, 65890, (Object)ensembleInfo);
        DABTuner.setActiveEnsemble(ensembleInfo);
        if (ensembleInfo.FullName.trim().equals("")) {
            String[] stringArray = this.guiHandler.getDabListHandler().getNameForEnsemble(ensembleInfo);
            ensembleInfo.ShortName = stringArray[1];
            ensembleInfo.FullName = stringArray[0];
        } else {
            this.guiHandler.getDabListHandler().setDummyEnsembleName(ensembleInfo.EnsID, new String[]{ensembleInfo.FullName, ensembleInfo.ShortName});
        }
        AbstractTuner.getModelPool().dabEnsembleNameLabel.setText(ensembleInfo.ShortName);
        if (!this.selectOrSeekRunning) {
            this.guiHandler.flushModelGroup();
        }
    }

    public void updateSelectedService(final ServiceInfo serviceInfo, final int n) {
        if (n != 1) {
            DABTuner.logTunerDabDSI.log(1000000, 65891);
            return;
        }
        DABTuner.logTunerDabDSI.log(1000000, 65892, serviceInfo);
        if (serviceInfo.FullName != null) {
            final int newBitMask = Utilities.getNewBitMask(serviceInfo.FullName, serviceInfo.AbbreviationMatrix);
            if (serviceInfo.AbbreviationMatrix != newBitMask) {
                DABTuner.logTunerDabDSI.log(1000000, "updateSelectedService: %1 channge AbbrMx %2 -> %3", serviceInfo.FullName, serviceInfo.AbbreviationMatrix, newBitMask);
                serviceInfo.AbbreviationMatrix = newBitMask;
                serviceInfo.FullName = serviceInfo.FullName.trim();
            }
        }
        if (getActiveService() != null && getActiveService().SID == serviceInfo.SID && getActiveService().FullName.trim().equals("")) {
            serviceInfo.FullName = getActiveService().FullName;
            serviceInfo.ShortName = getActiveService().ShortName;
        }
        if (!this.selectOrSeekRunning && !this.guiHandler.getDabListHandler().isListBlocked()) {
            final TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
            tunerObjectContainer.type = 0;
            tunerObjectContainer.object = serviceInfo;
            this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
            this.guiHandler.flushModelGroup();
        }
        setBufferedService(serviceInfo);
    }

    public void restartRadioTextTimer() {
        if (this.radioTextTimer == null) {
            this.radioTextTimer = new Timer(TunerConfiguration.getTimeIntervallRadioTextTimer(), true, this);
        }
        this.radioTextTimer.restart();
    }

    public void updateServiceList(ServiceInfo[] serviceInfoArray, int n) {
        int n2;
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65893);
            return;
        }
        logTunerDabDSI.log(10000000, 65894, (long)serviceInfoArray.length);
        if (logTunerDabDSI.getCurrentLogThreshold() == 100000000) {
            for (n2 = 0; n2 < serviceInfoArray.length; ++n2) {
                if (serviceInfoArray[n2] == null) continue;
                logTunerDabDSI.log(10000000, 65896, (Object)serviceInfoArray[n2], (long)n2);
            }
        }
        for (n2 = 0; n2 < serviceInfoArray.length; ++n2) {
            if (serviceInfoArray[n2] == null) continue;
            ServiceInfo serviceInfo = serviceInfoArray[n2];
            int n3 = Utilities.getNewBitMask(serviceInfo.FullName, serviceInfo.AbbreviationMatrix);
            if (serviceInfo.AbbreviationMatrix != n3) {
                logTunerDabDSI.log(1000000, "updateServiceList: %1 channge AbbrMx %2 -> %3", (Object)serviceInfo.FullName, (long)serviceInfo.AbbreviationMatrix, (long)n3);
                serviceInfo.AbbreviationMatrix = n3;
                serviceInfo.FullName = serviceInfo.FullName.trim();
            }
        }
        this.guiHandler.getDabListHandler().setServices(serviceInfoArray);
    }

    public void updateSyncStatus(int n, int n2) {
        if (n2 != 1) {
            logTunerDabDSI.log(1000000, 65897);
            return;
        }
        logTunerDabDSI.log(10000000, 65898, (long)n);
        logTunerDabDSI.log(10000000, "setInternalSyncState to: %1", (long)n);
        this.curSyncState = n;
        if (this.ignoreSyncState || this.selectOrSeekRunning) {
            logTunerDabDSI.log(10000000, 65899);
            logTunerDabDSI.log(10000000, "ingnore: %1, selectSeek %2", this.ignoreSyncState, this.selectOrSeekRunning);
            if (n != 4) {
                return;
            }
        }
        this.setSyncState(n);
    }

    void setSyncState(int n) {
        this.updateVolumelock();
        this.guiHandler.getDabListHandler().setSyncState(n);
        if (n == 3 && DABTuner.activeComponent.SCIDI != 0) {
            this.selectService(2, DABTuner.activeComponent.SID, DABTuner.activeComponent.EnsID, DABTuner.activeComponent.EnsECC, 0);
            this.guiHandler.setActiveTunerObject(new TunerObjectContainer(0, activeService, 0, 0), true);
        }
    }

    public void selectService(int n, long l, int n2, short s, int n3) {
        if (this.dabDsi == null) {
            return;
        }
        AbstractTuner.getModelPool().funcDABInfoServiceList.setStatus(0);
        AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setValue(-1);
        AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setStatus(1);
        try {
            this.ignoreSyncState = true;
            logTunerDabDSI.log(10000000, 65900, (long)n, l, (long)n2);
            this.dabDsi.selectService(n, l, n2, s, n3, (short)0);
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
        TunerAudioMgmt.getInstance().demute(5);
    }

    public void selectDataService(long l, int n, short s, int n2) {
        logTunerDabDSI.log(1000000, 65901, (long)n, l, (long)n2);
        if (this.dabDsi == null) {
            logTunerDabDSI.log(100000, 65902);
            return;
        }
        try {
            this.dabDsi.selectDataService(n, s, l, n2);
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
    }

    public void selectEnsemble(final int n, final int n2, int ensECC) {
        if (ensECC == 0) {
            final EnsembleInfo ensembleById = this.guiHandler.getDabListHandler().getEnsembleById(n2, ensECC);
            if (ensembleById != null) {
                ensECC = ensembleById.EnsECC;
            }
        }
        ServiceInfo object = null;
        switch (n) {
            case 1: {
                object = this.guiHandler.getDabListHandler().getEnsemble(1);
                break;
            }
            case 2: {
                object = this.guiHandler.getDabListHandler().getEnsemble(2);
                break;
            }
            case 3: {
                object = this.guiHandler.getDabListHandler().getFirstServiceByEnsemble(n2, ensECC);
                break;
            }
            default: {
                return;
            }
        }
        if (object == null) {
            return;
        }
        final TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
        tunerObjectContainer.type = 0;
        tunerObjectContainer.object = object;
        this.guiHandler.getDabListHandler().highlightItem(tunerObjectContainer, true);
        this.selectService(2, object.SID, object.EnsID, object.EnsECC, 0);
    }

    public void switchLinking(int n) {
        try {
            if (this.dabDsi != null) {
                logTunerDabDSI.log(10000000, 65903, (long)n);
                this.dabDsi.switchLinking(n);
            } else {
                logTunerDabDSI.log(100000, 65902);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
    }

    public void setNotification(short[] sArray) {
        try {
            if (this.dabDsi == null) {
                logTunerDabDSI.log(100000, 65902);
                return;
            }
            this.dabDsi.setNotification(sArray, (DSIListener)this);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
    }

    public void clearNotification(short[] sArray) {
        try {
            if (this.dabDsi == null) {
                logTunerDabDSI.log(100000, 65902);
                return;
            }
            this.dabDsi.setNotification(sArray, (DSIListener)this);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
    }

    public void updateFrequencyList(FrequencyInfo[] frequencyInfoArray, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65904);
            return;
        }
        logTunerDabDSI.log(10000000, 65905, (Object)frequencyInfoArray);
    }

    public void updateSelectedFrequency(FrequencyInfo frequencyInfo, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65906);
            return;
        }
        if (Utilities.isQnx()) {
            logTunerDabDSI.log(100000000, 65907, (Object)frequencyInfo);
        }
        AbstractTuner.getModelPool().dabFrequencyLabel.setText(frequencyInfo.getLabel());
    }

    public void updateFrequencyTableSwitchStatus(int n, int n2) {
        if (n2 == 1) {
            logTunerDabDSI.log(1000000, 65908, (long)n);
            if (n == 4) {
                AbstractTuner.getModelPool().tunSetupDABLBandChoice.setValue(1);
            } else if (n == 2) {
                AbstractTuner.getModelPool().tunSetupDABLBandChoice.setValue(0);
            }
            AbstractTuner.getStorage().storeDABSetup();
        }
    }

    public void selectServiceStatus(int n) {
        logTunerDabDSI.log(1000000, 65909, (long)n);
        if (n != 1) {
            if (TunerStatus.scanModeIsActive) {
                AppTuner.getInstance().scanNms(TunerConfiguration.getTimeIntervallScanMode());
            }
            this.setSelectSeekState(false);
            this.ignoreSyncState = false;
            this.setSyncState(this.curSyncState);
            if (!this.guiHandler.getDabListHandler().isListBlocked()) {
                TunerObjectContainer tunerObjectContainer = this.getActiveObject();
                this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
                this.guiHandler.flushModelGroup();
            } else if (DABTuner.bufferedComponent.SID == 0L) {
                if (DABTuner.bufferedService.EnsECC != DABTuner.activeService.EnsECC || DABTuner.bufferedService.EnsID != DABTuner.activeService.EnsID || DABTuner.bufferedService.SID != DABTuner.activeService.SID) {
                    TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
                    tunerObjectContainer.type = 0;
                    tunerObjectContainer.object = bufferedService;
                    this.guiHandler.getDabListHandler().unblockList(true);
                    this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
                    this.guiHandler.flushModelGroup();
                }
            } else if (DABTuner.bufferedComponent.EnsECC != DABTuner.activeComponent.EnsECC || DABTuner.bufferedComponent.EnsID != DABTuner.activeComponent.EnsID || DABTuner.bufferedComponent.SID != DABTuner.activeComponent.SID || DABTuner.bufferedComponent.SCIDI != DABTuner.activeComponent.SCIDI) {
                TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
                tunerObjectContainer.type = 1;
                tunerObjectContainer.object = bufferedComponent;
                this.guiHandler.getDabListHandler().unblockList(true);
                this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
                this.guiHandler.flushModelGroup();
            }
            if (bufferedDataServiceList != null) {
                logTunerDabDSI.log(1000000, "use bufferedDataServiceList");
                this.guiHandler.getDabDataHandler().setDataServiceList(bufferedDataServiceList);
                bufferedDataServiceList = null;
            }
        } else {
            this.setSelectSeekState(true);
            this.ignoreSyncState = true;
        }
    }

    private TunerObjectContainer getActiveObject() {
        TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
        if (DABTuner.getBufferedComponent() != null && DABTuner.getBufferedComponent().EnsID != 0) {
            tunerObjectContainer.type = 1;
            tunerObjectContainer.object = DABTuner.getBufferedComponent();
        }
        if (tunerObjectContainer.type == -1) {
            tunerObjectContainer.type = 0;
            if (DABTuner.getBufferedService() == null) {
                tunerObjectContainer.object = DABTuner.getActiveService();
            } else {
                tunerObjectContainer.object = DABTuner.getBufferedService();
            }
        }
        return tunerObjectContainer;
    }

    public void seekServiceStatus(int n) {
        logTunerDabDSI.log(1000000, 65910, (long)n);
        if (n == 1) {
            this.setSelectSeekState(true);
        } else if (n == 3 || n == 4) {
            if (TunerStatus.scanModeIsActive) {
                AppTuner.getInstance().scanNms(TunerConfiguration.getTimeIntervallScanMode());
            }
            this.setSelectSeekState(false);
            this.setSyncState(this.curSyncState);
            if (!this.guiHandler.getDabListHandler().isListBlocked()) {
                TunerObjectContainer tunerObjectContainer = this.getActiveObject();
                AbstractTuner.logTunerDd.log(10000000, "active Object is: %1", (Object)tunerObjectContainer);
                this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
                this.guiHandler.flushModelGroup();
                if (bufferedDataServiceList != null) {
                    logTunerDabDSI.log(1000000, "use bufferedDataServiceList");
                    this.guiHandler.getDabDataHandler().setDataServiceList(bufferedDataServiceList);
                    bufferedDataServiceList = null;
                }
            } else {
                AbstractTuner.logTunerDd.log(10000000, "DAB Stationlist is blocked");
            }
        } else {
            if (TunerStatus.scanModeIsActive) {
                AppTuner.getInstance().scanNms(TunerConfiguration.getTimeIntervallScanMode());
            }
            this.setSelectSeekState(false);
        }
    }

    private void setSelectSeekState(boolean bl) {
        this.selectOrSeekRunning = bl;
        this.updateVolumelock();
    }

    public void tuneEnsembleStatus(int n) {
        logTunerDabDSI.log(10000000, 65911, (long)n);
    }

    public boolean getDsiState() {
        return this.found;
    }

    public BufferedFolderListContentModel getFullDABList() {
        this.getGUIHandler();
        return this.guiHandler.getDabListHandler().getFullDABList();
    }

    public int getType() {
        return 2;
    }

    public void switchFrequencyTable(int n) {
        try {
            if (this.dabDsi != null) {
                logTunerDabDSI.log(10000000, 65912, (long)n);
                this.dabDsi.switchFrequencyTable(n);
            } else {
                logTunerDabDSI.log(100000, 65902);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
    }

    public void resetToDefaultSettings() {
        int[] nArray = TunerConfiguration.getDefaultDABSetup();
        this.guiHandler.itemSelected(10129, nArray[0], 0);
        this.guiHandler.itemSelected(10130, nArray[1], 0);
        try {
            this.dabDsi.reset(1);
            this.dabDsi.reset(2);
        }
        catch (DSIFatalException dSIFatalException) {
            logTunerDabDSI.log(1000000, 65793, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            logTunerDabDSI.log(1000000, 65793, (Throwable)dSINonFatalException);
        }
    }

    public void selectNextService(int n, boolean bl, boolean bl2) {
        logTunerDabDSI.log(1000000, 65913, (long)n);
        this.guiHandler.getDabListHandler().blockList();
        if (TunerStatus.scanModeIsActive) {
            if (this.scanIndex == -1) {
                this.scanIndex = this.guiHandler.getDabListHandler().getFullDABList().getSelected();
                if (this.scanIndex == -1) {
                    this.scanIndex = 0;
                }
            } else {
                int n2 = this.guiHandler.getDabListHandler().getFullDABList().getSelected();
                if (n2 == -1 || n2 == this.scanIndex) {
                    AppTuner.getInstance().setScanMode(false);
                    this.scanIndex = -1;
                    return;
                }
            }
        }
        this.guiHandler.getDabListHandler().tuneNextObjectFromList(n, bl, bl2);
        this.guiHandler.flushModelGroup();
    }

    public void updateDetectedDevice(final int n, final int n2) {
        if (n2 != 1) {
            DABTuner.logTunerDabDSI.log(1000000, 65914);
            return;
        }
        switch (n) {
            case 2:
            case 3: {
                if (AbstractTuner.getBandState().getActiveTuner() == 5) {
                    this.guiHandler.occupyCommonModels();
                }
                if (!this.dabDetected) {
                    AbstractTuner.getModelPool().dabAvailableChoice.setValue(1);
                    AbstractTuner.getModelPool().dabAvailableChoice.setStatus(1);
                    AbstractTuner.getModelPool().dabDoubleTunerChoice.setValue(1);
                    AbstractTuner.getBandState().addToBandList(5);
                    this.dabDetected = true;
                    if (getActiveService() != null) {
                        if (getActiveService().SID != 0L) {
                            AbstractTuner.logTunerMain.log(1000000, 65860);
                            this.selectService(2, getActiveService().SID, getActiveService().EnsID, getActiveService().EnsECC, 0);
                        }
                        else {
                            AbstractTuner.logTunerMain.log(1000000, 65861);
                        }
                    }
                    this.updateVolumelock();
                }
                if (n == 3) {
                    TunerAudioMgmt.getInstance().restoreEntertainmentAudio();
                    break;
                }
                break;
            }
            default: {
                AbstractTuner.getModelPool().dabAvailableChoice.setValue(0);
                this.dabDetected = false;
                for (int length = AbstractTuner.getModelPool().combiBandList.getLength(), i = 0; i < length; ++i) {
                    if (((IntegerListCell)AbstractTuner.getModelPool().combiBandList.getCell(i, 0)).getValue() == 5) {
                        AbstractTuner.getModelPool().combiBandList.removeRow(i);
                        break;
                    }
                }
                break;
            }
        }
        this.updateVolumelock();
    }

    public void updateDataServiceList(DataServiceInfo[] dataServiceInfoArray, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65915);
            return;
        }
        logTunerDabDSI.log(10000000, 65916, (long)dataServiceInfoArray.length);
        if (this.selectOrSeekRunning) {
            logTunerDabDSI.log(1000000, "store in bufferedDataServiceList");
            bufferedDataServiceList = dataServiceInfoArray;
        } else {
            this.guiHandler.getDabDataHandler().setDataServiceList(dataServiceInfoArray);
        }
    }

    public void updateQualityInfo(String string, int n) {
        if (n != 1) {
            logTunerDabDSI.log(1000000, 65914);
            return;
        }
        if (Utilities.isQnx()) {
            logTunerDabDSI.log(10000000, 65917, (Object)string);
            Utilities.getSysApp().getModelBank().tunDabDebugInfoLabel.setText(string);
        }
    }

    public void selectDataServiceStatus(int n) {
        logTunerDabDSI.log(10000000, 65918, (long)n);
        this.guiHandler.getDabDataHandler().selectDataServiceStatus(n);
    }

    public void fireTimer(Timer timer) {
        if (timer.equals(this.radioTextTimer) && AbstractTuner.getModelPool().funcDABTextChoice.getStatus() == 0) {
            AbstractTuner.getModelPool().funcDABTextChoice.setValue(-2);
            AbstractTuner.getModelPool().funcDABTextChoice.setStatus(1);
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public int getCurSyncState() {
        return this.curSyncState;
    }

    public void updateAnnouncementFilterSwitchStatus(int n, int n2) {
        if (n2 == 1) {
            logTunerDabDSI.log(10000000, 65919, (long)n);
        }
    }

    public void updateAnnouncementStatus(int n, int n2) {
    }

    public void updateLinkingUsageStatus(int n, int n2) {
        if (n2 == 1) {
            logTunerDabDSI.log(10000000, 65920, (long)n);
        }
    }

    public void abortAnnouncement() {
    }

    public String getNameOfCurrentService() {
        if (DABTuner.getActiveService() != null) {
            return DABTuner.getActiveService().FullName;
        }
        return "Unknown service";
    }

    public void setComponentUsage(final boolean b) {
        if (this.dabDsi == null) {
            return;
        }
        int n;
        if (b) {
            n = 2;
        }
        else {
            n = 1;
        }
        try {
            DABTuner.logTunerDabDSI.log(1000000, 65813, n);
            this.dabDsi.switchLinkingDeviceUsage(n);
        }
        catch (final DSINonFatalException ex) {
            DABTuner.logTunerDabDSI.log(1000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            DABTuner.logTunerDabDSI.log(1000, "DSIFatalException occured!", ex2);
        }
    }

    public void switchAnnouncementMode(int n) {
    }

    public int getCurLinkState() {
        return this.curLinkState;
    }

    public void selectServiceAndHighlight(int n, TunerObjectContainer tunerObjectContainer) {
        DABStationListHandler dABStationListHandler = this.guiHandler.getDabListHandler();
        long l;
        int n3;
        short s;
        int n2;
        if (n == 2) {
            l = tunerObjectContainer.getDABService().SID;
            n3 = tunerObjectContainer.getDABService().EnsID;
            s = tunerObjectContainer.getDABService().getEnsECC();
            n2 = 0;
            this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
        } else if (n == 3) {
            l = tunerObjectContainer.getComponent().SID;
            n3 = tunerObjectContainer.getComponent().EnsID;
            s = tunerObjectContainer.getComponent().getEnsECC();
            n2 = tunerObjectContainer.getComponent().getSCIDI();
            this.guiHandler.setActiveTunerObject(tunerObjectContainer, true);
        } else {
            return;
        }
        dABStationListHandler.highlightItem(tunerObjectContainer, true);
        this.selectService(n, l, n3, s, n2);
    }

    public void updateVolumelock() {
        AbstractTuner.logTunerAudio.log(10000000, "DABTuner.updateVolumelock() --> selectOrSeekActive: %1", this.selectOrSeekRunning);
        AbstractTuner.logTunerAudio.log(10000000, "DABTuner.updateVolumelock() --> dabDetected:%1, curSyncState:%2, curLinkState:%3", (Object)String.valueOf(this.dabDetected), (long)this.curSyncState, (long)this.curLinkState);
        if (!this.dabDetected) {
            TunerAudioMgmt.getInstance().lockVolume(5);
        } else if (this.selectOrSeekRunning) {
            TunerAudioMgmt.getInstance().lockVolume(5);
        } else if (this.curSyncState != 4 && this.curLinkState == 1) {
            TunerAudioMgmt.getInstance().lockVolume(5);
        } else {
            TunerAudioMgmt.getInstance().unlockVolume(5);
        }
    }

    public void setCurSyncState(int n) {
        this.curSyncState = n;
    }

    public static void setActiveService(ServiceInfo serviceInfo) {
        logTunerDabDSI.log(10000000, "replacing active service with: %1", (Object)serviceInfo);
        activeService = serviceInfo;
        DABTuner.setBufferedService(serviceInfo);
    }

    public static ServiceInfo getActiveService() {
        return activeService;
    }

    public static void setBufferedService(ServiceInfo serviceInfo) {
        logTunerDabDSI.log(10000000, "replacing buffered service with: %1", (Object)serviceInfo);
        bufferedService = serviceInfo;
    }

    public static ServiceInfo getBufferedService() {
        return bufferedService;
    }

    public static void setActiveEnsemble(EnsembleInfo ensembleInfo) {
        logTunerDabDSI.log(10000000, "replacing active ensemble with: %1", (Object)ensembleInfo);
        activeEnsemble = ensembleInfo;
        DABTuner.setBufferedEnsemble(ensembleInfo);
    }

    public static EnsembleInfo getActiveEnsemble() {
        return activeEnsemble;
    }

    public static void setBufferedEnsemble(EnsembleInfo ensembleInfo) {
        logTunerDabDSI.log(10000000, "replacing buffered ensemble with: %1", (Object)ensembleInfo);
        bufferedEnsemble = ensembleInfo;
    }

    public static EnsembleInfo getBufferedEnsemble() {
        return bufferedEnsemble;
    }

    public static void setActiveComponent(ComponentInfo componentInfo) {
        logTunerDabDSI.log(10000000, "replacing active component with: %1", (Object)componentInfo);
        activeComponent = componentInfo;
        DABTuner.setBufferedComponent(componentInfo);
    }

    public static ComponentInfo getActiveComponent() {
        return activeComponent;
    }

    public static void setBufferedComponent(ComponentInfo componentInfo) {
        logTunerDabDSI.log(10000000, "replacing buffered component with: %1", (Object)componentInfo);
        bufferedComponent = componentInfo;
    }

    public static ComponentInfo getBufferedComponent() {
        return bufferedComponent;
    }

    public boolean getIgnoreSyncState() {
        logTunerDabDSI.log(10000000, "getIgnoreSyncState(): %1", this.ignoreSyncState);
        return this.ignoreSyncState;
    }

    public void setIgnoreSyncState(boolean bl) {
        this.ignoreSyncState = bl;
        logTunerDabDSI.log(10000000, "setIgnoreSyncState(): %1", this.ignoreSyncState);
    }

    static {
        bufferedDataServiceList = null;
        logTunerDabDSI = Utilities.getLogChannel("App.Tuner.DAB.DSI");
    }
}

