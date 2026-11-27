/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.transfer;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.AbstractMediaSource;
import de.audi.tghu.media.app.MediaSlot;
import de.audi.tghu.media.app.VMOptions;
import de.audi.tghu.media.app.transfer.TransferController;
import de.audi.tghu.media.app.transfer.TransferListRow;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import org.dsi.ifc.mediarecorder.DeviceInfo;
import org.dsi.ifc.mediarecorder.MediaInfo;

class SourceList {
    private static final int REC_SET_SLOT_STATE = 0;
    private static final int REC_SET_MEDIA_TYPE = 1;
    private static final int REC_SET_MEDIA_NAME = 2;
    private static final int SOURCE_LIST_COLUMNS = 13;
    private static final int COL_RECORD_SET = 0;
    private static final int COL_ENABLED = 1;
    private static final int COL_SOURCE_TAG = 2;
    private static final int COL_SLOT_STATE = 3;
    private static final int COL_SOURCE_ICON = 4;
    private static final int COL_SOURCE_NAME = 5;
    private static final int COL_DEVICE_ID = 6;
    private static final int COL_MEDIA_ID = 7;
    private static final int COL_MEDIA_TYPE = 8;
    private static final int COL_SOURCE_TYPE = 9;
    private static final int COL_SCAN_COMPLETED = 10;
    private static final int COL_SLOT_NO = 11;
    private static final int COL_SCAN_ALL_COMPLETED = 12;
    private final TransferController transCtrl;
    private final ModelListener modelListener = new ModelListener();
    private List devDataList = new ArrayList();
    private long activeSrcDeviceID = 0L;
    private long activeSrcMediaID = 0L;
    private boolean activeSrcScanCompleted = false;
    private boolean activeSrcScanAllCompleted = false;

    public SourceList(TransferController transferController) {
        this.transCtrl = transferController;
        this.initModels();
    }

    private void initModels() {
        this.transCtrl.modelBank.transferMediaTitleLabel.setText("");
        this.transCtrl.modelBank.importSourceList.setListListener(this.modelListener);
        this.transCtrl.modelBank.importSourceList.setMaxColumns(13);
        this.transCtrl.modelBank.deleteSourceList.setListListener(this.modelListener);
        this.transCtrl.modelBank.deleteSourceList.setMaxColumns(13);
        this.transCtrl.modelBank.deleteScanPassAllCompleteChoice.setValue(0);
    }

    void setActiveSource(long l, long l2) {
        String string;
        this.activeSrcDeviceID = l;
        this.activeSrcMediaID = l2;
        string = null;
        String string2 = null;
        int n2 = -1;
        int n3 = 0;
        boolean bl = false;
        ListCell[] listCellArray = new ListCell[13];
        int n4 = this.transCtrl.modelBank.importSourceList.getLength();
        int n;
        long l4;
        long l3;
        for (n = 0; n < n4; ++n) {
            this.transCtrl.modelBank.importSourceList.getRow(n, listCellArray);
            l4 = ((LongListCell)listCellArray[6]).getValue();
            l3 = ((LongListCell)listCellArray[7]).getValue();
            if (!(l != l4 || l2 != l3)) {
                string = ((TextListCell)listCellArray[2]).getText();
                string2 = ((TextListCell)listCellArray[5]).getText();
                n2 = ((IntegerListCell)listCellArray[9]).getValue();
                n3 = ((IntegerListCell)listCellArray[8]).getValue();
                this.activeSrcScanCompleted = ((IntegerListCell)listCellArray[10]).getValue() == 1;
                this.activeSrcScanAllCompleted = ((IntegerListCell)listCellArray[12]).getValue() == 1;
                bl = true;
                break;
            }
        }
        if (!bl) {
            n4 = this.transCtrl.modelBank.deleteSourceList.getLength();
            for (n = 0; n < n4; ++n) {
                this.transCtrl.modelBank.deleteSourceList.getRow(n, listCellArray);
                l4 = ((LongListCell)listCellArray[6]).getValue();
                l3 = ((LongListCell)listCellArray[7]).getValue();
                if (!(l != l4 || l2 != l3)) {
                    string = ((TextListCell)listCellArray[2]).getText();
                    string2 = ((TextListCell)listCellArray[5]).getText();
                    n2 = ((IntegerListCell)listCellArray[9]).getValue();
                    n3 = ((IntegerListCell)listCellArray[8]).getValue();
                    bl = true;
                    break;
                }
            }
        }
        TransferListRow.setTransferSource(n2, n3);
        if (string == null) {
            string = "ukn";
        }
        if (n2 == 6) {
            string2 = ATIPServices.getHMIService().getText(7020);
        } else if (string2 == null || string2.length() == 0) {
            string2 = string;
        }
        if (n3 == 1 || n3 == 5) {
            this.transCtrl.transList.setImportingFiles(false);
        } else {
            this.transCtrl.transList.setImportingFiles(true);
        }
        this.transCtrl.modelBank.transferMediaTitleLabel.setText(string2);
    }

