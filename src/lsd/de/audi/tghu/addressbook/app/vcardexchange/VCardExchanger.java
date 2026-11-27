// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.addressbook.app.vcardexchange;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.addressbook.ADBDataSet;
import de.audi.tghu.addressbook.app.common.ViewWindowRequestInfo;
import org.dsi.ifc.base.DSIListener;
import de.audi.atip.interapp.BTHMIAppService;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import java.util.LinkedList;
import org.dsi.ifc.vcardexchange.DSIVCardExchange;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.common.ADBListDSIGateway;
import org.dsi.ifc.vcardexchange.DSIVCardExchangeListener;

public class VCardExchanger implements DSIVCardExchangeListener, ADBListDSIGateway
{
    private static LogChannel log;
    private AddressBookModelBank modelBank;
    private DSIVCardExchange dsiVCardExchange;
    public static final int DEFAULT_VIEW_WINDOW_SIZE = 20;
    public static final int DEFAULT_SPELLER_PREVIEW_LIST_SIZE = 4;
    protected LinkedList viewWindowRequestQueue;
    private ImportListHandler importListHandler;
    private ExportListHandler exportListHandler;
    private int currentImportLocation;
    private boolean importMode;
    private ChoiceModelApp waitSyncListChoice;
    private MatchspellerModelApp matchspellerModel;
    private ListModelApp spellerPreviewList;
    private int exportFormat;
    private BTHMIAppService btService;
    
    public VCardExchanger(final LogChannel log, final AddressBookModelBank modelBank) {
        this.viewWindowRequestQueue = new LinkedList();
        this.importMode = true;
        VCardExchanger.log = log;
        this.modelBank = modelBank;
        new ViewListener(this);
        modelBank.adrImportSpellerPreviewList.setMaxColumns(2);
        modelBank.adrExportSpellerPreviewList.setMaxColumns(3);
        this.importListHandler = new ImportListHandler(modelBank.adrImportSlidingList, this, log, modelBank);
        this.exportListHandler = new ExportListHandler(modelBank.adrExportListSlidingList, this, log, modelBank);
        modelBank.adrImportMainDeviceBluetoothButton.setStatus(0);
        modelBank.adrImportMainDeviceSDLeftButton.setStatus(0);
        modelBank.adrImportMainDeviceSDRightButton.setStatus(0);
        modelBank.adrImportMainDeviceUSBButton.setStatus(0);
        modelBank.adrExportDeviceBluetoothButton.setStatus(0);
        modelBank.adrExportDeviceSDLeftButton.setStatus(0);
        modelBank.adrExportDeviceSDRightButton.setStatus(0);
        modelBank.adrExportDeviceUSBButton.setStatus(0);
    }
    
    public void setDSIVCardExchange(final DSIVCardExchange dsiVCardExchange) {
        VCardExchanger.log.log(10000000, 459050, dsiVCardExchange);
        this.dsiVCardExchange = dsiVCardExchange;
        if (dsiVCardExchange == null) {
            return;
        }
        try {
            dsiVCardExchange.setNotification(new short[] { 5, 7, 1, 2, 3, 8 }, this);
        }
        catch (final Exception ex) {
            handleDSIException(ex, "Exception setting notification handler.");
        }
        VCardExchanger.log.log(10000000, 458836);
    }
    
    protected DSIVCardExchange getDSIvCardExchange() throws Exception {
        if (this.dsiVCardExchange != null) {
            return this.dsiVCardExchange;
        }
        VCardExchanger.log.log(100000, 459051);
        throw new Exception("VCardExchanger#getDSIvCardExchange(): vCardExchange DSI implementation not available!");
    }
    
    public void setBTService(final BTHMIAppService btService) {
        VCardExchanger.log.log(10000000, 459052, btService);
        this.btService = btService;
        this.modelBank.adrImportMainDeviceBluetoothButton.setStatus((btService != null) ? 1 : 0);
        this.modelBank.adrExportDeviceBluetoothButton.setStatus((btService != null) ? 1 : 0);
    }
    
    public LogChannel getLog() {
        return VCardExchanger.log;
    }
    
    public AddressBookModelBank getModelBank() {
        return this.modelBank;
    }
    
    public ImportListHandler getImportListHandler() {
        return this.importListHandler;
    }
    
    public ExportListHandler getExportListHandler() {
        return this.exportListHandler;
    }
    
