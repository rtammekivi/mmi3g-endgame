/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tmc.TMCSpeechHelper;
import de.audi.tghu.tts.TTSManager;
import de.audi.tghu.tts.TTSManagerListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCDetailViewSpeaker
implements TTSManagerListener {
    private TTSManager ttsManager;
    private LogChannel logCh;
    private TmcMessageExt tmcMsg;
    private boolean currentlySpeaking = false;
    private String currentlySpokenText;
    private boolean speakingRequested = false;
    private boolean speakingAborted = false;
    private TMCSpeechHelper speechHelper;
    private boolean updateDetailViewRequested = false;
    private boolean returnToOverviewListRequested = false;
    private ListCell[] updateCells;

    public TMCDetailViewSpeaker(TTSManager tTSManager, LogChannel logChannel, TMCSpeechHelper tMCSpeechHelper) {
        this.ttsManager = tTSManager;
        this.logCh = logChannel;
        this.speechHelper = tMCSpeechHelper;
        this.ttsManager.setTTSManagerListener(this);
    }

    public synchronized void speak(TmcMessageExt tmcMessageExt) {
        this.logCh.log(10000000, 328054, (Object)tmcMessageExt);
        this.disableNextButtonInDetailView();
        this.abortSpeaking();
        this.tmcMsg = tmcMessageExt;
        this.speakingRequested = true;
        this.ttsManager.startSession();
    }

    public synchronized void abort() {
        this.logCh.log(10000000, 328055);
        this.speakingAborted = true;
        this.abortSpeaking();
    }

    void updateDetailViewAfterSpeaking(ListCell[] listCellArray) {
        this.logCh.log(10000000, 328056, this.currentlySpeaking);
        if (!this.currentlySpeaking) {
            InfoModelBank infoModelBank = ModelAccess.getModels();
            infoModelBank.tmcInfoDetailList.setRow(0, listCellArray);
            this.updateDetailViewRequested = false;
            this.updateCells = null;
        } else {
            this.updateCells = listCellArray;
            this.updateDetailViewRequested = true;
        }
    }

    void returnToOverviewListAfterSpeaking() {
        this.logCh.log(10000000, 328057, this.currentlySpeaking);
        if (!this.currentlySpeaking) {
            InfoModelBank infoModelBank = ModelAccess.getModels();
            this.returnToOverviewListRequested = false;
        } else {
            this.returnToOverviewListRequested = true;
        }
    }

    private void stopSession() {
        this.logCh.log(10000000, 328058);
        this.currentlySpeaking = false;
        this.currentlySpokenText = null;
        if (this.updateDetailViewRequested) {
            this.logCh.log(10000000, 328059);
            this.updateDetailViewAfterSpeaking(this.updateCells);
        }
        if (this.returnToOverviewListRequested) {
            this.logCh.log(10000000, 328060);
            this.returnToOverviewListAfterSpeaking();
        }
        this.ttsManager.stopSession();
    }

    private void abortSpeaking() {
        if (this.currentlySpeaking) {
            this.logCh.log(10000000, 328061, (Object)this.currentlySpokenText);
            this.ttsManager.abort();
        } else {
            this.logCh.log(10000000, 328062);
        }
    }

    private void startSpeaking() {
        this.logCh.log(10000000, 328063, (Object)this.tmcMsg);
        this.currentlySpeaking = true;
        this.currentlySpokenText = this.speechHelper.getStringForTTS(this.tmcMsg);
        this.logCh.log(10000000, 328064, (Object)this.currentlySpokenText);
        this.ttsManager.speak(this.currentlySpokenText);
    }

    private void disableNextButtonInDetailView() {
        this.logCh.log(10000000, 328065);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        infoModelBank.tmcEnableNextMessageChoice.setValue(0);
    }

    private void enableNextButtonInDetailView() {
        this.logCh.log(10000000, 328066);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        infoModelBank.tmcEnableNextMessageChoice.setValue(1);
    }

    public void resumeSpeakingPossible() {
        this.logCh.log(10000000, 328067);
    }

    public synchronized void sessionStarted() {
        if (this.speakingRequested) {
            this.logCh.log(10000000, 328068);
            this.speakingRequested = false;
            this.startSpeaking();
        } else {
            this.logCh.log(10000000, 328069);
        }
    }

    public void sessionStopped() {
        this.logCh.log(10000000, 328070);
    }

    public synchronized void speakingAborted() {
        if (!this.speakingAborted) {
            this.logCh.log(10000000, 328071);
            this.startSpeaking();
        } else {
            this.speakingAborted = false;
            this.logCh.log(10000000, 328072);
            this.stopSession();
        }
    }

    public synchronized void speakingFailed() {
        this.logCh.log(10000000, 328073);
        this.stopSession();
        this.enableNextButtonInDetailView();
        Framework.getHMIService().fireSMEvent(0, 50015);
    }

    public synchronized void speakingFinished() {
        this.logCh.log(10000000, 328074);
        this.stopSession();
        this.enableNextButtonInDetailView();
        Framework.getHMIService().fireSMEvent(0, 50015);
    }

    public void speakingPaused() {
        this.logCh.log(10000000, 328075);
    }
}

