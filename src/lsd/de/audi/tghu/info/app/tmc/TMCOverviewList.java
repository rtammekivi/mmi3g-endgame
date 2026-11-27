/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import de.audi.atip.interapp.maptmc.MapService;
import de.audi.atip.interapp.maptmc.MapTmcMessage;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCAbstractListManager;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCDetailMessageRow;
import de.audi.tghu.info.app.tmc.TMCDirectionRow;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCOverviewList
extends TMCAbstractListManager {
    private TmcMessageExt[] tmcMessages;
    private TmcMessageExt messageInDetailView;

    public TMCOverviewList(LogChannelFactory logChannelFactory, DynamicListModelApp dynamicListModelApp, long l, AppTMC appTMC) {
        super(logChannelFactory, dynamicListModelApp, l, appTMC);
    }

    TmcMessageExt getMessageOfDetailView() {
        return this.messageInDetailView;
    }

    public void updateDistanceToDestination(long l) {
        this.logCh.log(10000000, 328076);
        if (this.appTmc.isDetailViewEntered()) {
            this.logCh.log(10000000, 328077);
            InfoModelBank infoModelBank = ModelAccess.getModels();
            TMCDetailMessageRow tMCDetailMessageRow = this.appTmc.getListRowBuilder().buildDetailRow(this.messageInDetailView);
            infoModelBank.tmcInfoDetailList.setRow(0, tMCDetailMessageRow.getCells());
        }
    }

    public void startReadingOut() {
        this.logCh.log(10000000, 328078);
        this.appTmc.getReadOutManager().getVisibleReadOutList().setFocusedRow(this.focusedRow);
        this.appTmc.getReadOutManager().getVisibleReadOutList().setCursorPosition(this.cursorPosition);
        this.appTmc.getReadOutManager().getVisibleReadOutList().initializeReadOutWindow(this.tmcMessages, this.tmcMessages.length, (int)this.focusedRow.getMsgID());
        this.appTmc.getReadOutManager().getVisibleReadOutList().setCursor(this.focusedRow);
        this.appTmc.getReadOutManager().setFocusedRow(this.focusedRow);
        this.appTmc.getReadOutManager().setCursorPosition(this.cursorPosition);
        this.appTmc.getReadOutManager().initializeReadOutWindow(this.tmcMessages, this.tmcMessages.length, (int)this.focusedRow.getMsgID());
    }

    void showCurrentMessageInMap() {
        if (this.currentMsg != null) {
            this.logCh.log(10000000, 328079, (Object)this.currentMsg.toString());
            MapService mapService = this.appTmc.getMapService();
            if (mapService != null) {
                mapService.showTmcMessage((int)this.appTmc.getTotalEvents(), new MapTmcMessage(this.currentMsg.getMessageID(), this.currentMsg.getDirectionOfRoad1(), this.currentMsg.getDirectionOfRoad2(), this.currentMsg.getStartLocation(), this.currentMsg.getEndLocation(), this.currentMsg.getEventText(), this.currentMsg.isOnRoute(), this.currentMsg.isIsBidirectional(), this.currentMsg.getGeoPosLongitude(), this.currentMsg.getGeoPosLatitude(), this.currentMsg.getMessageCount()));
            } else {
                this.logCh.log(1000000, 328080);
            }
        } else {
            this.logCh.log(1000000, 328081);
        }
    }

    void showNextDetailedTmcMessage() {
        this.logCh.log(10000000, 328082);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        ListRow listRow = infoModelBank.tmcOverviewDynamicList.getNextRow(this.focusedRow);
        if (listRow == null) {
            this.logCh.log(10000000, 328083);
            return;
        }
        TMCDirectionRow tMCDirectionRow = (TMCDirectionRow)infoModelBank.tmcOverviewDynamicList.getNextRow(listRow);
        if (tMCDirectionRow == null) {
            this.logCh.log(10000000, 328083);
            return;
        }
        this.logCh.log(10000000, 328084, (Object)tMCDirectionRow.toString());
        this.focusedRow = tMCDirectionRow;
        this.currentMsg = tMCDirectionRow.getMessageObject();
        if (this.cursorPosition == 4) {
            this.cursorPosition = 0;
        } else {
            this.cursorPosition = this.cursorPosition + 2;
        }
        this.logCh.log(10000000, 328085, (Object)this.focusedRow.toString(), (long)this.cursorPosition);
        infoModelBank.tmcOverviewDynamicList.setFocusedCursorPosition(this.focusedRow, this.cursorPosition);
        this.showDetailedTmcMessage();
    }

    TMCDirectionRow getNextTMCDirectionRowForShowingMessageInMap() {
        this.logCh.log(10000000, 328086);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        ListRow listRow = null;
        ListRow listRow2 = this.focusedRow;
        while (true) {
            this.logCh.log(10000000, 328087, (Object)listRow2);
            listRow = infoModelBank.tmcOverviewDynamicList.getNextRow(listRow2);
            if (listRow == null) {
                this.logCh.log(10000000, 328088);
                return null;
            }
            this.logCh.log(10000000, 328087, (Object)listRow);
            listRow = (TMCDirectionRow)infoModelBank.tmcOverviewDynamicList.getNextRow(listRow);
            if (listRow == null) {
                this.logCh.log(10000000, 328088);
                return null;
            }
            TmcMessageExt tmcMessageExt = ((TMCDirectionRow)listRow).getMessageObject();
            if (!tmcMessageExt.hasGeoPos || !TMCConst.containsValidEventIconIds(tmcMessageExt)) {
                this.logCh.log(10000000, 328089, (Object)tmcMessageExt);
                listRow2 = listRow;
                continue;
            }
            return (TMCDirectionRow)listRow;
        }
    }

    void searchForNextTMCMessageShowingInMap() {
        this.logCh.log(10000000, 328090);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        TMCDirectionRow tMCDirectionRow = this.getNextTMCDirectionRowForShowingMessageInMap();
        if (tMCDirectionRow == null) {
            this.logCh.log(10000000, 328091);
            return;
        }
        this.logCh.log(10000000, 328092, (Object)tMCDirectionRow.toString());
        this.focusedRow = tMCDirectionRow;
        this.currentMsg = tMCDirectionRow.getMessageObject();
        if (this.cursorPosition == 4) {
            this.cursorPosition = 0;
        } else {
            this.cursorPosition = this.cursorPosition + 2;
        }
        this.logCh.log(10000000, 328093, (Object)this.focusedRow.toString(), (long)this.cursorPosition);
        infoModelBank.tmcOverviewDynamicList.setFocusedCursorPosition(this.focusedRow, this.cursorPosition);
        this.showDetailedTmcMessage();
    }

    void showPreviousDetailedTmcMessage() {
        this.logCh.log(10000000, 328094);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        ListRow listRow = infoModelBank.tmcOverviewDynamicList.getPreviousRow(this.focusedRow);
        if (listRow == null) {
            this.logCh.log(10000000, 328095);
        }
        TMCDirectionRow tMCDirectionRow = (TMCDirectionRow)infoModelBank.tmcOverviewDynamicList.getPreviousRow(listRow);
        this.logCh.log(10000000, 328096, (Object)tMCDirectionRow.toString());
        this.focusedRow = tMCDirectionRow;
        this.currentMsg = tMCDirectionRow.getMessageObject();
        if (this.cursorPosition == 0) {
            this.cursorPosition = 4;
        } else {
            this.cursorPosition = this.cursorPosition - 2;
        }
        this.logCh.log(10000000, 328097, (Object)this.focusedRow.toString(), (long)this.cursorPosition);
        infoModelBank.tmcOverviewDynamicList.setFocusedCursorPosition(this.focusedRow, this.cursorPosition);
        this.showDetailedTmcMessage();
    }

    void showDetailedTmcMessage() {
        this.logCh.log(10000000, 328098, (Object)this.currentMsg.getDirectionOfRoad1(), (Object)this.currentMsg.getDirectionOfRoad2());
        InfoModelBank infoModelBank = ModelAccess.getModels();
        infoModelBank.tmcInfoDetailList.clear();
        this.messageInDetailView = this.currentMsg;
        this.logCh.log(10000000, 328099, this.currentMsg.distanceToEvent, this.appTmc.getDistanceToDestination());
        TMCDetailMessageRow tMCDetailMessageRow = this.appTmc.getListRowBuilder().buildDetailRow(this.currentMsg);
        infoModelBank.tmcInfoDetailList.addRow(tMCDetailMessageRow.getCells());
        this.appTmc.setTitleOfDetailView();
        infoModelBank.tmcOverviewDynamicList.fireEvent(0);
        infoModelBank.tmcInfoDetailNextButton.fireEvent(0);
        this.appTmc.getEngineeringHandler().checkShowingEngineeringData();
        TMCConst.checkShowNextReturnButtonInDetailView(this.currentMsg, this.appTmc.getTotalEvents());
        TMCConst.checkActivateSkInMap(this.currentMsg);
    }

    void updateDetailView(TmcMessageExt[] tmcMessageExtArray) {
        this.logCh.log(10000000, 328101);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        if (this.appTmc.isReadOutDetailViewEntered()) {
            this.logCh.log(10000000, 328102);
            TmcMessageExt tmcMessageExt = this.getUpdatedMessageForDetailView(tmcMessageExtArray);
            if (tmcMessageExt != null) {
                this.logCh.log(10000000, 328103);
                TMCDetailMessageRow tMCDetailMessageRow = this.appTmc.getListRowBuilder().buildDetailRow(tmcMessageExt);
                this.messageInDetailView = tmcMessageExt;
                this.appTmc.getDetailViewSpeaker().updateDetailViewAfterSpeaking(tMCDetailMessageRow.getCells());
            } else {
                this.logCh.log(10000000, 328104);
                this.appTmc.getDetailViewSpeaker().returnToOverviewListAfterSpeaking();
            }
        } else {
            this.logCh.log(10000000, 328105);
            TmcMessageExt tmcMessageExt = this.getUpdatedMessageForDetailView(tmcMessageExtArray);
            if (tmcMessageExt != null) {
                this.logCh.log(10000000, 328106);
                this.messageInDetailView = tmcMessageExt;
                TMCDetailMessageRow tMCDetailMessageRow = this.appTmc.getListRowBuilder().buildDetailRow(tmcMessageExt);
                infoModelBank.tmcInfoDetailList.setRow(0, tMCDetailMessageRow.getCells());
                this.appTmc.setTitleOfDetailView(tmcMessageExt);
            }
        }
    }

    private void updateCurrentMessage(TmcMessageExt[] tmcMessageExtArray) {
        if (this.currentMsg == null) {
            this.logCh.log(10000000, 328108);
            return;
        }
        for (int i = 0; i < tmcMessageExtArray.length; ++i) {
            if (tmcMessageExtArray[i].getMessageID() == this.currentMsg.getMessageID()) {
                this.logCh.log(10000000, 328109, (Object)tmcMessageExtArray[i]);
                this.currentMsg = tmcMessageExtArray[i];
                return;
            }
        }
        this.logCh.log(10000000, "[TMCOverviewList#updateCurrentMessage] Current version no longer available, return to overview list.");
        TMCConst.changeReturnToOverviewListModel();
    }

    private TmcMessageExt getUpdatedMessageForDetailView(TmcMessageExt[] tmcMessageExtArray) {
        if (this.messageInDetailView == null) {
            this.logCh.log(10000000, 328110);
            return null;
        }
        for (int i = 0; i < tmcMessageExtArray.length; ++i) {
            if (tmcMessageExtArray[i].getMessageID() == this.messageInDetailView.getMessageID()) {
                this.logCh.log(10000000, 328111, (Object)tmcMessageExtArray[i]);
                return tmcMessageExtArray[i];
            }
        }
        return null;
    }

    synchronized void checkThreshold() {
        this.logCh.log(10000000, 328112, this.appTmc.getTotalEvents(), this.lastMessageCount, (long)this.upperThreshold);
        if (this.lastMessageCount == -1L) {
            this.logCh.log(10000000, 328113);
            return;
        }
        if (this.appTmc.getTotalEvents() > this.lastMessageCount && this.upperThreshold == -1 && this.lastMessageCount >= (long)TMCConst.WINDOW_SIZE) {
            int n = this.msgLen << 1;
            this.upperThreshold = n - n / 3;
            this.logCh.log(10000000, 328114, (long)n, (long)this.lowerThreshold);
            this.logCh.log(10000000, 328115, (long)this.lowerThreshold, (long)this.upperThreshold);
            this.listModel.setThreshold(this.lowerThreshold, this.upperThreshold);
            this.listModel.setFocusedCursorPosition(this.focusedRow, this.cursorPosition);
        }
    }

    public void updateTmcWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.tmcMessages = tmcMessageExtArray;
        super.updateTmcWindow(tmcMessageExtArray, l, n);
        this.logCh.log(10000000, 328116, (long)tmcMessageExtArray.length, (long)n);
        if (tmcMessageExtArray.length > 0) {
            this.updateCurrentMessage(tmcMessageExtArray);
            this.updateMap();
            this.updateDetailView(tmcMessageExtArray);
        }
    }

    private void updateMap() {
        this.logCh.log(10000000, 328117);
        if (this.appTmc.isMapEntered()) {
            this.logCh.log(10000000, 328118);
            this.showCurrentMessageInMap();
        } else {
            this.logCh.log(10000000, 328119);
        }
    }

    void tmcWindowChanged() {
        this.logCh.log(10000000, 328120);
        this.requestNewWindow(null);
    }
}