    public void setCurrentImportLocation(final int currentImportLocation) {
        this.currentImportLocation = currentImportLocation;
    }
    
    public int getCurrentImportLocation() {
        return this.currentImportLocation;
    }
    
    public void setImportMode(final boolean importMode) {
        this.importMode = importMode;
        this.waitSyncListChoice = (importMode ? this.modelBank.adrImportListSyncChoice : this.modelBank.adrExportListSyncChoice);
        this.matchspellerModel = (importMode ? this.modelBank.adrImportSpellerMatchspeller : this.modelBank.adrExportSpellerMatchspeller);
        this.spellerPreviewList = (importMode ? this.modelBank.adrImportSpellerPreviewList : this.modelBank.adrExportSpellerPreviewList);
    }
    
    public void setExportFormat(final int exportFormat) {
        this.exportFormat = exportFormat;
    }
    
    public void connectBTDevice() {
        VCardExchanger.log.log(10000000, 459053, this.btService);
        if (this.btService != null) {
            this.btService.connectDeviceForADBExport();
        }
        else {
            VCardExchanger.log.log(10000, 459054);
        }
    }
    
    public void btDeviceConnected(final String s, final String text) {
        this.modelBank.adrBtDeviceNameLabel.setText(text);
        this.triggerExportVCards(6, s);
    }
    
    public void cancelImport() {
        this.modelBank.adrImportCancelChoice.setValue((this.modelBank.adrImportCancelChoice.getValue() == 0) ? 1 : 0);
    }
    
    public void triggerStartView(final int n) {
        VCardExchanger.log.log(10000000, 459055, n);
        this.waitSyncListChoice.setStatus(0);
        this.matchspellerModel.setStatus(0);
        if (this.importMode) {
            this.importListHandler.clearSelection();
        }
        try {
            synchronized (this) {
                this.viewWindowRequestQueue.addLast(new ViewWindowRequestInfo(-1, 20, -1L, n));
                this.getDSIvCardExchange().startView(n, 20L);
            }
        }
        catch (final Exception ex) {
            handleDSIException(ex, "VCardExchanger#triggerStartView(): Exception starting view.");
        }
    }
    
    public void triggerViewWindow(final long n, final int n2) {
        VCardExchanger.log.log(10000000, 459056, n, n2);
        this.waitSyncListChoice.setStatus(0);
        this.matchspellerModel.setStatus(0);
        try {
            synchronized (this) {
                this.viewWindowRequestQueue.addLast(new ViewWindowRequestInfo(n2, 20, n, -1));
                this.getDSIvCardExchange().viewWindow(n, n2);
            }
        }
        catch (final Exception ex) {
            handleDSIException(ex, "VCardExchanger#triggerViewWindow(): Exception requesting view window.");
        }
    }
    
    public void triggerImportVCards() {
        VCardExchanger.log.log(10000000, 459057);
        final int listMode = this.importListHandler.getListMode();
        final long[] selectedEntries = this.importListHandler.getSelectedEntries();
        this.modelBank.adrImportWaitProgressLabel.setText("");
        this.modelBank.adrImportWaitProgressLabel.setStatus(0);
        try {
            this.getDSIvCardExchange().importVCard(this.currentImportLocation, listMode, selectedEntries);
        }
        catch (final Exception ex) {
            handleDSIException(ex, "VCardExchanger#triggerImportVCards(): Exception importing vCards.");
        }
    }
    
    public void triggerExportVCards(final int n, final String s) {
        VCardExchanger.log.log(10000000, 459058, s, n);
        final int listMode = this.exportListHandler.getListMode();
        final long[] selectedEntries = this.exportListHandler.getSelectedEntries();
        if (n == 6) {
            this.modelBank.adrBtExportProgressLabel.setText("");
            this.modelBank.adrBtExportProgressLabel.setStatus(0);
        }
        else {
            this.modelBank.adrExportFileWaitProgressLabel.setText("");
            this.modelBank.adrExportFileWaitProgressLabel.setStatus(0);
            this.modelBank.redExportLockedChoice.setValue(1);
        }
        try {
            this.getDSIvCardExchange().exportVCard(n, s, this.exportFormat, listMode, selectedEntries);
        }
        catch (final Exception ex) {
            handleDSIException(ex, "VCardExchanger#triggerExportVCards(): Exception exporting vCards.");
        }
    }
    