    public boolean isActiveSrcScanCompleted() {
        return this.activeSrcScanCompleted || !VMOptions.isImportScanScreenEnabled();
    }

    public boolean isActiveSrcScanAllCompleted() {
        return this.activeSrcScanAllCompleted || !VMOptions.isImportScanScreenEnabled();
    }

    void updateDevices(DeviceInfo[] deviceInfoArray) {
        java.util.List arrayList = new ArrayList(deviceInfoArray.length);
        for (int i = 0; i < deviceInfoArray.length; ++i) {
            arrayList.add(new DeviceData(deviceInfoArray[i]));
        }
        Collections.sort(arrayList);
        this.devDataList = arrayList;
    }

    void updateMedias(MediaInfo[] mediaInfoArray) {
        ListModelApp listModelApp = this.transCtrl.modelBank.importSourceList;
        ListModelApp listModelApp2 = this.transCtrl.modelBank.deleteSourceList;
        listModelApp.beginTransaction();
        listModelApp2.beginTransaction();
        listModelApp.clear();
        listModelApp2.clear();
        int n = this.devDataList.size();
        if (n == 0) {
            this.transCtrl.logger.dsi.log(10000, 132011);
        }
        int n2 = -1;
        int n3 = 0;
        boolean bl = true;
        boolean bl2 = false;
        for (int i = 0; i < n; ++i) {
            DeviceData deviceData = (DeviceData)this.devDataList.get(i);
            if (n2 != deviceData.getSource()) {
                n2 = deviceData.getSource();
                n3 = 0;
            }
            block20: for (int j = 0; j < mediaInfoArray.length; ++j) {
                if (mediaInfoArray[j].getDeviceID() == deviceData.getDeviceID()) {
                    ++n3;
                    int n4 = mediaInfoArray[j].getFlags();
                    boolean bl3 = (n4 & 0x200) == 512;
                    boolean bl4 = (n4 & 0x400) == 1024;
                    boolean bl5 = (n4 & 1) == 1;
                    boolean bl6 = (n4 & 0x800) == 2048;
                    boolean bl7 = (n4 & 0x1000) == 4096;
                    boolean bl8 = (n4 & 0x2000) == 8192;
                    boolean bl9 = (n4 & 4) == 4;
                    boolean bl10 = (n4 & 8) == 8;
                    boolean bl11 = true;
                    boolean bl12 = true;
                    String string = deviceData.supportsMultipleMedias() ? deviceData.getTag() + n3 : deviceData.getTag();
                    int n5 = 2;
                    int n6 = 0;
                    String string2 = mediaInfoArray[j].getName();
                    long l2 = mediaInfoArray[j].getDeviceID();
                    long l3 = mediaInfoArray[j].getMediaID();
                    if (deviceData.getDeviceID() == this.activeSrcDeviceID && l3 == this.activeSrcMediaID) {
                        bl2 = bl9 && bl5 || bl4;
                        this.activeSrcScanCompleted = bl9;
                        this.activeSrcScanAllCompleted = bl10;
                        bl = false;
                    }
                    switch (mediaInfoArray[j].getMediaType()) {
                        case 8: 
                        case 9: 
                        case 10: 
                        case 11: 
                        case 12: {
                            continue block20;
                        }
                        case 1: {
                            n6 = 1;
                            bl11 &= this.transCtrl.configuration.isRippingEnabled();
                            break;
                        }
                        case 7: {
                            switch (n2) {
                                case 5: {
                                    n6 = 9;
                                    break;
                                }
                                case 10: {
                                    n6 = 10;
                                    break;
                                }
                                case 6: {
                                    n6 = 11;
                                    string2 = null;
                                    break;
                                }
                                default: {
                                    n6 = 12;
                                }
                            }
                            bl11 &= this.transCtrl.configuration.isFileImportEnabled();
                            break;
                        }
                        case 6: {
                            n6 = 2;
                            bl11 &= this.transCtrl.configuration.isFileImportEnabled();
                            break;
                        }
                        case 5: {
                            n6 = 2;
                            bl11 &= this.transCtrl.configuration.isFileImportEnabled();
                            break;
                        }
                        case 2: {
                            n6 = 5;
                            bl11 = false;
                            break;
                        }
                        case 4: {
                            n6 = 3;
                            bl11 = false;
                            break;
                        }
                        case 13: {
                            n6 = 4;
                            bl11 = false;
                            break;
                        }
                        case 3: {
                            n6 = 6;
                            bl11 = false;
                            break;
                        }
                        case 0: 
                        default: {
                            this.transCtrl.logger.dsi.log(10000, 132012, (long)mediaInfoArray[j].getMediaType());
                            continue block20;
                        }
                    }
                    int n7 = AbstractMediaSource.getSourceIcon(n2, n3 - 1, n6);
                    int n8;
                    if (n5 != 2) {
                        n8 = 0;
                    } else if (string2 == null || string2.length() == 0) {
                        n8 = 1;
                    } else {
                        n8 = 2;
                    }
                    bl11 &= n5 == 2 && (!bl5 || !bl9) && !bl6 && !bl7 && !bl4;
                    switch (n2) {
                        case 0: 
                        case 1: 
                        case 2: 
                        case 3: {
                            bl11 &= !bl3;
                            break;
                        }
                        default:
                    }
                    bl12 &= n5 == 2 && !bl3 && !bl5 && !bl6 && !bl8 && !bl4;
                    ListCell[] listCellArray = new ListCell[13];
                    listCellArray[0] = new IntegerListCell(n8);
                    listCellArray[2] = new TextListCell(string);
                    listCellArray[3] = new IntegerListCell(n5);
                    listCellArray[11] = new IntegerListCell(n3 - 1);
                    listCellArray[4] = new IntegerListCell(n7);
                    listCellArray[8] = new IntegerListCell(n6);
                    listCellArray[9] = new IntegerListCell(n2);
                    listCellArray[5] = new TextListCell(string2);
                    listCellArray[6] = new LongListCell(l2);
                    listCellArray[7] = new LongListCell(l3);
                    listCellArray[10] = new IntegerListCell(bl9 ? 1 : 0);
                    listCellArray[12] = new IntegerListCell(bl10 ? 1 : 0);
                    if (n2 == 5 || n2 == 10 || n2 == 0 || n2 == 2) {
                        listCellArray[1] = new IntegerListCell(bl11 ? 1 : 0);
                        this.transCtrl.logger.hmi.log(10000000, 132013, l2, l3);
                        listModelApp.addRow(listCellArray);
                    }
                    if (n2 == 6) {
                        listCellArray[1] = new IntegerListCell(bl12 ? 1 : 0);
                        this.transCtrl.logger.hmi.log(10000000, 132014, l2, l3);
                        listModelApp2.addRow(listCellArray);
                        this.transCtrl.modelBank.transferHddEmptyChoice.setValue(bl5 ? 1 : 0);
                    }
                    if (n2 == 6) {
                        this.transCtrl.dsiHandler.setHDD(l2, l3, bl10);
                    }
                }
            }
        }
        listModelApp.endTransaction();
        listModelApp2.endTransaction();
        if (bl) {
            this.transCtrl.logger.main.log(1000000, 132015);
            this.transCtrl.importSelectionAborted();
            this.transCtrl.logger.sm.log(1000000, 132016);
            ATIPServices.getHMIService().fireSMEvent(0, 20119);
            this.activeSrcDeviceID = 0L;
            this.activeSrcMediaID = 0L;
            this.transCtrl.dsiHandler.activeSourceRemoved();
        }
        if (bl2) {
            this.transCtrl.logger.main.log(1000000, 132017);
            this.transCtrl.importSelectionAborted();
            this.transCtrl.logger.sm.log(1000000, 132016);
            ATIPServices.getHMIService().fireSMEvent(0, 20119);
        }
        long l;
        if ((this.activeSrcScanCompleted && this.transCtrl.getTransferMode() == 1 && this.transCtrl.dsiHandler.isHDDScanPassAllCompleted() && !this.transCtrl.transList.isListRequested() || this.activeSrcScanAllCompleted && this.transCtrl.getTransferMode() == 2 && !this.transCtrl.transList.isListRequested()) && (l = this.transCtrl.transList.getListLength()) > 0L) {
            if (l > 100L) {
                this.transCtrl.dsiHandler.requestTransferList(0L, -1, 0, 50L);
            } else {
                this.transCtrl.dsiHandler.requestTransferList(0L, -1, 0, l);
            }
        }
    }

