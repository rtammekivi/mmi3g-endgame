/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCAbstractListManager;
import de.audi.tghu.info.app.tmc.TMCDirectionRow;
import de.audi.tghu.info.app.tmc.TMCVisibleReadOutList;
import de.audi.tghu.tts.TTSManager;
import de.audi.tghu.tts.TTSManagerListener;
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCInvisibleReadOutList
extends TMCAbstractListManager
implements TTSManagerListener {
    private boolean speakingIsPaused = false;
    private boolean ttsSessionRequested = false;
    private ReadOutSync sync = new ReadOutSync();
    private TMCVisibleReadOutList visibleReadOutList;
    private TmcMessageExt[] tmcMessages;

    public TMCInvisibleReadOutList(LogChannelFactory logChannelFactory, DynamicListModelApp dynamicListModelApp, long l, AppTMC appTMC) {
        super(logChannelFactory, dynamicListModelApp, l, appTMC);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        this.visibleReadOutList = new TMCVisibleReadOutList(logChannelFactory, infoModelBank.tmcReadOutVisibleDynamicList, 3L, appTMC, this);
        this.appTmc.getTTSManagerOverviewList().setTTSManagerListener(this);
        this.tmcMessages = new TmcMessageExt[0];
    }

    TMCVisibleReadOutList getVisibleReadOutList() {
        return this.visibleReadOutList;
    }

    public void requestInitialWindow() {
        super.requestInitialWindow();
        this.visibleReadOutList.requestInitialWindow();
    }

    public void contReadingOutWithMessage(ListRow listRow) {
        this.logCh.log(10000000, 328135, (Object)listRow);
        this.getVisibleReadOutList().contReadingOutWithMessage(listRow);
        this.appTmc.getTTSManagerOverviewList().abort();
    }

    public void startReadingOut() {
        this.logCh.log(10000000, 328136);
        this.visibleReadOutList.startReadingOut();
        this.ttsSessionRequested = true;
        this.appTmc.getTTSManagerOverviewList().startSession();
    }

    public void stopReadingOut() {
        this.logCh.log(10000000, 328137);
        this.ttsSessionRequested = false;
        this.sync.speakingFinished();
        this.getVisibleReadOutList().stopReadingOut();
        this.appTmc.getTTSManagerOverviewList().abort();
        this.appTmc.getTTSManagerOverviewList().stopSession();
    }

    public void updateTmcWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 328138, (long)tmcMessageExtArray.length, (long)n);
        this.sync.updateTmcWindow(tmcMessageExtArray, l, n);
    }

    public void initializeReadOutWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 328139, (long)tmcMessageExtArray.length, (long)n);
        this.sync.initializeReadOutWindow(tmcMessageExtArray, l, n);
    }

    public void tmcVisibleReadOutWindowChanged() {
        this.logCh.log(10000000, 328140);
        this.visibleReadOutList.tmcWindowChanged();
    }

    public void tmcWindowChanged() {
        this.logCh.log(10000000, 328141);
        this.requestNewWindow(null);
    }

    public void setWindow(TmcMessageExt[] tmcMessageExtArray, TMCDirectionRow tMCDirectionRow, int n) {
        this.logCh.log(10000000, 328142);
        this.sync.setWindow(tmcMessageExtArray, tMCDirectionRow, n);
    }

    public void resumeSpeakingPossible() {
        this.logCh.log(10000000, 328143);
        this.speakingIsPaused = false;
        this.sync.readOutNextMessage();
    }

    public void sessionStarted() {
        this.logCh.log(10000000, 328144, this.ttsSessionRequested);
        if (this.ttsSessionRequested) {
            this.sync.startReading();
        }
    }

    public void sessionStopped() {
        if (this.ttsSessionRequested) {
            this.logCh.log(10000000, 328145);
            this.ttsSessionRequested = false;
            this.appTmc.getTTSManagerOverviewList().abort();
            this.sync.speakingFinished();
        } else {
            this.logCh.log(10000000, 328146);
        }
    }

    public void speakingFailed() {
        if (this.ttsSessionRequested) {
            this.logCh.log(10000000, 328147);
            this.appTmc.getTTSManagerOverviewList().stopSession();
        } else {
            this.logCh.log(10000000, 328148);
        }
    }

    public void speakingAborted() {
        if (this.ttsSessionRequested && !this.speakingIsPaused) {
            this.logCh.log(10000000, 328149);
            this.speakingFinished();
            this.logCh.log(10000000, 328150, this.ttsSessionRequested);
        } else {
            this.logCh.log(10000000, 328151);
        }
    }

    public void speakingFinished() {
        if (this.ttsSessionRequested) {
            this.logCh.log(10000000, 328152);
            boolean bl = this.sync.searchForNextMessage();
            try {
                Thread.sleep(100L);
            }
            catch (InterruptedException interruptedException) {
                interruptedException.printStackTrace();
            }
            if (bl) {
                this.logCh.log(10000000, 328153);
                this.sync.readOutNextMessage();
            } else {
                this.logCh.log(10000000, 328154);
                Framework.getHMIService().fireSMEvent(0, 50015);
            }
        } else {
            this.logCh.log(10000000, 328155);
        }
    }

    public void speakingPaused() {
        if (this.ttsSessionRequested) {
            this.logCh.log(10000000, 328156);
            this.speakingIsPaused = true;
            this.appTmc.getTTSManagerOverviewList().abort();
            this.sync.speakingFinished();
        } else {
            this.logCh.log(10000000, 328157);
        }
    }


    private final class ReadOutSync {
        private boolean currentlySpeaking = false;
        private boolean newWindowRequested = false;

        private ReadOutSync() {
        }

        public synchronized void readOutFirstMessage() {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328158);
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328159, (Object)TMCInvisibleReadOutList.this.focusedRow, (long)TMCInvisibleReadOutList.this.cursorPosition);
            TMCInvisibleReadOutList.this.visibleReadOutList.setFocus(TMCInvisibleReadOutList.this.focusedRow, TMCInvisibleReadOutList.this.tmcMessages, TMCInvisibleReadOutList.this.cursorPosition);
            TTSManager tTSManager = TMCInvisibleReadOutList.this.appTmc.getTTSManagerOverviewList();
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328160, (Object)TMCInvisibleReadOutList.this.currentMsg);
            StringBuffer stringBuffer = new StringBuffer(100);
            if (TMCInvisibleReadOutList.this.tmcMessages.length > 0) {
                TMCInvisibleReadOutList.this.logCh.log(10000000, 328161);
                if (TMCInvisibleReadOutList.this.tmcMessages[0].isOnRoute() && TMCInvisibleReadOutList.this.currentMsg.equals(TMCInvisibleReadOutList.this.tmcMessages[0]) && TMCInvisibleReadOutList.this.currentMsg.getMessageCount() == 1L) {
                    TMCInvisibleReadOutList.this.logCh.log(10000000, 328162);
                    if (TMCInvisibleReadOutList.this.tmcMessages.length > 1 && TMCInvisibleReadOutList.this.tmcMessages[1].isOnRoute()) {
                        TMCInvisibleReadOutList.this.logCh.log(10000000, 328163);
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getSeveralMessagesOnRouteString());
                        stringBuffer.append(" ");
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getStringForTTS(TMCInvisibleReadOutList.this.currentMsg));
                    } else {
                        TMCInvisibleReadOutList.this.logCh.log(10000000, 328164);
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getOneMessageOnRouteString());
                        stringBuffer.append(" ");
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getStringForTTS(TMCInvisibleReadOutList.this.currentMsg));
                    }
                } else if (!TMCInvisibleReadOutList.this.tmcMessages[0].isOnRoute() && TMCInvisibleReadOutList.this.currentMsg.equals(TMCInvisibleReadOutList.this.tmcMessages[0]) && TMCInvisibleReadOutList.this.currentMsg.getMessageCount() == 1L) {
                    if (TMCInvisibleReadOutList.this.appTmc.isRgActive()) {
                        TMCInvisibleReadOutList.this.logCh.log(10000000, 328165);
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getNoMessagesOnRouteString());
                        stringBuffer.append(" ");
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getAvailableMessagesString());
                        stringBuffer.append(" ");
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getStringForTTS(TMCInvisibleReadOutList.this.currentMsg));
                    } else {
                        TMCInvisibleReadOutList.this.logCh.log(10000000, 328166);
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getAvailableMessagesString());
                        stringBuffer.append(" ");
                        stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getStringForTTS(TMCInvisibleReadOutList.this.currentMsg));
                    }
                } else {
                    TMCInvisibleReadOutList.this.logCh.log(10000000, 328167);
                    stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getStringForTTS(TMCInvisibleReadOutList.this.currentMsg));
                }
            }
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328168, (Object)stringBuffer.toString());
            tTSManager.speak(stringBuffer.toString());
            this.currentlySpeaking = true;
        }

        public synchronized void readOutNextMessage() {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328169);
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328170, (Object)TMCInvisibleReadOutList.this.focusedRow, (long)TMCInvisibleReadOutList.this.cursorPosition);
            TMCInvisibleReadOutList.this.visibleReadOutList.setFocus(TMCInvisibleReadOutList.this.focusedRow, TMCInvisibleReadOutList.this.tmcMessages, TMCInvisibleReadOutList.this.cursorPosition);
            TTSManager tTSManager = TMCInvisibleReadOutList.this.appTmc.getTTSManagerOverviewList();
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328171, (Object)TMCInvisibleReadOutList.this.currentMsg);
            StringBuffer stringBuffer = new StringBuffer(100);
            if (TMCInvisibleReadOutList.this.focusedRow.isFirstMessageNotOnRoute()) {
                TMCInvisibleReadOutList.this.logCh.log(10000000, 328172);
                stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getAvailableMessagesString());
                stringBuffer.append(" ");
            }
            stringBuffer.append(TMCInvisibleReadOutList.this.appTmc.getSpeechHelper().getStringForTTS(TMCInvisibleReadOutList.this.currentMsg));
            tTSManager.speak(stringBuffer.toString());
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328171, (Object)stringBuffer.toString());
            this.currentlySpeaking = true;
        }

        public synchronized void updateTmcWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328173);
            this.waitForSpeakingFinished();
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328174);
            TMCInvisibleReadOutList.this.tmcMessages = tmcMessageExtArray;
            TMCInvisibleReadOutList.super.updateTmcWindow(tmcMessageExtArray, l, n);
        }

        public synchronized void initializeReadOutWindow(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328175);
            TMCInvisibleReadOutList.this.tmcMessages = tmcMessageExtArray;
            TMCInvisibleReadOutList.super.updateTmcWindow(tmcMessageExtArray, l, n);
        }

        synchronized void waitForSpeakingFinished() {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328176);
            while (this.currentlySpeaking) {
                try {
                    TMCInvisibleReadOutList.this.logCh.log(10000000, 328177);
                    this.wait();
                }
                catch (InterruptedException interruptedException) {
                    interruptedException.printStackTrace();
                }
            }
        }

        synchronized void startReading() {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328178);
            if (TMCInvisibleReadOutList.this.focusedRow == null) {
                TMCInvisibleReadOutList.this.logCh.log(1000000, 328179);
            } else {
                TMCInvisibleReadOutList.this.logCh.log(10000000, 328180, (Object)TMCInvisibleReadOutList.this.currentMsg);
                TMCInvisibleReadOutList.this.currentMsg = TMCInvisibleReadOutList.this.focusedRow.getMessageObject();
                TMCInvisibleReadOutList.this.logCh.log(10000000, 328181, (Object)TMCInvisibleReadOutList.this.focusedRow, (long)TMCInvisibleReadOutList.this.cursorPosition);
                TMCInvisibleReadOutList.this.listModel.setFocusedCursorPosition(TMCInvisibleReadOutList.this.focusedRow, TMCInvisibleReadOutList.this.cursorPosition);
                this.readOutFirstMessage();
            }
        }

        synchronized boolean searchForNextMessage() {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328182);
            List arrayList = new ArrayList();
            boolean bl = true;
            if (this.newWindowRequested) {
                this.newWindowRequested = false;
                TMCInvisibleReadOutList.this.currentMsg = TMCInvisibleReadOutList.this.focusedRow.getMessageObject();
            } else {
                TMCInvisibleReadOutList.this.getRowsAroundFocusedRow(TMCInvisibleReadOutList.this.focusedRow, arrayList, 0, 1);
                if (arrayList.size() >= 1) {
                    TMCDirectionRow tMCDirectionRow = (TMCDirectionRow)arrayList.get(0);
                    int n = (TMCInvisibleReadOutList.this.cursorPosition + 2) % 6;
                    TMCInvisibleReadOutList.this.logCh.log(10000000, 328183, (Object)tMCDirectionRow.toString(), (long)n);
                    TMCInvisibleReadOutList.this.focusedRow = tMCDirectionRow;
                    TMCInvisibleReadOutList.this.currentMsg = TMCInvisibleReadOutList.this.focusedRow.getMessageObject();
                    TMCInvisibleReadOutList.this.cursorPosition = n;
                    TMCInvisibleReadOutList.this.listModel.setFocusedCursorPosition(tMCDirectionRow, n);
                } else {
                    TMCInvisibleReadOutList.this.logCh.log(10000000, 328184);
                    bl = false;
                    TMCInvisibleReadOutList.this.appTmc.getTTSManagerOverviewList().stopSession();
                }
            }
            this.speakingFinished();
            return bl;
        }

        synchronized void speakingFinished() {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328185);
            this.currentlySpeaking = false;
            this.notifyAll();
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328186);
        }

        synchronized void setWindow(TmcMessageExt[] tmcMessageExtArray, TMCDirectionRow tMCDirectionRow, int n) {
            TMCInvisibleReadOutList.this.logCh.log(10000000, 328187);
            TMCInvisibleReadOutList.this.cursorPosition = n;
            TMCInvisibleReadOutList.this.tmcMessages = tmcMessageExtArray;
            TMCInvisibleReadOutList.this.focusedRow = tMCDirectionRow;
            TMCInvisibleReadOutList.super.updateTmcWindow(tmcMessageExtArray, tmcMessageExtArray.length, (int)TMCInvisibleReadOutList.this.focusedRow.getMsgID());
            TMCInvisibleReadOutList.this.listModel.setFocusedCursorPosition(TMCInvisibleReadOutList.this.focusedRow, TMCInvisibleReadOutList.this.cursorPosition);
            TMCInvisibleReadOutList.this.listModel.setSelected(TMCInvisibleReadOutList.this.focusedRow);
            this.newWindowRequested = true;
            TMCInvisibleReadOutList.this.requestNewWindow(TMCInvisibleReadOutList.this.focusedRow);
        }
    }
}