    public void triggerStartSpeller(final int n) {
        VCardExchanger.log.log(10000000, 459059, n);
        this.matchspellerModel.clear();
        this.matchspellerModel.setStatus(0);
        try {
            this.getDSIvCardExchange().startSpeller(n, 4L);
        }
        catch (final Exception ex) {
            handleDSIException(ex, "VCardExchanger#triggerStartSpeller(): Exception starting speller.");
        }
    }
    
    public void triggerSpellerRemoveChar() {
        VCardExchanger.log.log(10000000, 459060);
        this.matchspellerModel.setStatus(0);
        try {
            this.getDSIvCardExchange().spellerRemoveChar();
        }
        catch (final Exception ex) {
            handleDSIException(ex, "VCardExchanger#triggerSpellerRemoveChar(): Exception removing speller character.");
        }
    }
    
    public void triggerSpellerAddChars(final String s) {
        VCardExchanger.log.log(10000000, 459061, s);
        this.matchspellerModel.setStatus(0);
        try {
            this.getDSIvCardExchange().spellerAddChars(s);
        }
        catch (final Exception ex) {
            handleDSIException(ex, "VCardExchanger#triggerSpellerAddChars(): Exception adding speller characters.");
        }
    }
    
    public void viewResult(final int n, final ADBDataSet[] array) {
        VCardExchanger.log.log(10000000, 459062, array, array.length, n);
        synchronized (this) {
            if (this.viewWindowRequestQueue.isEmpty()) {
                VCardExchanger.log.log(100000, 459063);
            }
            else {
                SelectableListHandler selectableListHandler = this.exportListHandler;
                if (this.importMode) {
                    selectableListHandler = this.importListHandler;
                }
                selectableListHandler.updateAddressList(array, (ViewWindowRequestInfo)this.viewWindowRequestQueue.removeFirst());
            }
        }
        this.waitSyncListChoice.setStatus(1);
        this.matchspellerModel.setStatus(1);
    }
    
    public void importVCardResult(final int n, final long n2, final long n3, final int n4) {
        VCardExchanger.log.log(10000000, 459064, n2, n3, n4);
        this.modelBank.adrImportReportContactsImportedLabel.setText(Long.toString(n2));
        this.modelBank.adrImportReportContactsNotImportedLabel.setText(Long.toString(n3));
        int value = 3;
        if ((n4 & 0x1) > 0) {
            value = 0;
        }
        else if ((n4 & 0x8) > 0) {
            value = 1;
        }
        else if ((n4 & 0x20) > 0) {
            value = 2;
        }
        else if ((n4 & 0x40) > 0) {
            value = 4;
        }
        else if ((n4 & 0x0) > 0) {
            value = 3;
        }
        this.modelBank.adrImportReportErrorChoice.setValue(value);
        this.modelBank.adrImportWaitProgressLabel.setStatus(1);
    }
    
    public void exportVCardResult(final int n, final long n2, final long n3, final int n4) {
        VCardExchanger.log.log(10000000, 459065, n2, n3, n4);
        this.modelBank.adrExportFileReportContactsImportedLabel.setText(Long.toString(n2));
        this.modelBank.adrExportFileReportContactsNotImportedLabel.setText(Long.toString(n3));
        this.modelBank.adrBtDeviceNoExportedLabel.setText(Long.toString(n2));
        this.modelBank.adrBtDeviceNoNotExportedLabel.setText(Long.toString(n3));
        int n5 = 0;
        switch (n4) {
            case 1: {
                n5 = 0;
                break;
            }
            case 8: {
                n5 = 1;
                break;
            }
            case 0: {
                n5 = 2;
                break;
            }
            default: {
                VCardExchanger.log.log(100000, 459066, n4);
                break;
            }
        }
        this.modelBank.adrExportFileReportErrorChoice.setValue(n5);
        this.modelBank.adrBtDeviceErrorChoice.setValue(n5);
        this.modelBank.adrExportFileWaitProgressLabel.setStatus(1);
        this.modelBank.adrBtExportProgressLabel.setStatus(1);
        this.modelBank.redExportLockedChoice.setValue(0);
    }
    
    public void updateImportProgress(final long n, final int n2) {
        VCardExchanger.log.log(10000000, 459067, n, n2);
        if (n2 == 1) {
            this.modelBank.adrImportWaitProgressLabel.setText("Import Progress: " + n);
        }
    }
    
