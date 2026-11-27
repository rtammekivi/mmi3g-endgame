/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.interapp.NaviService;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.interapp.maptmc.MapService;
import de.audi.atip.interapp.navtmc.TMCService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.commandlist.CommandListManager;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tmc.InfoStorageManager;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCDefaultListener;
import de.audi.tghu.info.app.tmc.TMCDetailViewSpeaker;
import de.audi.tghu.info.app.tmc.TMCEngineeringHandler;
import de.audi.tghu.info.app.tmc.TMCInvisibleReadOutList;
import de.audi.tghu.info.app.tmc.TMCListRowBuilder;
import de.audi.tghu.info.app.tmc.TMCListener;
import de.audi.tghu.info.app.tmc.TMCModelListener;
import de.audi.tghu.info.app.tmc.TMCOverviewList;
import de.audi.tghu.info.app.tmc.TMCSimulation;
import de.audi.tghu.info.app.tmc.TMCSpeechHelper;
import de.audi.tghu.info.app.tmc.TMCTitleLineManager;
import de.audi.tghu.info.app.tmc.commands.TMCCmdListManager;
import de.audi.tghu.info.app.tmc.readout.AppTMCReadOut;
import de.audi.tghu.tts.TTSManager;
import java.util.Calendar;
import java.util.Date;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tmc.DSITmc;
import org.dsi.ifc.tmc.DSITmcListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public class AppTMC
implements TMCService,
I18NTarget,
MessageListener {
    private boolean rgActive = false;
    private TTSManager ttsManagerOverviewList;
    private TTSManager ttsManagerDetailView;
    private AppTMCReadOut tmcReadOutApp;
    private DSITmc dsiTmc;
    private TMCDefaultListener tmcDefaultHandler;
    private TMCListener tmcHandler;
    private TMCModelListener tmcModelListener;
    private LogChannel logMain;
    private boolean hmiActive;
    private long totalEvents;
    private TMCOverviewList listManager;
    private MapService mapService;
    private NaviService naviService;
    private RenderingInfoProvider iconHandler;
    private TMCInvisibleReadOutList readOutMgr;
    private long distanceToDestination;
    private boolean detailViewEntered = false;
    private boolean readOutDetailViewEntered = false;
    private boolean overviewListEntered = false;
    private boolean readOutMapEntered = false;
    private boolean readOutOverviewEntered = false;
    private boolean mapEntered = false;
    private TMCListRowBuilder listRowBuilder;
    private TMCSpeechHelper speechHelper;
    private TMCEngineeringHandler engHandler;
    private TMCDetailViewSpeaker detailViewSpeaker;
    private InfoStorageManager storageManager;
    private CommandListManager cmdListManagerOverview;
    private CommandListManager cmdListManagerVisibleReadout;
    private CommandListManager cmdListManagerInvisibleReadout;
    private long timestampDistanceUpdate = System.currentTimeMillis();
    private Calendar calendar;
    private int overviewListCount = 0;
    private int visibleReadOutListCount = 0;
    private int invisibleReadOutListCount = 0;
    private DateMetric dm;

    public AppTMC(LogChannelFactory logChannelFactory, TTSManager tTSManager, TTSManager tTSManager2, AppTMCReadOut appTMCReadOut) {
        this.logMain = logChannelFactory.getLogChannel("App.TMC.Main");
        this.calendar = Calendar.getInstance();
        this.dm = new DateMetric(this.calendar.getTime(), 1);
        this.listRowBuilder = new TMCListRowBuilder(this, this.logMain);
        this.ttsManagerOverviewList = tTSManager;
        this.ttsManagerDetailView = tTSManager2;
        this.engHandler = new TMCEngineeringHandler(this, this.logMain);
        this.tmcReadOutApp = appTMCReadOut;
        this.tmcModelListener = new TMCModelListener(this, logChannelFactory);
        this.tmcDefaultHandler = new TMCDefaultListener(this, logChannelFactory);
        this.cmdListManagerOverview = new TMCCmdListManager(this.logMain, this.tmcDefaultHandler);
        this.cmdListManagerInvisibleReadout = new TMCCmdListManager(this.logMain, this.tmcDefaultHandler);
        this.cmdListManagerVisibleReadout = new TMCCmdListManager(this.logMain, this.tmcDefaultHandler);
        this.tmcHandler = new TMCListener(this.cmdListManagerOverview, this.cmdListManagerInvisibleReadout, this.cmdListManagerVisibleReadout, logChannelFactory);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        this.listManager = new TMCOverviewList(logChannelFactory, infoModelBank.tmcOverviewDynamicList, 1L, this);
        this.readOutMgr = new TMCInvisibleReadOutList(logChannelFactory, this.tmcModelListener.getReadOutModel(), 2L, this);
        this.speechHelper = new TMCSpeechHelper(Framework.getHMIService(), this.logMain);
        this.detailViewSpeaker = new TMCDetailViewSpeaker(this.ttsManagerDetailView, this.logMain, this.speechHelper);
    }

    public void removeMsg(int n) {
        ((TMCSimulation)this.dsiTmc).removeMsg(n);
    }

    public void removeMsg(int n, int n2) {
        ((TMCSimulation)this.dsiTmc).removeMsg(n, n2);
    }

    public TMCModelListener getHmiListener() {
        return this.tmcModelListener;
    }

    public CommandListManager getCmdListManagerOverview() {
        return this.cmdListManagerOverview;
    }

    public CommandListManager getCmdListManagerInvisibleReadout() {
        return this.cmdListManagerInvisibleReadout;
    }

    public CommandListManager getCmdListManagerVisibleReadout() {
        return this.cmdListManagerVisibleReadout;
    }

    public InfoStorageManager getStorageManager() {
        return this.storageManager;
    }

    public void setStorageManager(InfoStorageManager infoStorageManager) {
        this.storageManager = infoStorageManager;
    }

    public TMCOverviewList getOverviewList() {
        return this.listManager;
    }

    public void setRenderingInfoProvider(RenderingInfoProvider renderingInfoProvider) {
        this.iconHandler = renderingInfoProvider;
    }

    public RenderingInfoProvider getIconHandler() {
        return this.iconHandler;
    }

    public TMCDetailViewSpeaker getDetailViewSpeaker() {
        return this.detailViewSpeaker;
    }

    TTSManager getTTSManagerOverviewList() {
        return this.ttsManagerOverviewList;
    }

    TTSManager getTTSManagerDetailView() {
        return this.ttsManagerDetailView;
    }

    boolean isReadOutDetailViewEntered() {
        return this.readOutDetailViewEntered;
    }

    public boolean isReadOutOverviewListEntered() {
        return this.readOutOverviewEntered;
    }

    public boolean isOverviewListEntered() {
        return this.overviewListEntered;
    }

    boolean isMapEntered() {
        return this.mapEntered;
    }

    boolean isReadOutMapEntered() {
        return this.readOutMapEntered;
    }

    boolean isRgActive() {
        return this.rgActive;
    }

    public void setRgActive(boolean bl) {
        this.rgActive = bl;
    }

    public TMCModelListener getHMIListener() {
        return this.tmcModelListener;
    }

    public AppTMCReadOut getReadOutApp() {
        return this.tmcReadOutApp;
    }

    public TMCSpeechHelper getSpeechHelper() {
        return this.speechHelper;
    }

    public TMCListRowBuilder getListRowBuilder() {
        return this.listRowBuilder;
    }

    public TMCEngineeringHandler getEngineeringHandler() {
        return this.engHandler;
    }

    public TMCInvisibleReadOutList getReadOutManager() {
        return this.readOutMgr;
    }

    public long getDistance(TmcMessageExt tmcMessageExt) {
        long l = 0L;
        if (tmcMessageExt.distanceToEvent >= 0L) {
            l = this.getDistanceToDestination() - tmcMessageExt.distanceToEvent;
            this.logMain.log(10000000, 328188, l);
        }
        return l;
    }

    TMCTitleLineManager getTitleLineManager() {
        return this.tmcDefaultHandler.getTitleLineManager();
    }

    public DSITmcListener getTMCHandler() {
        return this.tmcHandler;
    }

    long getDistanceToDestination() {
        return this.distanceToDestination;
    }

    public void setTotalEvents(long l) {
        this.logMain.log(10000000, 328189, l);
        this.totalEvents = l;
        if (this.isReadOutOverviewListEntered()) {
            if (!TMCConst.usingOnlyTwoWindows()) {
                this.readOutMgr.getVisibleReadOutList().setCounterLabel(l);
            } else {
                this.readOutMgr.setCounterLabel(l);
            }
        } else {
            this.listManager.setCounterLabel(l);
        }
    }

    long getTotalEvents() {
        return this.totalEvents;
    }

    boolean isDetailViewEntered() {
        return this.detailViewEntered;
    }

    public void contReadingOutWithMessage(ListRow listRow) {
        this.logMain.log(10000000, 328190);
        this.readOutMgr.contReadingOutWithMessage(listRow);
    }

    void showDetailedTmcMessage() {
        this.logMain.log(10000000, 328191);
        this.listManager.showDetailedTmcMessage();
    }

    void showNextDetailMessage() {
        this.logMain.log(10000000, 328192);
        this.listManager.showNextDetailedTmcMessage();
    }

    void searchForNextTMCMessageShowingInMap() {
        this.logMain.log(10000000, 328193);
        this.listManager.searchForNextTMCMessageShowingInMap();
    }

    void showPreviousDetailMessage() {
        this.logMain.log(10000000, 328194);
        this.listManager.showPreviousDetailedTmcMessage();
    }

    void setTitleOfDetailView() {
        TmcMessageExt tmcMessageExt = this.listManager.getCurrentMessage();
        this.setTitleOfDetailView(tmcMessageExt);
    }

    void setTitleOfDetailView(TmcMessageExt tmcMessageExt) {
        String string = "n.a.";
        if (tmcMessageExt == null) {
            this.calendar.setTime(new Date(0L));
        } else {
            string = tmcMessageExt.getProviderName();
            this.calendar.setTime(new Date(tmcMessageExt.getTimeStamp() * 1000L));
        }
        StringBuffer stringBuffer = new StringBuffer();
        if (tmcMessageExt == null) {
            stringBuffer.append("X");
        } else {
            stringBuffer.append(tmcMessageExt.getMessageCount());
        }
        stringBuffer.append("/");
        stringBuffer.append(this.getTotalEvents());
        stringBuffer.append(" ");
        stringBuffer.append(string);
        stringBuffer.append(" - ");
        this.dm.setDate(this.calendar.getTime());
        stringBuffer.append(this.dm.format());
        InfoModelBank infoModelBank = ModelAccess.getModels();
        infoModelBank.tmcInfoDetailTitleLabel.setText(stringBuffer.toString());
        TMCConst.checkShowNextReturnButtonInDetailView(tmcMessageExt, this.getTotalEvents());
    }

    void requestInitialTMCWindow() {
        this.logMain.log(10000000, 328195);
        this.listManager.requestInitialWindow();
        this.readOutMgr.requestInitialWindow();
    }

    public void requestTMCWindow(int n, int n2, int[] nArray, long l) {
        if (this.dsiTmc == null) {
            this.logMain.log(10000000, 328196);
            return;
        }
        try {
            this.logMain.log(10000000, 328197, (long)n, (long)n2);
            switch ((int)l) {
                case 1: {
                    this.logMain.log(10000000, 328198);
                    this.dsiTmc.setTmcWindowOne(n, n2, nArray);
                    break;
                }
                case 2: {
                    this.logMain.log(10000000, 328198);
                    this.dsiTmc.setTmcWindowTwo(n, n2, nArray);
                    break;
                }
                case 3: {
                    this.logMain.log(10000000, 328198);
                    this.dsiTmc.setTmcWindowThree(n, n2, nArray);
                    break;
                }
                default: {
                    this.logMain.log(10000000, 328199);
                    return;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.logMain.log(10000, 328200, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logMain.log(10000, 328200, (Throwable)dSINonFatalException);
        }
    }

    void updateIsEngineeringMode(boolean bl) {
        this.logMain.log(10000000, 328201, bl);
        this.engHandler.updateIsEngineeringMode(bl);
    }

    public void updateTmcWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n, long l2) {
        this.logMain.log(10000000, 328202, l2);
        this.setTotalEvents(l);
        this.setTitleOfDetailView(this.getOverviewList().getMessageOfDetailView());
        switch ((int)l2) {
            case 1: {
                this.overviewListCount = tmcMessageExtArray.length;
                this.listManager.updateTmcWindow(tmcMessageExtArray, l, n);
                break;
            }
            case 2: {
                this.invisibleReadOutListCount = tmcMessageExtArray.length;
                this.readOutMgr.updateTmcWindow(tmcMessageExtArray, l, n);
                break;
            }
            case 3: {
                this.visibleReadOutListCount = tmcMessageExtArray.length;
                this.readOutMgr.getVisibleReadOutList().updateTmcWindow(tmcMessageExtArray, l, n);
                break;
            }
            default: {
                this.logMain.log(10000000, 328203, l2);
            }
        }
        this.logMain.log(10000000, 328204, (long)this.overviewListCount, (long)this.visibleReadOutListCount, (long)this.invisibleReadOutListCount);
        boolean bl = false;
        if (SysConst.getSysConst(28) == 2) {
            bl = this.overviewListCount > 0;
        } else if (TMCConst.usingOnlyTwoWindows()) {
            bl = this.overviewListCount > 0 && this.invisibleReadOutListCount > 0;
        } else if (TMCConst.readOutTmcMessagesDeactivated()) {
            bl = this.overviewListCount > 0;
        } else {
            bl = this.overviewListCount > 0 && this.visibleReadOutListCount > 0 && this.invisibleReadOutListCount > 0;
        }
        InfoModelBank infoModelBank = ModelAccess.getModels();
        if (infoModelBank.tmcInfoAvailableChoice.getValue() != -1) {
            this.logMain.log(10000000, "[WindowHandling#AppTMC#updateTmcWindow] Set available choice model.");
            if (bl) {
                if (infoModelBank.tmcInfoAvailableChoice.getValue() != 1) {
                    infoModelBank.tmcInfoAvailableChoice.setValue(1);
                }
            } else if (infoModelBank.tmcInfoAvailableChoice.getValue() != 0) {
                infoModelBank.tmcInfoAvailableChoice.setValue(0);
            }
        } else {
            this.logMain.log(10000000, "[WindowHandling#AppTMC#updateTmcWindow] Setting the available choice model is not allowed.");
        }
    }

    void requestNewOverviewListWindow(ListRow listRow) {
        this.logMain.log(10000000, 328205);
        this.listManager.requestNewWindow(listRow);
    }

    void requestNewInvisibleReadOutListWindow(ListRow listRow) {
        this.logMain.log(10000000, 328206);
        this.readOutMgr.requestNewWindow(listRow);
    }

    void requestNewVisibleReadOutListWindow(ListRow listRow) {
        this.logMain.log(10000000, 328207);
        this.readOutMgr.getVisibleReadOutList().requestNewWindow(listRow);
    }

    public void tmcWindowChanged(long l) {
        this.logMain.log(10000000, 328208, l);
        switch ((int)l) {
            case 1: {
                this.listManager.tmcWindowChanged();
                break;
            }
            case 2: {
                this.readOutMgr.tmcWindowChanged();
                break;
            }
            case 3: {
                this.readOutMgr.tmcVisibleReadOutWindowChanged();
                break;
            }
            default: {
                this.logMain.log(10000000, 328203, l);
            }
        }
    }

    void itemFocusedInOverviewList(ListRow listRow, int n) {
        this.logMain.log(10000000, 328209);
        this.listManager.itemFocused(listRow, n);
    }

    void itemFocusedInVisibleReadOutList(ListRow listRow, int n) {
        this.logMain.log(10000000, 328210);
        this.readOutMgr.getVisibleReadOutList().itemFocused(listRow, n);
    }

    boolean isHmiActive() {
        return this.hmiActive;
    }

    public void stop() {
        this.tmcDefaultHandler.stop();
        this.tmcDefaultHandler = null;
        this.listManager = null;
        this.logMain = null;
    }

    public void setTmcService(DSIBase dSIBase) {
        this.logMain.log(10000000, 328211);
        this.dsiTmc = (DSITmc)dSIBase;
        this.speechHelper.setTmcDsi(this.dsiTmc);
        try {
            this.dsiTmc.setNotification(new short[]{1, 2, 3, 4, 5, 6, 7, 8}, (DSIListener)this.tmcHandler);
            this.logMain.log(10000000, 328212);
            this.requestInitialTMCWindow();
        }
        catch (DSIFatalException dSIFatalException) {
            this.logMain.log(10000, "[AppTMC#setTmcService] %1: cannot register as listener with %2" + dSIFatalException, (Object)(org.dsi.ifc.tmc.DSITmc.class).getName());
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logMain.log(100000, 328213, (Object)dSINonFatalException, (Object)(org.dsi.ifc.tmc.DSITmc.class).getName());
        }
    }

    public void releaseTmcService() {
        try {
            this.dsiTmc.clearNotification(new short[]{1, 2, 3}, (DSIListener)this.tmcHandler);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logMain.log(10000, "[AppTMC#releaseTmcService] %1: cannot release TMC listener with %2" + dSIFatalException, (Object)(org.dsi.ifc.tmc.DSITmc.class).getName());
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logMain.log(100000, 328214, (Object)dSINonFatalException, (Object)(org.dsi.ifc.tmc.DSITmc.class).getName());
        }
        this.dsiTmc = null;
    }

    public void setMapService(MapService mapService) {
        this.logMain.log(10000000, 328215);
        this.mapService = mapService;
        InfoModelBank infoModelBank = ModelAccess.getModels();
        int n = infoModelBank.infoSetupAutoRedirInfoChoice.getValue();
        if (n == 0) {
            this.logMain.log(10000000, 328216);
            this.mapService.enableAutomaticRouteDiversion(true);
        } else {
            this.logMain.log(10000000, 328217);
            this.mapService.enableAutomaticRouteDiversion(false);
        }
    }

    public void setNaviService(NaviService naviService) {
        this.naviService = naviService;
    }

    public NaviService getNaviService() {
        return this.naviService;
    }

    public MapService getMapService() {
        return this.mapService;
    }

    public void singleSpeak(String string) {
        this.ttsManagerDetailView.singleSpeak(string);
    }

    public void startSession() {
        this.ttsManagerOverviewList.startSession();
    }

    public void stopSession() {
        this.ttsManagerOverviewList.stopSession();
    }

    public void speakNoTmcMessages() {
        this.logMain.log(10000000, 328218);
        this.ttsManagerDetailView.singleSpeak("Keine Verkehrsnachrichten verf\u00fcgbar.");
    }

    public void speakSelectedTmcMessage() {
        TmcMessageExt tmcMessageExt = this.listManager.getCurrentMessage();
        this.logMain.log(10000000, 328219, (Object)tmcMessageExt);
        this.detailViewSpeaker.speak(tmcMessageExt);
    }

    public void abortSpeakingSelectedTmcMessage() {
        this.logMain.log(10000000, 328220);
        this.detailViewSpeaker.abort();
    }

    public void setLanguage(int n) {
        this.logMain.log(10000000, 328221, (long)n);
        String string = I18NTarget.LANGUAGES[n].getCode();
        this.logMain.log(10000000, 328222, (Object)string);
        this.logMain.log(10000000, 328223);
        this.ttsManagerOverviewList.setLanguage(string);
        this.logMain.log(10000000, 328224);
        this.logMain.log(10000000, 328225);
        if (TMCConst.isNarVariant()) {
            this.logMain.log(10000000, 328226);
            this.listManager.updateDistanceAndDirectionInNarVersion();
            this.readOutMgr.updateDistanceAndDirectionInNarVersion();
            this.readOutMgr.getVisibleReadOutList().updateDistanceAndDirectionInNarVersion();
        } else {
            this.logMain.log(10000000, 328227);
        }
        this.tmcReadOutApp.getTTSManager().setLanguage(string);
        this.logMain.log(10000000, 328228);
    }

    public void hmiActivated() {
        this.hmiActive = true;
        this.logMain.log(10000000, 328229);
    }

    public void hmiDeactivated() {
        this.hmiActive = false;
        this.logMain.log(10000000, 328230);
    }

    public void tmcOverviewListEntered() {
        this.logMain.log(10000000, 328231);
        this.overviewListEntered = true;
    }

    public void tmcReadoutDetailViewEntered() {
        this.logMain.log(10000000, 328232);
        SysApp.getInstance().getModelBank().tmcReadoutActiveChoice.setValue(1);
        this.readOutDetailViewEntered = true;
        this.speakSelectedTmcMessage();
    }

    public void tmcReadoutDetailViewLeft() {
        this.logMain.log(10000000, 328233);
        SysApp.getInstance().getModelBank().tmcReadoutActiveChoice.setValue(0);
        this.readOutDetailViewEntered = false;
        this.abortSpeakingSelectedTmcMessage();
    }

    public void tmcOverviewListLeft() {
        this.logMain.log(10000000, 328234);
        this.overviewListEntered = false;
    }

    public void tmcReadOutOverviewListEntered() {
        this.logMain.log(10000000, 328235);
        this.readOutOverviewEntered = true;
        this.listManager.startReadingOut();
        this.readOutMgr.startReadingOut();
    }

    public void tmcReadOutOverviewListLeft() {
        this.logMain.log(10000000, 328236);
        this.readOutOverviewEntered = false;
        this.readOutMgr.stopReadingOut();
    }

    public void tmcDetailViewEntered() {
        this.logMain.log(10000000, 328237);
        this.detailViewEntered = true;
    }

    public void tmcDetailViewLeft() {
        this.logMain.log(10000000, 328238);
        this.detailViewEntered = false;
    }

    public void tmcMapEntered() {
        this.logMain.log(10000000, 328239);
        this.mapEntered = true;
        if (this.mapService != null) {
            this.mapService.mapEntered(0);
            this.listManager.showCurrentMessageInMap();
        }
    }

    public void tmcMapLeft() {
        this.logMain.log(10000000, 328240);
        this.mapEntered = false;
        if (this.mapService != null) {
            this.mapService.mapLeft();
        }
    }

    public void tmcReadoutMapEntered() {
        this.logMain.log(10000000, 328241);
        SysApp.getInstance().getModelBank().tmcReadoutActiveChoice.setValue(1);
        this.readOutMapEntered = true;
        this.speakSelectedTmcMessage();
    }

    public void tmcReadoutMapLeft() {
        this.logMain.log(10000000, 328242);
        SysApp.getInstance().getModelBank().tmcReadoutActiveChoice.setValue(0);
        this.readOutMapEntered = false;
        this.abortSpeakingSelectedTmcMessage();
    }

    public void tmcBreakfastMapEntered() {
        this.logMain.log(10000000, 328243);
        if (this.mapService != null) {
            this.mapService.mapEntered(1);
        } else {
            this.logMain.log(10000000, 328244);
        }
    }

    public void tmcBreakfastMapLeft() {
        this.logMain.log(10000000, 328245);
        if (this.mapService != null) {
            this.mapService.mapLeft();
        } else {
            this.logMain.log(10000000, 328246);
        }
    }

    public void updateDistanceToDestination(long l) {
        long l2 = System.currentTimeMillis();
        this.logMain.log(10000000, 328247, l);
        this.distanceToDestination = l;
        this.listManager.updateDistanceToDestination(l);
        this.tmcReadOutApp.updateDistanceToDestination(l);
        if (TMCConst.isNarVariant()) {
            this.logMain.log(10000000, 328248);
            long l3 = l2 - this.timestampDistanceUpdate;
            if (l3 > 10000L) {
                this.logMain.log(10000000, 328249, l3);
                this.listManager.updateDistanceAndDirectionInNarVersion();
                this.readOutMgr.updateDistanceAndDirectionInNarVersion();
                this.readOutMgr.getVisibleReadOutList().updateDistanceAndDirectionInNarVersion();
                this.timestampDistanceUpdate = l2;
            } else {
                this.logMain.log(10000000, 328250, l3);
            }
        } else {
            this.logMain.log(10000000, 328251);
        }
    }

    public int repeatOrAbortTmcMessageReadOutSince(long l) {
        this.logMain.log(10000000, 328252, l);
        return this.tmcReadOutApp.repeatOrAbortTmcMessageReadOutSince(l);
    }

    public void updateTimeToNextAnnouncement(long l) {
        this.logMain.log(10000000, 328253, l);
        this.tmcReadOutApp.setTimeForAnnouncement(l);
    }

    public void updateRcci() {
        this.logMain.log(10000000, 328254);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        if (this.readOutOverviewEntered) {
            this.logMain.log(10000000, 328255);
            TMCConst.changeReturnToOverviewListModel();
            return;
        }
        if (this.readOutDetailViewEntered) {
            this.logMain.log(10000000, 328256);
            infoModelBank.tmcReturnToDetailViewButton.fireEvent(0);
            return;
        }
        if (this.readOutMapEntered) {
            this.logMain.log(10000000, 328257);
            this.abortSpeakingSelectedTmcMessage();
        }
    }

    public void updateRgActive(boolean bl) {
        this.logMain.log(10000000, 328258, this.rgActive, bl);
        if (this.rgActive != bl) {
            this.logMain.log(10000000, 328259);
            this.rgActive = bl;
            InfoModelBank infoModelBank = ModelAccess.getModels();
            if (this.readOutOverviewEntered) {
                this.logMain.log(10000000, 328260);
                TMCConst.changeReturnToOverviewListModel();
                return;
            }
            if (this.readOutDetailViewEntered) {
                this.logMain.log(10000000, 328261);
                infoModelBank.tmcReturnToDetailViewButton.fireEvent(0);
                return;
            }
            if (this.readOutMapEntered) {
                this.logMain.log(10000000, 328262);
                this.abortSpeakingSelectedTmcMessage();
            }
            if (this.dsiTmc != null) {
                this.logMain.log(10000000, 328263);
                this.getOverviewList().requestWindowForCurrentFocusedMessage();
            }
        } else {
            this.logMain.log(10000000, 328264);
        }
    }

    public void updateDynamicRgActive(boolean bl) {
        this.logMain.log(10000000, 328265, bl);
        this.logMain.log(10000000, 328266);
        this.getTitleLineManager().tmcDRGStatusChanged(bl);
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void processMessage(int n) {
        this.logMain.log(10000000, 328267, (long)n);
        switch (n) {
            case 34: {
                this.logMain.log(10000000, 328268, (long)n);
                if (TMCConst.isNarVariant()) {
                    this.logMain.log(10000000, 328269);
                    this.listManager.updateDistanceAndDirectionInNarVersion();
                    this.readOutMgr.updateDistanceAndDirectionInNarVersion();
                    this.readOutMgr.getVisibleReadOutList().updateDistanceAndDirectionInNarVersion();
                } else {
                    this.logMain.log(10000000, 328270);
                }
                this.setTitleOfDetailView();
                break;
            }
            default:
        }
    }

}