    private static boolean isEnabled(ListModelApp listModelApp, int n) {
        return ((IntegerListCell)listModelApp.getCell(n, 1)).getValue() == 1;
    }

    static String getSourceTag(ListModelApp listModelApp, int n) {
        return ((TextListCell)listModelApp.getCell(n, 2)).getText();
    }

    private static long getSourceDeviceID(ListModelApp listModelApp, int n) {
        return ((LongListCell)listModelApp.getCell(n, 6)).getValue();
    }

    private static long getSourceMediaID(ListModelApp listModelApp, int n) {
        return ((LongListCell)listModelApp.getCell(n, 7)).getValue();
    }

    private static int getSourceType(ListModelApp listModelApp, int n) {
        return ((IntegerListCell)listModelApp.getCell(n, 9)).getValue();
    }

    private static int getSourceMediaType(ListModelApp listModelApp, int n) {
        return ((IntegerListCell)listModelApp.getCell(n, 8)).getValue();
    }

    private int getSourceContentType(ListModelApp listModelApp, int n) {
        int n2 = SourceList.getSourceMediaType(listModelApp, n);
        int n3 = -1;
        switch (n2) {
            case 1: {
                n3 = 0;
                break;
            }
            case 3: 
            case 4: 
            case 5: 
            case 6: {
                n3 = 4;
                break;
            }
            case 2: 
            case 7: 
            case 9: 
            case 10: 
            case 11: 
            case 12: 
            case 13: {
                n3 = 1;
                break;
            }
            case 8: {
                n3 = 8;
                break;
            }
            case 14: 
            case 15: {
                n3 = 7;
                break;
            }
            default:
        }
        return n3;
    }

