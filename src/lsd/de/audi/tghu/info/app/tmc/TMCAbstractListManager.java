// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tmc;

import de.audi.atip.interapp.icon.ExtRenderingInfo;
import de.audi.atip.hmi.model.ListRowComparator;
import java.util.List;
import java.util.ArrayList;
import de.audi.tghu.info.app.tmc.commands.RequestWindowCommand;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import org.dsi.ifc.tmc.TmcMessageExt;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCDirectionRow;

public abstract class TMCAbstractListManager
{
    private DefaultComparator defaultCmp;
    protected LogChannel logCh;
    protected AppTMC appTmc;
    protected TMCDirectionRow focusedRow;
    protected int cursorPosition;
    protected TmcMessageExt currentMsg;
    protected DynamicListModelApp listModel;
    protected long windowId;
    protected int upperThreshold;
    protected int lowerThreshold;
    protected long lastMessageCount;
    protected int msgLen;
    
    public TMCAbstractListManager(final LogChannelFactory logChannelFactory, final DynamicListModelApp listModel, final long windowId, final AppTMC appTmc) {
        this.defaultCmp = new DefaultComparator();
        this.upperThreshold = -1;
        this.lowerThreshold = -1;
        this.lastMessageCount = -1L;
        this.msgLen = -1;
        this.logCh = logChannelFactory.getLogChannel("App.TMC.List" + windowId);
        this.windowId = windowId;
        this.appTmc = appTmc;
        this.listModel = listModel;
    }
    
    void itemFocused(final ListRow listRow, final int cursorPosition) {
        this.logCh.log(10000000, 328344, listRow.toString(), cursorPosition);
        this.focusedRow = (TMCDirectionRow)listRow;
        this.currentMsg = this.focusedRow.getMessageObject();
        this.cursorPosition = cursorPosition;
        this.setCounterLabel(this.appTmc.getTotalEvents());
        TMCConst.checkActivateSkInMap(this.currentMsg);
    }
    
    TmcMessageExt getCurrentMessage() {
        return this.currentMsg;
    }
    
    void setFocusedRow(final TMCDirectionRow focusedRow) {
        this.focusedRow = focusedRow;
    }
    
    void setCursorPosition(final int cursorPosition) {
        this.cursorPosition = cursorPosition;
    }
    
    synchronized void setCounterLabel(final long n) {
        this.logCh.log(10000000, 328345, n);
        final InfoModelBank models = ModelAccess.getModels();
        if (this.focusedRow != null) {
            models.tmcOverviewCountLabel.setText(this.focusedRow.getMessageObject().getMessageCount() + "/" + n);
            this.logCh.log(10000000, 328346);
        }
    }
    
    void requestInitialWindow() {
        this.logCh.log(10000000, 328347, this.windowId);
        this.focusedRow = null;
        this.cursorPosition = 0;
        RequestWindowCommand.createRequestWindowCmd(TMCConst.WINDOW_SIZE, 0, TMCConst.INITIAL_WINDOW, this.windowId, this.appTmc, this.logCh);
    }
    
    void requestWindowForCurrentFocusedMessage() {
        this.logCh.log(10000000, 328348);
        this.requestNewWindow(this.focusedRow);
    }
    
    void requestNewWindow(ListRow listRow) {
        if (listRow == null) {
            this.logCh.log(10000000, 328349);
            if (this.focusedRow == null) {
                this.logCh.log(10000000, 328350);
                this.requestInitialWindow();
                return;
            }
            this.logCh.log(10000000, 328351, (Object)this.focusedRow);
            listRow = this.focusedRow;
        }
        this.logCh.log(10000000, 328352, (Object)listRow.toString());
        List arrayList = new ArrayList(4);
        this.getRowsAroundFocusedRow(listRow, arrayList, 0, 2);
        this.getRowsAroundFocusedRow(listRow, arrayList, 1, 2);
        int n = arrayList.size();
        int[] nArray = new int[n + 1];
        StringBuffer stringBuffer = new StringBuffer(50);
        nArray[0] = (int)((TMCDirectionRow)listRow).getMsgID();
        stringBuffer.append(nArray[0]);
        for (int i = 0; i < n; ++i) {
            stringBuffer.append(", ");
            nArray[i + 1] = (int)((TMCDirectionRow)arrayList.get(i)).getMsgID();
            stringBuffer.append(nArray[i + 1]);
        }
        this.logCh.log(10000000, 328353, (Object)stringBuffer.toString());
        RequestWindowCommand.createRequestWindowCmd(TMCConst.WINDOW_SIZE, TMCConst.OFFSET, nArray, this.windowId, this.appTmc, this.logCh);
    }
    
    protected void getRowsAroundFocusedRow(final ListRow listRow, final List list, final int n, final int n2) {
        this.logCh.log(10000000, 328354, listRow);
        ListRow listRow2 = listRow;
        int i = 0;
        while (i != n2) {
            ListRow listRow3 = null;
            if (n == 1) {
                this.logCh.log(10000000, 328355);
                listRow3 = this.listModel.getPreviousRow(listRow2);
                this.logCh.log(10000000, 328356, listRow3);
            }
            else {
                this.logCh.log(10000000, 328357);
                listRow3 = this.listModel.getNextRow(listRow2);
                this.logCh.log(10000000, 328358, listRow3);
            }
            if (listRow3 != null) {
                listRow2 = listRow3;
                if (listRow3 instanceof TMCDirectionRow) {
                    list.add(listRow3);
                    ++i;
                    this.logCh.log(10000000, 328359, ((TMCDirectionRow)listRow3).getMsgID(), i);
                }
                else {
                    this.logCh.log(10000000, 328360);
                }
            } else {
                this.logCh.log(10000000, 328361);
                break;
            }
        }
    }
    