    public void updateExportProgress(final long n, final int n2) {
        VCardExchanger.log.log(10000000, 459068, n, n2);
        if (n2 == 1) {
            this.modelBank.adrExportFileWaitProgressLabel.setText("Export Progress: " + n);
        }
    }
    
    public void updateScanProgress(final long n, final int n2) {
        VCardExchanger.log.log(10000000, 459069, n, n2);
    }
    
    public void updateSdCardLeftInserted(final int n, final int n2) {
        final boolean n3 = n != 0;
        VCardExchanger.log.log(10000000, 459070, n3, n2);
        if (n2 == 1) {
            this.modelBank.adrImportMainDeviceSDLeftButton.setStatus(n3 ? 1 : 0);
            this.modelBank.adrExportDeviceSDLeftButton.setStatus(n3 ? 1 : 0);
            if (this.importMode && this.currentImportLocation == 8 && !n3) {
                this.cancelImport();
            }
        }
    }
    
    public void updateSdCardRightInserted(final int n, final int n2) {
        final boolean n3 = n != 0;
        VCardExchanger.log.log(10000000, 459071, n3, n2);
        if (n2 == 1) {
            this.modelBank.adrImportMainDeviceSDRightButton.setStatus(n3 ? 1 : 0);
            this.modelBank.adrExportDeviceSDRightButton.setStatus(n3 ? 1 : 0);
            if (this.importMode && this.currentImportLocation == 9 && !n3) {
                this.cancelImport();
            }
        }
    }
    
    public void updateUsbStickInserted(final int n, final int n2) {
        final boolean n3 = n != 0;
        VCardExchanger.log.log(10000000, 459072, n3, n2);
        if (n2 == 1) {
            this.modelBank.adrImportMainDeviceUSBButton.setStatus(n3 ? 1 : 0);
            this.modelBank.adrExportDeviceUSBButton.setStatus(n3 ? 1 : 0);
            if (this.importMode && this.currentImportLocation == 7 && !n3) {
                this.cancelImport();
            }
        }
    }
    
    public void spellerResult(final int n, final ADBDataSet[] array, final long n2, final String s, final String s2, final boolean b) {
        VCardExchanger.log.log(10000000, 459073, array, "" + array.length, s);
        VCardExchanger.log.log(10000000, 459074, n2, n);
        this.updateMatchspellerModels(array, n2, s, s2, b);
        this.matchspellerModel.setStatus(1);
    }
    
    public void updateObjectPushInProgress(final boolean b, final int n) {
    }
    
    public void invalidData(final int n) {
        VCardExchanger.log.log(10000000, 459075, n);
    }
    
    public void updateViewSize(final int n, final int n2) {
        VCardExchanger.log.log(10000000, 459076, n, n2);
        if (n2 == 1) {
            this.importListHandler.setViewSize(n);
            this.exportListHandler.setViewSize(n);
        }
    }
    
    public void setSortOrderResult(final int n) {
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        VCardExchanger.log.log(10000, 459077, s, n, n2);
    }
    
    public void setListEmpty(final boolean value) {
        this.modelBank.adrImportListEmptyChoice.setValue(value ? 1 : 0);
    }
    
    public void setLastEntryFocused(final long n) {
    }
    
    public void triggerGetAddressEntry(final long n) {
    }
    
    public static void handleDSIException(final Exception ex, final String s) {
        int n = 10000;
        if (ex instanceof DSIFatalException) {
            n = 1000;
        }
        VCardExchanger.log.log(n, s, ex);
    }
    
    private void updateMatchspellerModels(final ADBDataSet[] array, final long n, final String validChars, final String text, final boolean fullMatch) {
        this.matchspellerModel.setText(text);
        this.matchspellerModel.setValidChars(validChars);
        this.matchspellerModel.setMatchCount((int)n, 0);
        this.matchspellerModel.setFullMatch(fullMatch);
        this.spellerPreviewList.beginTransaction();
        this.spellerPreviewList.clear();
        for (int i = 0; i < array.length; ++i) {
            if (this.importMode) {
                this.spellerPreviewList.addRow(new ListCell[] { new TextListCell(array[i].generalDescription), new LongListCell(array[i].entryID) });
            }
            else {
                this.spellerPreviewList.addRow(new ListCell[] { new IntegerListCell(ADBUtils.getEntryTypeChoiceModelValue((int)array[i].entryType)), new TextListCell(array[i].generalDescription), new LongListCell(array[i].entryID) });
            }
        }
        this.spellerPreviewList.endTransaction();
    }
}