    private static String getSourceName(ListModelApp listModelApp, int n) {
        String string = ((TextListCell)listModelApp.getCell(n, 5)).getText();
        if (string == null || string.length() == 0) {
            string = MediaSlot.getMediaTypeName(SourceList.getSourceMediaType(listModelApp, n));
        }
        return string;
    }

    private static boolean isSourceScanCompleted(ListModelApp listModelApp, int n) {
        return ((IntegerListCell)listModelApp.getCell(n, 10)).getValue() == 1 || !VMOptions.isImportScanScreenEnabled();
    }

    private static boolean isSourceScanAllCompleted(ListModelApp listModelApp, int n) {
        return ((IntegerListCell)listModelApp.getCell(n, 12)).getValue() == 1 || !VMOptions.isImportScanScreenEnabled();
    }

    private class ModelListener
    implements ListListener {
        private ModelListener() {
        }

        public void itemFocused(int n, int n2, int n3) {
        }

        public void itemReleased(int n, int n2, int n3) {
        }

        public void itemSelected(int n, int n2, int n3) {
            ((SourceList)SourceList.this).transCtrl.logger.hmi.log(10000000, 132018, (long)n2, (long)n);
            long l;
            long l2;
            int n4;
            int n5;
            int n6;
            boolean bl = false;
            boolean bl2 = false;
            switch (n) {
                case 20118: {
                    if (SourceList.isEnabled(((SourceList)SourceList.this).transCtrl.modelBank.importSourceList, n2)) {
                        l = SourceList.getSourceDeviceID(((SourceList)SourceList.this).transCtrl.modelBank.importSourceList, n2);
                        l2 = SourceList.getSourceMediaID(((SourceList)SourceList.this).transCtrl.modelBank.importSourceList, n2);
                        n4 = SourceList.getSourceType(((SourceList)SourceList.this).transCtrl.modelBank.importSourceList, n2);
                        n5 = SourceList.getSourceMediaType(((SourceList)SourceList.this).transCtrl.modelBank.importSourceList, n2);
                        n6 = SourceList.this.getSourceContentType(SourceList.this.transCtrl.modelBank.importSourceList, n2);
                        bl = SourceList.isSourceScanCompleted(((SourceList)SourceList.this).transCtrl.modelBank.importSourceList, n2);
                        SourceList.this.transCtrl.setTransferMode(1, n5 == 1 || n5 == 5);
                        ((SourceList)SourceList.this).transCtrl.modelBank.transferDynamicList.setStatus(0);
                        ((SourceList)SourceList.this).transCtrl.modelBank.importMediaTitleLabel.setText(SourceList.getSourceName(((SourceList)SourceList.this).transCtrl.modelBank.importSourceList, n2));
                        if (bl && ((SourceList)SourceList.this).transCtrl.dsiHandler.isHDDScanPassAllCompleted()) {
                            ((SourceList)SourceList.this).transCtrl.logger.sm.log(1000000, 132019);
                            ((SourceList)SourceList.this).transCtrl.modelBank.importSourceList.fireEvent(0);
                            if (((SourceList)SourceList.this).transCtrl.dsiHandler.isSourceActive(l, l2)) {
                                ((SourceList)SourceList.this).transCtrl.logger.main.log(1000000, 132020);
                                ((SourceList)SourceList.this).transCtrl.dsiHandler.changeToRootFolder();
                            } else {
                                ((SourceList)SourceList.this).transCtrl.dsiHandler.setEntryListFilters(n4, n6);
                                if (((SourceList)SourceList.this).transCtrl.dsiHandler.setSource(l, l2)) {
                                    SourceList.this.activeSrcDeviceID = l;
                                    SourceList.this.activeSrcMediaID = l2;
                                    SourceList.this.activeSrcScanCompleted = bl;
                                }
                            }
                        } else {
                            ((SourceList)SourceList.this).transCtrl.logger.sm.log(1000000, 132021);
                            ATIPServices.getHMIService().fireSMEvent(0, 20138);
                            ((SourceList)SourceList.this).transCtrl.dsiHandler.setEntryListFilters(n4, n6);
                            if (((SourceList)SourceList.this).transCtrl.dsiHandler.isSourceActive(l, l2)) {
                                ((SourceList)SourceList.this).transCtrl.logger.main.log(1000000, 132020);
                                ((SourceList)SourceList.this).transCtrl.dsiHandler.changeToRootFolder();
                                SourceList.this.activeSrcScanCompleted = bl;
                            } else {
                                ((SourceList)SourceList.this).transCtrl.dsiHandler.setEntryListFilters(n4, n6);
                                if (((SourceList)SourceList.this).transCtrl.dsiHandler.setSource(l, l2)) {
                                    SourceList.this.activeSrcDeviceID = l;
                                    SourceList.this.activeSrcMediaID = l2;
                                    SourceList.this.activeSrcScanCompleted = bl;
                                }
                            }
                        }
                        SourceList.this.transCtrl.importSelectionStarted();
                    }
                    break;
                }
                case 20048: {
                    if (SourceList.isEnabled((ListModelApp)((Object)((SourceList)SourceList.this).transCtrl.modelBank.getModel(20048)), n2)) {
                        l = SourceList.getSourceDeviceID(((SourceList)SourceList.this).transCtrl.modelBank.deleteSourceList, n2);
                        l2 = SourceList.getSourceMediaID(((SourceList)SourceList.this).transCtrl.modelBank.deleteSourceList, n2);
                        n4 = SourceList.getSourceType(((SourceList)SourceList.this).transCtrl.modelBank.deleteSourceList, n2);
                        n5 = SourceList.getSourceMediaType(((SourceList)SourceList.this).transCtrl.modelBank.deleteSourceList, n2);
                        bl = SourceList.isSourceScanCompleted(((SourceList)SourceList.this).transCtrl.modelBank.deleteSourceList, n2);
                        bl2 = SourceList.isSourceScanAllCompleted(((SourceList)SourceList.this).transCtrl.modelBank.deleteSourceList, n2);
                        ((SourceList)SourceList.this).transCtrl.modelBank.deleteScanPassAllCompleteChoice.setValue(bl2 ? 1 : 0);
                        if (SourceList.this.transCtrl.isDeletionRunning()) {
                            ((SourceList)SourceList.this).transCtrl.logger.sm.log(1000000, "[TransCtrl] trigger deletion running screen event");
                            ATIPServices.getHMIService().fireSMEvent(0, 20153);
                            break;
                        }
                        SourceList.this.transCtrl.setTransferMode(2, false);
                        ((SourceList)SourceList.this).transCtrl.modelBank.transferDynamicList.setStatus(0);
                        ((SourceList)SourceList.this).transCtrl.modelBank.deletionMediaTitleLabel.setText(SourceList.getSourceName(((SourceList)SourceList.this).transCtrl.modelBank.deleteSourceList, n2));
                        if (bl2) {
                            ((SourceList)SourceList.this).transCtrl.logger.sm.log(1000000, "[TransCtrl] trigger event of delete button");
                            ((SourceList)SourceList.this).transCtrl.modelBank.transferDeleteButton.fireEvent(0);
                            if (((SourceList)SourceList.this).transCtrl.dsiHandler.isSourceActive(l, l2)) {
                                ((SourceList)SourceList.this).transCtrl.logger.main.log(1000000, "[TransCtrl] source already active");
                                ((SourceList)SourceList.this).transCtrl.dsiHandler.changeToRootFolder();
                                SourceList.this.activeSrcScanCompleted = bl;
                                SourceList.this.activeSrcScanAllCompleted = bl2;
                            } else if (((SourceList)SourceList.this).transCtrl.dsiHandler.setSource(l, l2)) {
                                SourceList.this.activeSrcDeviceID = l;
                                SourceList.this.activeSrcMediaID = l2;
                                SourceList.this.activeSrcScanCompleted = bl;
                                SourceList.this.activeSrcScanAllCompleted = bl2;
                            }
                        } else {
                            ((SourceList)SourceList.this).transCtrl.logger.sm.log(1000000, "[TransCtrl] trigger scanning-wait-screen event");
                            ATIPServices.getHMIService().fireSMEvent(0, 20153);
                            ((SourceList)SourceList.this).transCtrl.dsiHandler.setEntryListFilters(n4, n5);
                            if (((SourceList)SourceList.this).transCtrl.dsiHandler.isSourceActive(l, l2)) {
                                ((SourceList)SourceList.this).transCtrl.logger.main.log(1000000, "[TransCtrl] source already active");
                                ((SourceList)SourceList.this).transCtrl.dsiHandler.changeToRootFolder();
                                SourceList.this.activeSrcScanCompleted = bl;
                                SourceList.this.activeSrcScanAllCompleted = bl2;
                            } else {
                                ((SourceList)SourceList.this).transCtrl.dsiHandler.setEntryListFilters(n4, n5);
                                if (((SourceList)SourceList.this).transCtrl.dsiHandler.setSource(l, l2)) {
                                    SourceList.this.activeSrcDeviceID = l;
                                    SourceList.this.activeSrcMediaID = l2;
                                    SourceList.this.activeSrcScanCompleted = bl;
                                    SourceList.this.activeSrcScanAllCompleted = bl2;
                                }
                            }
                        }
                        SourceList.this.transCtrl.deleteSelectionStarted();
                    }
                    break;
                }
                default: {
                    ((SourceList)SourceList.this).transCtrl.logger.hmi.log(100000, 131934, (long)n);
                }
            }
        }
    }