    abstract void tmcWindowChanged();
    
    public synchronized void updateDistanceAndDirectionInNarVersion() {
        this.logCh.log(10000000, 328362);
        long l = this.appTmc.getDistanceToDestination();
        try {
            this.listModel.beginTransaction();
            ListRow[] listRowArray = this.listModel.getRows(this.defaultCmp);
            this.logCh.log(10000000, 328363, (long)listRowArray.length);
            for (int i = 0; i < listRowArray.length; ++i) {
                if (listRowArray[i] instanceof TMCDirectionRow) {
                    TMCDirectionRow tMCDirectionRow = (TMCDirectionRow)listRowArray[i];
                    int n = this.appTmc.getNaviService().computeRelativeAirDistance((int)tMCDirectionRow.getMessageObject().getGeoPosLongitude(), (int)tMCDirectionRow.getMessageObject().getGeoPosLatitude());
                    int n2 = this.appTmc.getNaviService().computeRelativeDirection((int)tMCDirectionRow.getMessageObject().getGeoPosLongitude(), (int)tMCDirectionRow.getMessageObject().getGeoPosLatitude());
                    tMCDirectionRow.updateDistanceAndDirection(l, n, n2);
                    this.listModel.updateRow(listRowArray[i]);
                }
            }
            this.listModel.endTransaction();
            this.logCh.log(10000000, 328364);
        }
        catch (Exception exception) {
            this.logCh.log(10000, exception);
            this.listModel.abortTransaction();
            this.logCh.log(10000000, 328365);
        }
    }
    
    public synchronized void updateTmcWindow(final TmcMessageExt[] listThresholdsAfterReceivedWindow, final long n, final int n2) {
        this.logCh.log(10000000, 328366, n2);
        if (listThresholdsAfterReceivedWindow.length > 0) {
            this.logCh.log(10000000, 328367, listThresholdsAfterReceivedWindow.length);
            final ListRow[] array = new ListRow[listThresholdsAfterReceivedWindow.length << 1];
            try {
                this.listModel.beginTransaction();
                this.listModel.clear();
                this.logCh.log(10000000, 328368);
                boolean b = false;
                boolean b2 = false;
                for (int i = 0; i < listThresholdsAfterReceivedWindow.length; ++i) {
                    if (b) {
                        b2 = true;
                    }
                    b = false;
                    this.logCh.log(10000000, 328369, listThresholdsAfterReceivedWindow[i].toString());
                    if (listThresholdsAfterReceivedWindow[i].isOnRoute() && i + 1 < listThresholdsAfterReceivedWindow.length && !listThresholdsAfterReceivedWindow[i + 1].isOnRoute()) {
                        this.logCh.log(10000000, 328370);
                        b = true;
                    }
                    array[2 * i] = this.appTmc.getListRowBuilder().buildDirectionRow(listThresholdsAfterReceivedWindow[i], b2);
                    array[(i << 1) + 1] = this.appTmc.getListRowBuilder().buildEventRow(listThresholdsAfterReceivedWindow[i], b);
                    b2 = false;
                    this.logCh.log(10000000, 328371);
                }
                this.listModel.fill(array);
                long msgID = -1L;
                if (this.focusedRow != null) {
                    msgID = this.focusedRow.getMsgID();
                }
                else {
                    msgID = n2;
                }
                final TMCDirectionRow tmcDirectionRow = new TMCDirectionRow(msgID, 0L, 0, 0, new ExtRenderingInfo(0, 0, 0, 0, 0, 0), new TmcMessageExt(), false);
                this.logCh.log(10000000, 328372, msgID, this.cursorPosition);
                this.setListThresholdsAfterReceivedWindow(listThresholdsAfterReceivedWindow);
                this.listModel.setFocusedCursorPosition(tmcDirectionRow, this.cursorPosition);
                this.listModel.endTransaction();
                this.logCh.log(10000000, 328373);
            }
            catch (final Exception ex) {
                this.logCh.log(10000, ex);
                this.listModel.abortTransaction();
                this.logCh.log(10000000, 328374);
            }
        }
        else {
            this.logCh.log(10000000, 328375);
            this.listModel.beginTransaction();
            this.listModel.clear();
            this.listModel.endTransaction();
            this.focusedRow = null;
            this.currentMsg = null;
        }
        InfoModelBank infoModelBank = ModelAccess.getModels();
        infoModelBank.tmcOverviewDynamicList.setStatus(1);
        this.logCh.log(10000000, 328376);
    }
    
    private void setListThresholdsAfterReceivedWindow(final TmcMessageExt[] array) {
        this.logCh.log(10000000, 328377);
        this.msgLen = array.length;
        final int n = this.msgLen << 1;
        int lowerThreshold = n / 3;
        int upperThreshold = n - lowerThreshold;
        this.lastMessageCount = array[this.msgLen - 1].getMessageCount();
        if (array[0].getMessageCount() == 1L) {
            this.logCh.log(10000000, 328378);
            lowerThreshold = -1;
        }
        if (this.lastMessageCount == this.appTmc.getTotalEvents()) {
            this.logCh.log(10000000, 328379);
            upperThreshold = -1;
        }
        this.logCh.log(10000000, 328380, lowerThreshold, upperThreshold);
        this.lowerThreshold = lowerThreshold;
        this.upperThreshold = upperThreshold;
        this.listModel.setThreshold(this.lowerThreshold, this.upperThreshold);
    }
    
    long getFocusedMessageId() {
        this.logCh.log(10000000, 328381, this.focusedRow.getMsgID());
        return this.focusedRow.getMsgID();
    }
    
    private static class DefaultComparator implements ListRowComparator
    {
        public boolean equals(final ListRow listRow) {
            return true;
        }
    }
}
