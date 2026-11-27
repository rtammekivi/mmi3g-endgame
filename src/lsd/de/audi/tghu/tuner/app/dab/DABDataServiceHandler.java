/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.dab;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.dab.DABBrowserHandler;
import de.audi.tghu.tuner.app.dab.DABTuner;
import org.dsi.ifc.dabtuner.DataServiceInfo;

public class DABDataServiceHandler
extends AbstractListHandler {
    public static final int MAX_COLS_DAB_DATA_SERVICE_LIST = 4;
    public static final int MAX_ROWS_DAB_DATA_SERVICE_LIST = 50;
    public static final int INDEX_INFO_LABEL = 0;
    public static final int INDEX_INFO_TYPE = 1;
    public static final int INDEX_INFO_URL = 2;
    public static final int INDEX_INFO_OBJECT = 3;
    private static final LogChannel logChannel = Utilities.getLogChannel("App.Tuner.DAB.Data");
    private boolean firstSelect = false;
    private DataServiceInfo activeDataService = new DataServiceInfo();
    private String lastURL = null;
    private int lastEnsID = -1;
    private short lastEnsECC = (short)-1;
    private long lastSID = -1L;
    private int lastSCIDI = -1;
    private int dslIndex = -1;
    private boolean waitForDataService = false;

    DABDataServiceHandler() {
        AbstractTuner.getModelPool().funcDABInfoServiceList.setMaxRows(50);
        AbstractTuner.getModelPool().funcDABInfoServiceList.setMaxColumns(4);
    }

    public void blockList() {
    }

    public boolean isListBlocked() {
        return false;
    }

    public void unblockList() {
    }

    void itemSelectedOnInfoList(int n) {
        logChannel.log(10000000, 65841);
        ListCell[] listCellArray = new ListCell[4];
        AbstractTuner.getModelPool().funcDABInfoServiceList.getRow(n, listCellArray);
        DataServiceInfo dataServiceInfo = (DataServiceInfo)((ObjectListCell)listCellArray[3]).value;
        if (dataServiceInfo != null) {
            logChannel.log(10000000, 65842, (Object)dataServiceInfo.toString());
        }
        switch (dataServiceInfo.Type) {
            case 3: {
                logChannel.log(10000000, 65843);
                AbstractTuner.getModelPool().tunFuncDABInfoBWSScreenContextChoice.setValue(1);
                DABBrowserHandler.getInstance().setActiveContext(2);
                if (dataServiceInfo.SID != this.activeDataService.SID) {
                    DABBrowserHandler.getInstance().deleteHistory();
                }
                break;
            }
            case 2: {
                logChannel.log(10000000, 65844);
                AbstractTuner.getModelPool().tunFuncDABInfoBWSScreenContextChoice.setValue(0);
                DABBrowserHandler.getInstance().setActiveContext(1);
                DABBrowserHandler.getInstance().deleteHistory();
                break;
            }
            default: {
                logChannel.log(10000000, 65845);
                return;
            }
        }
        this.activeDataService = dataServiceInfo;
        if (dataServiceInfo.URL != null && !dataServiceInfo.URL.trim().equals("")) {
            DABTuner.getInstance().selectDataService(dataServiceInfo.SID, dataServiceInfo.EnsID, dataServiceInfo.EnsECC, dataServiceInfo.SCIDI);
            String string = dataServiceInfo.URL;
            logChannel.log(10000000, 65846, (Object)string);
            DABBrowserHandler.getInstance().loadURL(string);
            AbstractTuner.getModelPool().urlLabel.setText(string);
            AbstractTuner.getModelPool().tunFuncDABInfoBWSContentAvailableChoice.setValue(1);
            AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setValue(1);
            AbstractTuner.getModelPool().tunFuncDABInfoBWSContentAvailableChoice.setStatus(1);
            AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setStatus(1);
            AbstractTuner.getModelPool().funcDABInfoServiceList.fireEvent(0);
        } else {
            logChannel.log(10000000, 65847);
            DABTuner.getInstance().selectDataService(dataServiceInfo.SID, dataServiceInfo.EnsID, dataServiceInfo.EnsECC, dataServiceInfo.SCIDI);
            AbstractTuner.getModelPool().tunFuncDABInfoBWSContentAvailableChoice.setValue(1);
            AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setValue(1);
            AbstractTuner.getModelPool().tunFuncDABInfoBWSContentAvailableChoice.setStatus(0);
            AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setStatus(0);
            AbstractTuner.getModelPool().funcDABInfoServiceList.fireEvent(0);
            this.waitForDataService = true;
        }
    }

    void selectDataServiceStatus(int n) {
    }

    private void loadUrl(String string) {
        DABBrowserHandler.getInstance().loadURL(string);
        this.lastURL = string;
        this.firstSelect = false;
        AbstractTuner.getModelPool().urlLabel.setText(string);
        AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setValue(1);
        AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setStatus(1);
        AbstractTuner.getModelPool().funcDABInfoServiceList.fireEvent(0);
    }

    void setDataServiceList(DataServiceInfo[] dataServiceInfoArray) {
        int n;
        if (dataServiceInfoArray.length == 0) {
            AbstractTuner.getModelPool().funcDABInfoServiceList.setStatus(0);
            this.firstSelect = true;
            this.dslIndex = -1;
            return;
        }
        AbstractTuner.getModelPool().funcDABInfoListProgressChoice.setStatus(1);
        logChannel.log(10000000, 65848, (long)dataServiceInfoArray.length);
        for (n = 0; n < dataServiceInfoArray.length; ++n) {
            AbstractTuner.logTunerDd.log(100000000, 65764, (Object)dataServiceInfoArray[n]);
        }
        if (AbstractTuner.getModelPool().tunerEnableSOP2FeaturesChoice.getValue() == 1) {
            AbstractTuner.getModelPool().funcDABInfoServiceList.beginTransaction();
            AbstractTuner.getModelPool().funcDABInfoServiceList.clear();
            for (n = 0; n < dataServiceInfoArray.length; ++n) {
                ListCell[] listCellArray = new ListCell[4];
                if (dataServiceInfoArray[n].Type == 3) {
                    listCellArray[1] = new IntegerListCell(0);
                } else if (dataServiceInfoArray[n].Type == 2) {
                    listCellArray[1] = new IntegerListCell(1);
                } else {
                    continue;
                }
                listCellArray[0] = new TextListCell(dataServiceInfoArray[n].ComponentShortName);
                listCellArray[2] = new TextListCell(dataServiceInfoArray[n].URL);
                listCellArray[3] = new ObjectListCell(dataServiceInfoArray[n]);
                AbstractTuner.getModelPool().funcDABInfoServiceList.addRow(listCellArray);
                if (this.waitForDataService) {
                    if (this.activeDataService.SID == dataServiceInfoArray[n].SID) {
                        this.activeDataService = dataServiceInfoArray[n];
                        if (!dataServiceInfoArray[n].URL.trim().equals("")) {
                            logChannel.log(10000000, 65849);
                            DABBrowserHandler.getInstance().loadURL(this.activeDataService.URL);
                            AbstractTuner.getModelPool().urlLabel.setText(this.activeDataService.URL);
                            if (dataServiceInfoArray[n].Type == 3) {
                                DABBrowserHandler.getInstance().setActiveContext(2);
                            } else if (dataServiceInfoArray[n].Type == 2) {
                                DABBrowserHandler.getInstance().setActiveContext(1);
                            }
                            this.waitForDataService = false;
                        } else {
                            AbstractTuner.getModelPool().funcDABInfoListProgressChoice.setStatus(0);
                            logChannel.log(10000000, 65850, (Object)dataServiceInfoArray[n].URL);
                        }
                    }
                } else if (this.activeDataService.SCIDI == dataServiceInfoArray[n].SCIDI && this.activeDataService.SID == dataServiceInfoArray[n].SID && this.activeDataService.EnsID == dataServiceInfoArray[n].EnsID && dataServiceInfoArray[n].Type == 2 && dataServiceInfoArray[n].URL != null && !dataServiceInfoArray[n].URL.trim().equals("")) {
                    logChannel.log(10000000, 65851);
                    DABBrowserHandler.getInstance().reloadURL();
                }
            }
            AbstractTuner.getModelPool().funcDABInfoServiceList.endTransaction();
        } else {
            DABBrowserHandler.getInstance().setActiveContext(1);
            if (this.lastEnsID != DABTuner.getActiveService().EnsID || this.lastEnsECC != DABTuner.getActiveService().EnsECC || this.lastSID != DABTuner.getActiveService().SID || this.lastSCIDI != DABTuner.getActiveComponent().SCIDI) {
                this.lastEnsID = DABTuner.getActiveService().EnsID;
                this.lastEnsECC = DABTuner.getActiveService().EnsECC;
                this.lastSID = DABTuner.getActiveService().SID;
                this.lastSCIDI = DABTuner.getActiveComponent().SCIDI;
                this.dslIndex = -1;
            }
            if (dataServiceInfoArray[0].EnsID != this.lastEnsID || dataServiceInfoArray[0].EnsECC != this.lastEnsECC || dataServiceInfoArray[0].SID != this.lastSID) {
                logChannel.log(100000, "dataServiceList doesn't belong to active service");
                return;
            }
            if (this.lastSCIDI > 0 && dataServiceInfoArray[0].SCIDI != this.lastSCIDI) {
                logChannel.log(100000, "dataServiceList doesn't belong to active secondary service");
                return;
            }
            if (this.dslIndex == -1) {
                for (n = 0; n < dataServiceInfoArray.length; ++n) {
                    if (dataServiceInfoArray[n].URL != null && dataServiceInfoArray[n].URL.trim().length() != 0) {
                        this.dslIndex = n;
                        break;
                    }
                }
            }
            AbstractTuner.getModelPool().tunFuncDABInfoBWSScreenContextChoice.setValue(0);
            if (this.dslIndex == -1) {
                AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setStatus(0);
                AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setValue(1);
                AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setStatus(0);
                logChannel.log(10000000, 65844);
                DABBrowserHandler.getInstance().setActiveContext(1);
                this.firstSelect = true;
            } else if (this.firstSelect) {
                logChannel.log(10000000, 65852);
                this.loadUrl(dataServiceInfoArray[this.dslIndex].URL);
            } else if (this.lastURL == null) {
                logChannel.log(10000000, 65853);
                this.loadUrl(dataServiceInfoArray[this.dslIndex].URL);
            } else if (this.lastURL.equals(dataServiceInfoArray[this.dslIndex].URL)) {
                logChannel.log(10000000, 65854, (Object)this.lastURL);
                DABBrowserHandler.getInstance().reloadURL();
            } else {
                logChannel.log(10000000, 65855, (Object)this.lastURL, (Object)dataServiceInfoArray[0].URL);
                this.loadUrl(dataServiceInfoArray[this.dslIndex].URL);
            }
        }
        AbstractTuner.getModelPool().funcDABInfoServiceList.setStatus(1);
    }
}