    private static class DeviceData
    implements Comparable {
        private final long devID;
        private final int source;
        private final String tag;
        private final boolean multipleMedias;

        public DeviceData(DeviceInfo deviceInfo) {
            this.devID = deviceInfo.getDeviceID();
            switch (deviceInfo.getDeviceType()) {
                case 0: {
                    this.source = 6;
                    this.multipleMedias = false;
                    this.tag = "HDD";
                    break;
                }
                case 1: {
                    this.source = 5;
                    this.multipleMedias = true;
                    this.tag = "SD";
                    break;
                }
                case 3: {
                    this.source = 2;
                    this.multipleMedias = false;
                    this.tag = "DVD";
                    break;
                }
                case 4: {
                    this.source = 0;
                    this.multipleMedias = false;
                    this.tag = "CD";
                    break;
                }
                case 6: {
                    this.source = 3;
                    this.multipleMedias = true;
                    this.tag = "DVD";
                    break;
                }
                case 5: {
                    this.source = 1;
                    this.multipleMedias = true;
                    this.tag = "CD";
                    break;
                }
                case 7: {
                    this.source = 4;
                    this.multipleMedias = true;
                    this.tag = "MD";
                    break;
                }
                case 2: {
                    this.source = 10;
                    this.multipleMedias = false;
                    this.tag = "USB";
                    break;
                }
                case 8: {
                    this.source = 9;
                    this.multipleMedias = false;
                    this.tag = "AUX";
                    break;
                }
                case 10: {
                    this.source = 11;
                    this.multipleMedias = false;
                    this.tag = "BT";
                    break;
                }
                default: {
                    this.source = -1;
                    this.multipleMedias = false;
                    this.tag = "ukn";
                }
            }
        }

        public long getDeviceID() {
            return this.devID;
        }

        public int getSource() {
            return this.source;
        }

        public String getTag() {
            return this.tag;
        }

        public boolean supportsMultipleMedias() {
            return this.multipleMedias;
        }

        public int compareTo(Object object) {
            DeviceData deviceData = (DeviceData)object;
            return DeviceData.getCompValue(this.source) - DeviceData.getCompValue(deviceData.getSource());
        }

        private static final int getCompValue(int n) {
            switch (n) {
                case 7: {
                    return 1;
                }
                case 6: {
                    return 2;
                }
                case 5: {
                    return 3;
                }
                case 2: {
                    return 4;
                }
                case 0: {
                    return 5;
                }
                case 3: {
                    return 6;
                }
                case 1: {
                    return 7;
                }
                case 4: {
                    return 8;
                }
                case 10: {
                    return 9;
                }
                case 9: {
                    return 10;
                }
                case 11: {
                    return 11;
                }
                case 8: {
                    return 12;
                }
            }
            return 20;
        }
    }
}

