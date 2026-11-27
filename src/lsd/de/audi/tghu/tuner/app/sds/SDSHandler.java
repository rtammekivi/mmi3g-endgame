/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.sds;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.GCFList;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.amfm.GUIHandlerAMFM;
import de.audi.tghu.tuner.app.dab.DABTuner;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import de.audi.tghu.tuner.app.sds.TLSFileHandler;
import de.audi.tghu.tuner.ifc.ISDSHandler;
import java.util.ArrayList;
import org.dsi.ifc.dabtuner.EnsembleInfo;

public class SDSHandler
implements ISDSHandler {
    private static SDSHandler sdsHandler;
    private static final String TSL_ANALOG = "analog.tsl";
    private static final String TSL_DAB = "dab_ensembles.tsl";
    private boolean ignoreSilentAbort = false;
    private SDSService sds;
    boolean sdsSessionActive = false;
    private TunerObjectContainer storedStation;
    private final TLSFileHandler tlsFileHandler = new TLSFileHandler();
    private int[] commands;
    private int currentVEID;

    private SDSHandler() {
        this.commands = new int[]{SDSCallContainer.TUNER_FREQUENCYSET.id, SDSCallContainer.TUNER_STATIONLISTRESCAN.id, SDSCallContainer.TUNER_STATIONSEARCHNEXT.id, SDSCallContainer.TUNER_STATIONSEARCHPREVIOUS.id, SDSCallContainer.TUNER_STATIONSET.id, SDSCallContainer.TUNER_STATIONSTORE.id, SDSCallContainer.TUNER_CATEGORYSEARCHNEXT.id, SDSCallContainer.TUNER_CATEGORYSEARCHPREVIOUS.id, SDSCallContainer.TUNER_CATEGORYSET.id, SDSCallContainer.TUNER_TRAFFICPROGRAMSET.id, SDSCallContainer.TUNER_VECREATE.id, SDSCallContainer.TUNER_WAVEBANDSET.id, SDSCallContainer.SYSTEM_TEFILERELEASE.id, SDSCallContainer.SYSTEM_TEFILEREQUEST.id, SDSCallContainer.SYSTEM_TEXTHIGHLIGHT.id, SDSCallContainer.SYSTEM_VEDATAGET.id, SDSCallContainer.SYSTEM_VEDELETE.id, SDSCallContainer.SYSTEM_VELISTGET.id, SDSCallContainer.SYSTEM_VIDEOSET.id};
        this.currentVEID = -1;
        AbstractTuner.logTunerSDS = Utilities.getLogChannel("App.Tuner.SDS");
    }

    public static synchronized SDSHandler getInstance() {
        if (sdsHandler == null) {
            sdsHandler = new SDSHandler();
        }
        return sdsHandler;
    }

    public int[] getCommands() {
        return this.commands;
    }

    public void setSDSService(SDSService sDSService) {
        if (sDSService == null) {
            sdsHandler = null;
        }
        this.sds = sDSService;
    }

    public boolean isPTTBlocked() {
        return false;
    }

    public String getStatus(int n) {
        AbstractTuner.logTunerSDS.log(10000000, 65998, (long)n);
        if (n != SDSCallContainer.SYSTEM_SESSIONSTARTEXTENDED.id) {
            AbstractTuner.logTunerSDS.log(10000000, 65999, (long)n);
            return null;
        }
        if (this.requestTEFile(TSL_ANALOG) != 0) {
            AbstractTuner.logTunerSDS.log(10000, 66000);
            return null;
        }
        int n2 = this.requestTEFile(TSL_DAB);
        return n2 == 0 ? "OK" : null;
    }

    public void processCommand(int n, String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66001, (Object)string2, (long)n);
        if (n == SDSCallContainer.TUNER_FREQUENCYSET.id) {
            this.processFrequencySet(string, string2);
        } else if (n == SDSCallContainer.TUNER_STATIONSEARCHNEXT.id) {
            AbstractTuner.logTunerSDS.log(10000000, 66003);
            AppTuner.getInstance().keyTyped(10061);
            this.sds.sendResult(n, string, GCFContainer.SDS_OK.id);
        } else if (n == SDSCallContainer.TUNER_STATIONSEARCHPREVIOUS.id) {
            AbstractTuner.logTunerSDS.log(10000000, 66004);
            AppTuner.getInstance().keyTyped(10062);
            this.sds.sendResult(n, string, GCFContainer.SDS_OK.id);
        } else if (n == SDSCallContainer.TUNER_STATIONSET.id) {
            this.processStationSet(string, string2);
        } else if (n == SDSCallContainer.TUNER_STATIONSTORE.id) {
            this.processStationStore(string);
        } else if (n == SDSCallContainer.TUNER_CATEGORYSEARCHNEXT.id) {
            this.processCategorySearchNext(string);
        } else if (n == SDSCallContainer.TUNER_CATEGORYSEARCHPREVIOUS.id) {
            this.processCategorySearchPrevious(string);
        } else if (n == SDSCallContainer.TUNER_CATEGORYSET.id) {
            this.processCategorySet(string, string2);
        } else if (n == SDSCallContainer.TUNER_TRAFFICPROGRAMSET.id) {
            this.processTrafficProgramSet(string, string2);
        } else if (n == SDSCallContainer.TUNER_VECREATE.id) {
            this.processVECreate(string, string2);
        } else if (n == SDSCallContainer.TUNER_WAVEBANDSET.id) {
            this.processWavebandSet(string, string2);
        } else if (n == SDSCallContainer.TUNER_STATIONLISTRESCAN.id) {
            AbstractTuner.logTunerSDS.log(10000000, 66005);
            this.processRescan(string);
        } else if (n == SDSCallContainer.SYSTEM_TEFILERELEASE.id) {
            this.processTEFileRelease(string);
        } else if (n == SDSCallContainer.SYSTEM_TEFILEREQUEST.id) {
            this.processTEFileRequest(string, string2);
        } else if (n == SDSCallContainer.SYSTEM_TEXTHIGHLIGHT.id) {
            this.processTextHighlight(string, string2);
        } else if (n == SDSCallContainer.SYSTEM_VEDATAGET.id) {
            this.processVEDataGet(string);
        } else if (n == SDSCallContainer.SYSTEM_VEDELETE.id) {
            this.processVEDelete(string, string2);
        } else if (n == SDSCallContainer.SYSTEM_VELISTGET.id) {
            this.processVEListGet(string);
        } else if (n == SDSCallContainer.SYSTEM_VIDEOSET.id) {
            this.processVideoSet(string, string2);
        } else {
            AbstractTuner.logTunerSDS.log(10000, 66006, (long)n);
        }
    }

    public void sessionEnded() {
        if (this.storedStation != null) {
            AbstractTuner.getMemoryState().deleteStationAtIndex(AbstractTuner.getModelPool().memoryList.getSelected());
        }
        ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).unblockList(true);
        this.storedStation = null;
        this.sdsSessionActive = false;
    }

    public void pttTyped() {
        AbstractTuner.logTunerSDS.log(10000000, 66007);
        if (!this.sdsSessionActive) {
            this.sdsSessionActive = true;
            ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).blockList();
        }
        if (TunerAudioMgmt.activeAnnouncement != 14) {
            AppTuner.getInstance().keyTyped(10094);
        }
    }

    private void processFrequencySet(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66008);
        int n = GCFContainer.SDS_ERROR.id;
        if (AbstractTuner.getBandState().getActiveTuner() != 5) {
            n = GCFContainer.SDS_OK.id;
            TunerProxyManager.getInstance().getAmFmTuner().tuneStation(GCFContainer.TUNER_FREQUENCY.getInteger(string2), 0, 1);
        }
        this.sds.sendResult(SDSCallContainer.TUNER_FREQUENCYSET.id, string, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void processStationSet(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66009);
        int n = GCFContainer.SDS_OK.id;
        int n2 = GCFContainer.TUNER_STATION_ID.getInteger(string2);
        AbstractTuner.logTunerSDS.log(1000000, 66010, (long)n2);
        int n3 = 0;
        synchronized (this.tlsFileHandler) {
            n3 = this.tlsFileHandler.tuneStationById(n2);
        }
        if (n3 == -1) {
            AbstractTuner.logTunerSDS.log(10000, 66011, (long)n2);
            n = GCFContainer.SDS_ERROR.id;
        }
        AbstractTuner.logTunerSDS.log(1000000, 66012, (long)n);
        this.sds.sendResult(SDSCallContainer.TUNER_STATIONSET.id, string, n);
    }

    private void processTrafficProgramSet(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66013);
        GCFConst gCFConst = GCFContainer.TUNER_TP_SET.getValue(string2);
        int n = this.getBoolean(gCFConst);
        AbstractTuner.logTunerSDS.log(10000000, 66014, (long)n);
        AnnouncementHandler.getInstance().switchTrafficAnnouncements(n == 1);
        this.sds.sendResult(SDSCallContainer.TUNER_TRAFFICPROGRAMSET.id, string, GCFContainer.SDS_OK.id);
    }

    private int getBoolean(GCFConst gCFConst) {
        return gCFConst == GCFContainer.TRUE ? 1 : 0;
    }

    private void processRescan(String string) {
        AbstractTuner.logTunerSDS.log(10000000, 66015);
        if (AMFMTuner.getActiveStation().waveband != 1) {
            TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler().keyTyped(10005);
        }
        this.sds.sendResult(SDSCallContainer.TUNER_STATIONLISTRESCAN.id, string, GCFContainer.SDS_OK.id);
    }

    private void processStationStore(String string) {
        AbstractTuner.logTunerSDS.log(10000000, 66016);
        int n = -1;
        switch (AbstractTuner.getBandState().getActiveTuner()) {
            case 5: {
                n = AbstractTuner.getMemoryState().getIndexByLongValue(10064, 2, DABTuner.getActiveService().SID);
                break;
            }
            case 7: {
                n = AbstractTuner.getMemoryState().getIndexByIntValue(10064, 4, SDARSTuner.activeStation.SID);
                break;
            }
            default: {
                n = AbstractTuner.getMemoryState().getIndexByStation(AbstractTuner.getModelPool().memoryList, 0, AMFMTuner.getActiveStation());
            }
        }
        if (n == -1) {
            int n2 = AbstractTuner.getMemoryState().getNextEmptyIndex();
            AbstractTuner.logTunerSDS.log(10000000, 66017, (long)n2);
            if (n2 == -1) {
                this.sdsStationStoreResult(GCFContainer.TUNER_STATIONSTORE_RESULT_NO_MEMORY, string, -1);
            }
            switch (AbstractTuner.getBandState().getActiveTuner()) {
                case 5: {
                    this.storedStation = new TunerObjectContainer(0, DABTuner.getActiveService(), 0, 0);
                    AbstractTuner.getMemoryState().storeStationAtIndex(n2, this.storedStation, -1);
                    break;
                }
                case 7: {
                    this.storedStation = new TunerObjectContainer(5, SDARSTuner.activeStation, 0, 0);
                    AbstractTuner.getMemoryState().storeStationAtIndex(n2, this.storedStation, -1);
                    break;
                }
                default: {
                    this.storedStation = new TunerObjectContainer(3, AMFMTuner.getActiveStation(), 0, 0);
                    AbstractTuner.getMemoryState().storeStationAtIndex(n2, this.storedStation, -1);
                }
            }
            this.sdsStationStoreResult(GCFContainer.TUNER_STATIONSTORE_RESULT_OK, string, -1);
        } else {
            int n3 = AbstractTuner.getMemoryState().getIntValueByIndex(10064, 3, n);
            this.sdsStationStoreResult(GCFContainer.TUNER_STATIONSTORE_RESULT_STORED, string, n3);
        }
        AbstractTuner.getModelPool().memoryList.fireEvent(0);
    }

    private synchronized void sdsStationStoreResult(GCFConst gCFConst, String string, int n) {
        StringBuffer stringBuffer = new StringBuffer(10);
        GCFContainer.TUNER_STATION_STORE_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.VE_ID.appendObject(stringBuffer, new Integer(n));
        this.sds.sendResult(SDSCallContainer.TUNER_STATIONSTORE.id, string, stringBuffer.toString());
    }

    private void processVECreate(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66018);
        int n = GCFContainer.VE_ID.getInteger(string2);
        AbstractTuner.getMemoryState().setIntValueByIndex(10064, 3, AbstractTuner.getModelPool().memoryList.getSelected(), n);
        this.sds.sendResult(SDSCallContainer.TUNER_VECREATE.id, string, GCFContainer.SDS_OK.id);
        AbstractTuner.getStorage().storeList(10064);
        this.storedStation = null;
    }

    private void processVEDataGet(String string) {
        AbstractTuner.logTunerSDS.log(10000000, 66019);
        StringBuffer stringBuffer = new StringBuffer(10);
        GCFContainer.SYSTEM_VE_DATA_GET_RESULT.appendObject(stringBuffer, GCFContainer.SYSTEM_RESULT_OK);
        GCFContainer.VE_CATEGORY.appendObject(stringBuffer, GCFContainer.VE_CATEGORY_TUNER);
        GCFContainer.VE_ID.appendObject(stringBuffer, new Integer(this.currentVEID));
        this.sds.sendResult(SDSCallContainer.SYSTEM_VEDATAGET.id, string, stringBuffer.toString());
    }

    private void processVEDelete(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66020);
        int n = GCFContainer.SDS_OK.id;
        int n2 = GCFContainer.VE_ID.getInteger(string2);
        if (n2 == -1) {
            AbstractTuner.getMemoryState().deleteAllVE();
        } else {
            int n3 = AbstractTuner.getMemoryState().getIndexByIntValue(10064, 3, n2);
            if (n3 != -1) {
                AbstractTuner.getMemoryState().setIntValueByIndex(10064, 3, n3, -1);
            }
        }
        this.sds.sendResult(SDSCallContainer.SYSTEM_VEDELETE.id, string, n);
    }

    private void processVEListGet(String string) {
        AbstractTuner.logTunerSDS.log(10000000, 66021);
        ArrayList arrayList = new ArrayList();
        if (TunerStatus.memoryListInitialized) {
            IntegerListCell integerListCell;
            for (int i = 0; i < 50; ++i) {
                integerListCell = (IntegerListCell)AbstractTuner.getModelPool().memoryList.getCell(i, 3);
                if (!(integerListCell.getValue() <= -1)) {
                    arrayList.add(new Integer(integerListCell.getValue()));
                }
            }
            arrayList.trimToSize();
            StringBuffer stringBuffer = GCFList.arrayListToGCFListStr(arrayList);
            AbstractTuner.logTunerSDS.log(10000000, 66022, (Object)stringBuffer);
            this.sdsVEListGetResult(GCFContainer.SYSTEM_RESULT_OK, string, stringBuffer);
        } else {
            AbstractTuner.logTunerSDS.log(10000, 66023);
            this.sdsVEListGetResult(GCFContainer.SYSTEM_RESULT_ERROR, string, GCFList.arrayListToGCFListStr(arrayList));
        }
    }

    private void processVideoSet(String string, String string2) {
        GCFConst gCFConst = GCFContainer.SYSTEM_RESULT_OK;
        HMIService hMIService = Utilities.getHMIService();
        int n = GCFContainer.SYSTEM_VIDEO_APPLICATION.getValue((String)string2).id;
        if (n == GCFContainer.SYSTEM_VIDEO_TUNER_DAB_SLIDESHOW.id) {
            AbstractTuner.logTunerSDS.log(100000, 66024);
            gCFConst = GCFContainer.SYSTEM_RESULT_DISABLED;
        } else if (n == GCFContainer.SYSTEM_VIDEO_TUNER_DAB_WEB.id) {
            AbstractTuner.logTunerSDS.log(100000, 66025);
            gCFConst = GCFContainer.SYSTEM_RESULT_DISABLED;
        } else if (n == GCFContainer.SYSTEM_VIDEO_TUNER_MEMORYLIST.id) {
            hMIService.fireSMEvent(0, 1023);
            AbstractTuner.logTunerSDS.log(10000000, 66026);
        } else if (n == GCFContainer.SYSTEM_VIDEO_TUNER_RADIO_TEXT.id) {
            hMIService.fireSMEvent(0, 1022);
            AbstractTuner.logTunerSDS.log(10000000, 66027);
        } else if (n == GCFContainer.SYSTEM_VIDEO_TUNER_STATIONLIST.id) {
            hMIService.fireSMEvent(0, 1024);
            AbstractTuner.logTunerSDS.log(10000000, 66028);
        } else {
            gCFConst = GCFContainer.SYSTEM_RESULT_ERROR;
            AbstractTuner.logTunerSDS.log(10000, 66029, (long)n);
        }
        this.sdsVideoSetResult(string, gCFConst);
    }

    private synchronized void sdsVideoSetResult(String string, GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer(10);
        GCFContainer.SYSTEM_VIDEO_SET_RESULT.appendObject(stringBuffer, gCFConst);
        AbstractTuner.logTunerSDS.log(10000000, 66030);
        this.sds.sendResult(SDSCallContainer.SYSTEM_VIDEOSET.id, string, stringBuffer.toString());
    }

    private synchronized void sdsVEListGetResult(GCFConst gCFConst, String string, StringBuffer stringBuffer) {
        StringBuffer stringBuffer2 = new StringBuffer(10);
        GCFContainer.SYSTEM_VE_LIST_GET_RESULT.appendObject(stringBuffer2, gCFConst);
        GCFContainer.VE_ID_LIST.appendObject(stringBuffer2, stringBuffer);
        this.sds.sendResult(SDSCallContainer.SYSTEM_VELISTGET.id, string, stringBuffer2.toString());
    }

    private void processCategorySearchNext(String string) {
        AbstractTuner.logTunerSDS.log(10000000, 66031);
        TunerProxyManager.getInstance().getDABTuner().selectEnsemble(1, 0, 0);
        this.sds.sendResult(SDSCallContainer.TUNER_CATEGORYSEARCHNEXT.id, string, GCFContainer.SDS_OK.id);
    }

    private void processCategorySearchPrevious(String string) {
        AbstractTuner.logTunerSDS.log(10000000, 66032);
        TunerProxyManager.getInstance().getDABTuner().selectEnsemble(2, 0, 0);
        this.sds.sendResult(SDSCallContainer.TUNER_CATEGORYSEARCHPREVIOUS.id, string, GCFContainer.SDS_OK.id);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void processCategorySet(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66033);
        int n = GCFContainer.SDS_OK.id;
        int n2 = GCFContainer.TUNER_CATEGORY_ID.getInteger(string2);
        AbstractTuner.logTunerSDS.log(1000000, 66034, (long)n2);
        int n3 = 0;
        synchronized (this.tlsFileHandler) {
            n3 = this.tlsFileHandler.tuneEnsembleById(n2);
        }
        if (n3 == -1) {
            AbstractTuner.logTunerSDS.log(10000, 66035, (long)n2);
            n = GCFContainer.SDS_ERROR.id;
        }
        this.sds.sendResult(SDSCallContainer.TUNER_CATEGORYSET.id, string, n);
    }

    /*
     * Enabled aggressive block sorting
     */
    private void processWavebandSet(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66036);
        int n = GCFContainer.SDS_OK.id;
        int n2 = GCFContainer.TUNER_WAVEBAND.getValue((String)string2).id;
        if (n2 == GCFContainer.TUNER_WAVEBAND_FM.id) {
            n2 = 1;
        } else if (n2 == GCFContainer.TUNER_WAVEBAND_AM.id) {
            n2 = 2;
        } else if (n2 == GCFContainer.TUNER_WAVEBAND_DAB.id) {
            if (AbstractTuner.getModelPool().dabAvailableChoice.getValue() == 1) {
                n2 = 5;
            } else {
                n = GCFContainer.TUNER_RESULT_DISABLED.id;
                this.sds.sendResult(SDSCallContainer.TUNER_WAVEBANDSET.id, string, n);
                return;
            }
        } else if (n2 == GCFContainer.TUNER_WAVEBAND_LW.id) {
            n2 = 3;
        } else if (n2 == GCFContainer.TUNER_WAVEBAND_SAT.id) {
            if (Utilities.getSysApp().getModelBank().sdarsAvailableChoice.getValue() == 1) {
                n2 = 7;
            } else {
                n = GCFContainer.SDS_ERROR.id;
                this.sds.sendResult(SDSCallContainer.TUNER_WAVEBANDSET.id, string, n);
                return;
            }
        } else {
            if (n2 == GCFContainer.TUNER_WAVEBAND_SW.id) {
                AbstractTuner.logTunerSDS.log(1000000, 66037);
                n = GCFContainer.SDS_ERROR.id;
                this.sds.sendResult(SDSCallContainer.TUNER_WAVEBANDSET.id, string, n);
                return;
            }
            AbstractTuner.logTunerSDS.log(10000, 66038, (long)n2);
            n = GCFContainer.SDS_ERROR.id;
        }
        AppTuner.getInstance().itemSelected(10006, n2, 0);
        AbstractTuner.ap.stationListEntered();
        this.sds.sendResult(SDSCallContainer.TUNER_WAVEBANDSET.id, string, n);
    }

    private void processTEFileRelease(String string) {
        this.tlsFileHandler.setFileReleased(true);
        this.sds.sendResult(SDSCallContainer.SYSTEM_TEFILERELEASE.id, string, GCFContainer.SDS_OK.id);
    }

    private void processTEFileRequest(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66039);
        int n = this.requestTEFile(GCFContainer.FILE_NAME.getString(string2));
        switch (n) {
            case 0: {
                this.sdsTEFileRequestResult(string, GCFContainer.SYSTEM_FILE_REQUEST_OK);
                break;
            }
            case -1: {
                this.sdsTEFileRequestResult(string, GCFContainer.SYSTEM_FILE_REQUEST_NOT_AVAILABLE);
                break;
            }
            default: {
                this.sds.sendResult(SDSCallContainer.SYSTEM_TEFILEREQUEST.id, string, GCFContainer.SDS_ERROR.id);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private int requestTEFile(String string) {
        if (!this.tlsFileHandler.isFileReleased()) {
            AbstractTuner.logTunerSDS.log(10000, 66040);
            return -2;
        }
        int n = -2;
        synchronized (this.tlsFileHandler) {
            if (string.equals(TSL_ANALOG)) {
                n = this.tlsFileHandler.writeFile(string, this.tlsFileHandler.getCurrentServiceList());
                if (n == 0) {
                    this.sendStationsChangedEvent();
                }
            } else if (string.equals(TSL_DAB) && (n = this.tlsFileHandler.writeFile(string, this.tlsFileHandler.getCurrentEnsembleList())) == 0) {
                this.sendEnsemblesChangedEvent();
            }
        }
        if (n == 0) {
            AbstractTuner.logTunerSDS.log(10000000, 66041);
        } else {
            ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).unblockList(true);
        }
        return n;
    }

    private void sdsTEFileRequestResult(String string, GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer(10);
        stringBuffer.setLength(0);
        GCFContainer.SYSTEM_TE_FILE_REQUEST_RESULT.appendObject(stringBuffer, gCFConst);
        this.sds.sendResult(SDSCallContainer.SYSTEM_TEFILEREQUEST.id, string, stringBuffer.toString());
    }

    private void processTextHighlight(String string, String string2) {
        AbstractTuner.logTunerSDS.log(10000000, 66042);
        this.sds.sendResult(SDSCallContainer.SYSTEM_TEXTHIGHLIGHT.id, string, GCFContainer.SDS_OK.id);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void updateTEFContent() {
        synchronized (this.tlsFileHandler) {
            this.tlsFileHandler.writeTSLSServiceContent();
        }
        this.requestTEFile(TSL_ANALOG);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void updateTEFContent(EnsembleInfo[] ensembleInfoArray) {
        synchronized (this.tlsFileHandler) {
            this.tlsFileHandler.writeTSLCategoryContent(ensembleInfoArray);
        }
        this.requestTEFile(TSL_DAB);
    }

    public int getType() {
        return 5;
    }

    public boolean isSDSSessionActive() {
        if (this.sdsSessionActive) {
            return TunerAudioMgmt.getInstance().isSDSActive();
        }
        return this.sdsSessionActive;
    }

    public void sendVEDeleteEvent(int n) {
        if (this.sds == null) {
            AbstractTuner.logTunerSDS.log(10000, 66043);
            return;
        }
        this.currentVEID = n;
        GCFConst gCFConst = GCFContainer.VE_DELETE;
        int n2 = gCFConst.id;
        AbstractTuner.logTunerSDS.log(10000000, 66044, (Object)gCFConst.name, (long)n2);
        this.sds.sendSDSEvent(n2, GCFContainer.VE_CATEGORY_TUNER.id);
    }

    public void sendVEPlayEvent(int n) {
        if (this.sds == null) {
            AbstractTuner.logTunerSDS.log(10000, 66045);
            return;
        }
        this.currentVEID = n;
        GCFConst gCFConst = GCFContainer.VE_READOUT;
        int n2 = gCFConst.id;
        AbstractTuner.logTunerSDS.log(10000000, 66046, (Object)gCFConst.name, (long)n2);
        this.sds.sendSDSEvent(n2, GCFContainer.VE_CATEGORY_TUNER.id);
    }

    public void sendPauseEvent() {
        if (this.sds == null) {
            AbstractTuner.logTunerSDS.log(10000, 66047);
            return;
        }
        GCFConst gCFConst = GCFContainer.PAUSE;
        int n = gCFConst.id;
        AbstractTuner.logTunerSDS.log(10000000, 66048, (Object)gCFConst.name, (long)n);
        this.sds.sendSDSEvent(n, GCFContainer.SYSTEM_VIDEO_TUNER.id);
    }

    public void sendResumeEvent(boolean bl) {
        if (this.sds == null) {
            AbstractTuner.logTunerSDS.log(10000, 66049);
            return;
        }
        AbstractTuner.logTunerSDS.log(10000000, 66050, bl);
        this.sds.sendSDSResumeEvent(GCFContainer.SYSTEM_VIDEO_TUNER.id, bl);
    }

    public void sendStationsChangedEvent() {
        if (this.sds == null) {
            AbstractTuner.logTunerSDS.log(10000, 66051);
            return;
        }
        GCFConst gCFConst = GCFContainer.STATIONS_CHANGED;
        int n = gCFConst.id;
        AbstractTuner.logTunerSDS.log(10000000, 66052, (Object)gCFConst.name, (long)n);
        this.sds.sendSDSEvent(n, GCFContainer.VE_CATEGORY_TUNER.id);
    }

    public void sendEnsemblesChangedEvent() {
        if (this.sds == null) {
            AbstractTuner.logTunerSDS.log(10000, 66053);
            return;
        }
        GCFConst gCFConst = GCFContainer.ENSEMBLES_CHANGED;
        int n = gCFConst.id;
        AbstractTuner.logTunerSDS.log(10000000, 66054, (Object)gCFConst.name, (long)n);
        this.sds.sendSDSEvent(n, GCFContainer.VE_CATEGORY_TUNER.id);
    }

    public void silentAbort() {
        if (!this.sdsSessionActive || this.ignoreSilentAbort) {
            return;
        }
        this.sdsSessionActive = false;
        AbstractTuner.logTunerSDS.log(10000000, 66055);
        if (this.sds == null) {
            AbstractTuner.logTunerSDS.log(10000, 66056);
            return;
        }
        this.sds.abortSDSSession(true);
    }

    public void setIgnoreSilentAbort(boolean bl) {
        this.ignoreSilentAbort = bl;
    }
}

