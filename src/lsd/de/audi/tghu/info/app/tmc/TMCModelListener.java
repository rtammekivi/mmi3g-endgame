/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.hmi.model.BufferedDynamicListModel;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.DynamicListModelListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCConst;

public class TMCModelListener
implements ListListener,
DynamicListModelListener,
ChoiceListener {
    private AppTMC tmcApp;
    private LogChannel logHmi;
    private DynamicListModelApp tmcReadOutDynamicList = new BufferedDynamicListModel(0, -1);

    public TMCModelListener(AppTMC appTMC, LogChannelFactory logChannelFactory) {
        this.tmcApp = appTMC;
        this.logHmi = logChannelFactory.getLogChannel("App.TMC.HMI");
        InfoModelBank infoModelBank = ModelAccess.getModels();
        infoModelBank.tmcInfoDetailNextButton.setButtonListener(this);
        infoModelBank.tmcInfoDetailPrevButton.setButtonListener(this);
        infoModelBank.tmcDetailReturnButton.setButtonListener(this);
        infoModelBank.tmcInfoDetailList.setListListener(this);
        infoModelBank.tmcOverviewDynamicList.setListListener(this);
        infoModelBank.tmcOverviewDynamicList.jumpToStartOfListSupported(true);
        infoModelBank.tmcOverviewDynamicList.setThreshold(TMCConst.LOWER_BARRIER, TMCConst.UPPER_BARRIER);
        this.tmcReadOutDynamicList.setListListener(this);
        this.tmcReadOutDynamicList.setThreshold(TMCConst.LOWER_BARRIER, TMCConst.UPPER_BARRIER);
        infoModelBank.tmcReadOutVisibleDynamicList.setListListener(this);
        infoModelBank.tmcReadOutVisibleDynamicList.setThreshold(TMCConst.LOWER_BARRIER, TMCConst.UPPER_BARRIER);
        infoModelBank.tmcOverviewDynamicList.setMaxColumns(9);
        this.tmcReadOutDynamicList.setMaxColumns(9);
        infoModelBank.tmcReadOutVisibleDynamicList.setMaxColumns(9);
        infoModelBank.tmcDetalList.setMaxColumns(2);
        infoModelBank.tmcInfoDetailList.setMaxColumns(20);
        infoModelBank.tmcInfoDetailList.setMaxRows(1);
        infoModelBank.tmcExtremeList.setMaxColumns(20);
        infoModelBank.tmcExtremeList.setMaxRows(1);
        infoModelBank.tmcInfoMainTitleLabel.setText("Info TMC");
        infoModelBank.setupTMCAnnouncementChoice.setChoiceListener(this);
        infoModelBank.infoSetupAutoRedirInfoChoice.setChoiceListener(this);
        infoModelBank.setupTelAnnouncementChoice.setChoiceListener(this);
        infoModelBank.tmcInfoDetailLastEntryChoice.setValue(0);
        ((BufferedDynamicListModel)this.tmcReadOutDynamicList).setVisibleRows(6);
        ((BufferedDynamicListModel)infoModelBank.tmcReadOutVisibleDynamicList).setVisibleRows(6);
    }

    public void enterPressedInTMCDetailScreen() {
        this.logHmi.log(10000000, 328271);
        this.tmcApp.getOverviewList().showNextDetailedTmcMessage();
    }

    public void readOutNextTmcMessageInDetailView() {
        this.logHmi.log(10000000, 328272);
        if (this.tmcApp.isReadOutDetailViewEntered()) {
            this.logHmi.log(10000000, 328273);
            this.tmcApp.showNextDetailMessage();
            this.tmcApp.speakSelectedTmcMessage();
        } else {
            this.logHmi.log(10000000, 328274);
        }
    }

    public void readOutPreviousTmcMessageInDetailView() {
        this.logHmi.log(10000000, 328275);
        if (this.tmcApp.isReadOutDetailViewEntered()) {
            this.logHmi.log(10000000, 328276);
            this.tmcApp.showPreviousDetailMessage();
            this.tmcApp.speakSelectedTmcMessage();
        } else {
            this.logHmi.log(10000000, 328277);
        }
    }

    public void readOutNextTmcMessageInMapView() {
        this.logHmi.log(10000000, 328278);
        if (this.tmcApp.isReadOutMapEntered()) {
            this.logHmi.log(10000000, 328279);
            this.tmcApp.showNextDetailMessage();
            this.tmcApp.speakSelectedTmcMessage();
            this.tmcApp.getOverviewList().showCurrentMessageInMap();
        } else {
            this.logHmi.log(10000000, 328280);
        }
    }

    public void readOutPreviousTmcMessageInMapView() {
        this.logHmi.log(10000000, 328281);
        if (this.tmcApp.isReadOutMapEntered()) {
            this.logHmi.log(10000000, 328282);
            this.tmcApp.showPreviousDetailMessage();
            this.tmcApp.speakSelectedTmcMessage();
            this.tmcApp.getOverviewList().showCurrentMessageInMap();
        } else {
            this.logHmi.log(10000000, 328277);
        }
    }

    public void fastScrolling(int n, byte by, ListRow listRow) {
    }

    public void scrollingActive(int n, boolean bl) {
    }

    public void rebuildListFromStart(int n) {
        this.logHmi.log(10000000, 328283, (long)n);
        switch (n) {
            case 50024: {
                this.logHmi.log(10000000, 328284);
                this.tmcApp.requestInitialTMCWindow();
                break;
            }
            default: {
                this.logHmi.log(10000000, 328285);
            }
        }
    }

    public void rebuildListFromEnd(int n) {
        this.logHmi.log(10000000, 328286, (long)n);
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
        this.logHmi.log(10000000, 328287, (long)n);
        if (listRow == null) {
            this.logHmi.log(10000, 328288);
            return;
        }
        switch (n) {
            case 50024: {
                this.logHmi.log(10000000, 328289, (Object)listRow.toString());
                this.tmcApp.showDetailedTmcMessage();
                break;
            }
            case 50027: {
                this.logHmi.log(10000000, 328289, (Object)listRow.toString());
                this.tmcApp.contReadingOutWithMessage(listRow);
                break;
            }
            default: {
                this.logHmi.log(10000000, 328290, (long)n);
            }
        }
    }

    public void itemFocused(int n, ListRow listRow, int n2, int n3) {
        if (listRow == null) {
            this.logHmi.log(10000, 328291, (long)n, (long)n2);
            return;
        }
        switch (n) {
            case 50024: {
                this.logHmi.log(10000000, 328292, (Object)listRow, (long)n, (long)n2);
                this.tmcApp.itemFocusedInOverviewList(listRow, n2);
                break;
            }
            case 50027: {
                this.logHmi.log(10000000, 328293, (Object)listRow, (long)n, (long)n2);
                this.tmcApp.itemFocusedInVisibleReadOutList(listRow, n2);
                break;
            }
            default: {
                this.logHmi.log(10000000, 328294, (long)n);
            }
        }
    }

    public void itemReleased(int n, ListRow listRow, int n2) {
    }

    public void runningOutOfData(int n, ListRow listRow, int n2) {
        this.logHmi.log(10000000, 328295, (long)n, (long)n2);
        switch (n) {
            case 50024: {
                this.logHmi.log(10000000, 328296);
                this.tmcApp.requestNewOverviewListWindow(listRow);
                break;
            }
            case -1: {
                this.logHmi.log(10000000, 328297);
                this.tmcApp.requestNewInvisibleReadOutListWindow(listRow);
                break;
            }
            case 50027: {
                this.logHmi.log(10000000, 328298);
                this.tmcApp.requestNewVisibleReadOutListWindow(listRow);
                break;
            }
            default: {
                this.logHmi.log(10000000, 328299, (long)n);
            }
        }
    }

    DynamicListModelApp getReadOutModel() {
        return this.tmcReadOutDynamicList;
    }

    public void keyPressed(int n) {
        this.logHmi.log(10000000, 328300, (long)n);
    }

    public void keyReleased(int n) {
        this.logHmi.log(10000000, 328301, (long)n);
    }

    public void keyTyped(int n) {
        switch (n) {
            case 50005: {
                this.logHmi.log(10000000, 328302);
                this.readOutNextTmcMessageInDetailView();
                this.readOutNextTmcMessageInMapView();
                break;
            }
            case 50006: {
                this.logHmi.log(10000000, 328303);
                this.readOutPreviousTmcMessageInDetailView();
                this.readOutPreviousTmcMessageInMapView();
                break;
            }
            case 50011: {
                this.logHmi.log(10000000, 328304);
                InfoModelBank infoModelBank = ModelAccess.getModels();
                infoModelBank.tmcDetailReturnButton.fireEvent(0);
                break;
            }
            case 50018: {
                this.logHmi.log(10000000, 328305);
                if (this.tmcApp.isDetailViewEntered()) {
                    this.logHmi.log(10000000, 328306);
                    this.tmcApp.showNextDetailMessage();
                    break;
                }
                if (this.tmcApp.isMapEntered()) {
                    this.logHmi.log(10000000, 328307);
                    this.tmcApp.searchForNextTMCMessageShowingInMap();
                    this.tmcApp.getOverviewList().showCurrentMessageInMap();
                }
                break;
            }
            default: {
                this.logHmi.log(10000000, 328308, (long)n);
                return;
            }
        }
    }

    public void itemFocused(int n, int n2, int n3) {
        this.logHmi.log(10000000, 328309, (long)n, (long)n2);
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
        this.logHmi.log(10000000, 328310, (long)n, (long)n2);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        switch (n) {
            case 50016: {
                this.logHmi.log(10000000, 328311);
                this.tmcApp.showNextDetailMessage();
                break;
            }
            case 50007: {
                this.logHmi.log(10000000, 328312, (long)n2);
                this.tmcApp.getReadOutApp().setReadOutMode(n2);
                infoModelBank.setupTMCAnnouncementChoice.setValue(n2);
                this.tmcApp.getStorageManager().saveTmcAnnouncementValue(n2);
                break;
            }
            case 50002: {
                if (n2 == 0) {
                    this.logHmi.log(10000000, 328313);
                    this.tmcApp.getMapService().enableAutomaticRouteDiversion(true);
                } else {
                    this.logHmi.log(10000000, 328314);
                    this.tmcApp.getMapService().enableAutomaticRouteDiversion(false);
                }
                infoModelBank.infoSetupAutoRedirInfoChoice.setValue(n2);
                this.tmcApp.getStorageManager().saveAutoRedirectValue(n2);
                break;
            }
            case 50008: {
                if (n2 == 0) {
                    this.logHmi.log(10000000, 328315);
                } else {
                    this.logHmi.log(10000000, 328316);
                }
                infoModelBank.setupTelAnnouncementChoice.setValue(n2);
                this.tmcApp.getStorageManager().saveTelAnnouncementValue(n2);
                break;
            }
            default: {
                this.logHmi.log(10000000, 328317);
            }
        }
    }
}

