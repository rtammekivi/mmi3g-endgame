/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCAbstractListManager;
import de.audi.tghu.info.app.tmc.TMCDirectionRow;
import de.audi.tghu.info.app.tmc.TMCInvisibleReadOutList;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCVisibleReadOutList
extends TMCAbstractListManager
implements TimerListener {
    private TmcMessageExt[] visibleTmcMessages;
    private TmcMessageExt[] invisibleTmcMessages;
    private boolean setFocusCalled = false;
    private TMCInvisibleReadOutList invisibleReadOutList;
    private TMCDirectionRow invisibleTmcMsg;
    private TMCDirectionRow oldInvisibleTmcMsg;
    private int invisibleCurPos;
    private Timer timer;
    private DisplaySync sync = new DisplaySync();

    public TMCVisibleReadOutList(LogChannelFactory logChannelFactory, DynamicListModelApp dynamicListModelApp, long l, AppTMC appTMC, TMCInvisibleReadOutList tMCInvisibleReadOutList) {
        super(logChannelFactory, dynamicListModelApp, l, appTMC);
        this.timer = new Timer(5000L, true, this);
        this.invisibleReadOutList = tMCInvisibleReadOutList;
        this.visibleTmcMessages = new TmcMessageExt[0];
        this.invisibleTmcMessages = new TmcMessageExt[0];
    }

    void tmcWindowChanged() {
        this.logCh.log(10000000, 327993);
        this.requestNewWindow(null);
    }

    void itemFocused(ListRow listRow, int n) {
        this.logCh.log(10000000, 327994, (Object)listRow.toString(), (long)n);
        this.sync.itemFocused(listRow, n);
    }

    public void updateTmcWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 327995);
        this.visibleTmcMessages = tmcMessageExtArray;
        this.sync.updateTmcWindow(tmcMessageExtArray, l, n);
    }

    public void initializeReadOutWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 327996);
        this.sync.initializeReadOutWindow(tmcMessageExtArray, l, n);
    }

    public void setCursor(TMCDirectionRow tMCDirectionRow) {
        this.listModel.setSelected(tMCDirectionRow);
    }

    void setWindow(TMCDirectionRow tMCDirectionRow) {
        this.logCh.log(10000000, 327997);
        this.invisibleReadOutList.setWindow(this.invisibleTmcMessages, tMCDirectionRow, this.cursorPosition);
    }

    public void contReadingOutWithMessage(ListRow listRow) {
        this.logCh.log(10000000, 327998);
        this.timer.cancel();
        this.sync.contReadingOutWithMessage(listRow);
    }

    void setFocus(TMCDirectionRow tMCDirectionRow, TmcMessageExt[] tmcMessageExtArray, int n) {
        this.logCh.log(10000000, 327999);
        this.sync.setFocus(tMCDirectionRow, tmcMessageExtArray, n);
    }

    public void cancelTimer() {
        this.logCh.log(10000000, 328000);
        this.timer.cancel();
    }

    void startReadingOut() {
        this.logCh.log(10000000, 328001);
        this.setFocusCalled = false;
    }

    public void stopReadingOut() {
        this.logCh.log(10000000, 328002);
        this.invisibleTmcMsg = null;
    }

    public void cancelTimer(Timer timer) {
        this.logCh.log(10000000, 328003);
    }

    public void fireTimer(Timer timer) {
        this.logCh.log(10000000, 328004);
        this.sync.returnToCurrentReadOutMsg();
    }

    private final class DisplaySync {
        private DisplaySync() {
        }

        synchronized void setFocus(TMCDirectionRow tMCDirectionRow, TmcMessageExt[] tmcMessageExtArray, int n) {
            TMCVisibleReadOutList.this.logCh.log(10000000, 328005);
            TMCVisibleReadOutList.this.invisibleCurPos = n;
            TMCVisibleReadOutList.this.invisibleTmcMessages = tmcMessageExtArray;
            TMCVisibleReadOutList.this.oldInvisibleTmcMsg = TMCVisibleReadOutList.this.invisibleTmcMsg;
            TMCVisibleReadOutList.this.invisibleTmcMsg = tMCDirectionRow;
            if (!TMCVisibleReadOutList.this.setFocusCalled || TMCVisibleReadOutList.this.focusedRow.equals(TMCVisibleReadOutList.this.oldInvisibleTmcMsg)) {
                TMCVisibleReadOutList.this.setFocusCalled = true;
                TMCVisibleReadOutList.this.logCh.log(10000000, 328006);
                TMCVisibleReadOutList.this.cursorPosition = TMCVisibleReadOutList.this.invisibleCurPos;
                TMCVisibleReadOutList.this.focusedRow = TMCVisibleReadOutList.this.invisibleTmcMsg;
                TMCVisibleReadOutList.super.updateTmcWindow(TMCVisibleReadOutList.this.invisibleTmcMessages, TMCVisibleReadOutList.this.invisibleTmcMessages.length, (int)TMCVisibleReadOutList.this.invisibleTmcMsg.getMsgID());
                TMCVisibleReadOutList.this.listModel.setFocusedCursorPosition(TMCVisibleReadOutList.this.invisibleTmcMsg, TMCVisibleReadOutList.this.cursorPosition);
                TMCVisibleReadOutList.this.listModel.setSelected(TMCVisibleReadOutList.this.invisibleTmcMsg);
            } else if (TMCVisibleReadOutList.this.listModel.contains(TMCVisibleReadOutList.this.invisibleTmcMsg)) {
                TMCVisibleReadOutList.this.logCh.log(10000000, 328007, (Object)tMCDirectionRow);
                TMCVisibleReadOutList.this.logCh.log(10000000, 328008);
                TMCVisibleReadOutList.this.listModel.setSelected(TMCVisibleReadOutList.this.invisibleTmcMsg);
            }
            TMCVisibleReadOutList.this.logCh.log(10000000, 328009);
        }

        synchronized void contReadingOutWithMessage(ListRow listRow) {
            TMCVisibleReadOutList.this.logCh.log(10000000, 328010);
            TMCVisibleReadOutList.this.setWindow((TMCDirectionRow)listRow);
        }

        synchronized void itemFocused(ListRow listRow, int n) {
            TMCVisibleReadOutList.this.logCh.log(10000000, 328011);
            TMCVisibleReadOutList.super.itemFocused(listRow, n);
            if (TMCVisibleReadOutList.this.invisibleTmcMsg != null && !listRow.equals(TMCVisibleReadOutList.this.invisibleTmcMsg)) {
                TMCVisibleReadOutList.this.logCh.log(10000000, 328012);
                TMCVisibleReadOutList.this.timer.restart();
            }
            TMCVisibleReadOutList.this.logCh.log(10000000, 328013);
        }

        synchronized void returnToCurrentReadOutMsg() {
            TMCVisibleReadOutList.this.logCh.log(10000000, 328014);
            TMCVisibleReadOutList.this.cursorPosition = TMCVisibleReadOutList.this.invisibleCurPos;
            TMCVisibleReadOutList.this.focusedRow = TMCVisibleReadOutList.this.invisibleTmcMsg;
            TMCVisibleReadOutList.super.updateTmcWindow(TMCVisibleReadOutList.this.invisibleTmcMessages, TMCVisibleReadOutList.this.invisibleTmcMessages.length, (int)TMCVisibleReadOutList.this.invisibleTmcMsg.getMsgID());
            TMCVisibleReadOutList.this.listModel.setSelected(TMCVisibleReadOutList.this.invisibleTmcMsg);
            TMCVisibleReadOutList.this.logCh.log(10000000, 328015);
        }

        synchronized void updateTmcWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
            TMCVisibleReadOutList.this.logCh.log(10000000, 328016);
            if (TMCVisibleReadOutList.this.focusedRow != null && TMCVisibleReadOutList.this.focusedRow.equals(TMCVisibleReadOutList.this.invisibleTmcMsg)) {
                TMCVisibleReadOutList.this.logCh.log(10000000, 328017);
            } else {
                TMCVisibleReadOutList.this.logCh.log(10000000, 328018);
                TMCVisibleReadOutList.super.updateTmcWindow(tmcMessageExtArray, l, n);
                TMCVisibleReadOutList.this.listModel.setSelected(TMCVisibleReadOutList.this.invisibleTmcMsg);
            }
            TMCVisibleReadOutList.this.logCh.log(10000000, 328019);
        }

        synchronized void initializeReadOutWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
            TMCVisibleReadOutList.super.updateTmcWindow(tmcMessageExtArray, l, n);
        }
    }
}

