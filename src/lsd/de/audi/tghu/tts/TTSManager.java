/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tts;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.tts.TTSManagerListener;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tts.DSITTS;
import org.dsi.ifc.tts.DSITTSListener;
import org.dsi.ifc.tts.TTSInfo;

public class TTSManager
implements DSIAudioManagementListener,
DSITTSListener {
    private static final short DEFAULT_POSITION = -1;
    public static final short TMC_DETAIL_VIEW_SOURCE = 0;
    public static final short TIM_OVERVIEW_LIST_SOURCE = 1;
    public static final short TIM_SOURCE = 2;
    public static final short TMC_URGENT_ROUTE_ROAD_SOURCE = 3;
    public static final short TEST_SOURCE = 4;
    private short sourceID;
    private String text;
    private DSIAudioManagement dsiAudio;
    private DSITTS dsiTTS;
    private LogChannel logCh;
    private int role;
    private int audioConnectionID;
    protected TTSManagerListener ttsManagerListener;
    private boolean sessionActive = false;
    private boolean audioRequestActive = false;
    private boolean audioConnectionPaused = false;
    private StopTTSSynchronizer ttsSynchronizer;

    public TTSManager(LogChannel logChannel, int n, int n2, short s, TTSManagerListener tTSManagerListener) {
        if (logChannel == null) {
            throw new IllegalArgumentException("[TTSManager#ctor] Log channel of TTS manager must be initialized!");
        }
        this.logCh = logChannel;
        this.ttsSynchronizer = new StopTTSSynchronizer();
        this.role = n2;
        this.sourceID = s;
        this.audioConnectionID = n;
        this.ttsManagerListener = tTSManagerListener;
    }

    public void setTTSManagerListener(TTSManagerListener tTSManagerListener) {
        this.ttsManagerListener = tTSManagerListener;
    }

    public void setDSIAudioManagement(DSIAudioManagement dSIAudioManagement) {
        this.dsiAudio = dSIAudioManagement;
    }

    public void setTTSDSI(DSITTS dSITTS) {
        this.dsiTTS = dSITTS;
        try {
            this.dsiTTS.setNotification(new short[]{2, 6, 5, 4, 3}, (DSIListener)this);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, 2033227, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, 2033227, (Throwable)dSINonFatalException);
        }
    }

    public void setTTSRole() {
        if (this.dsiTTS == null) {
            this.logCh.log(10000, 2033228);
            return;
        }
        try {
            this.logCh.log(10000000, 2033229, (long)this.role);
            this.dsiTTS.setRole(this.role);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, 2033230, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, 2033230, (Throwable)dSINonFatalException);
        }
    }

    public void startSession() {
        if (this.dsiAudio == null) {
            this.logCh.log(10000, 2033231);
            return;
        }
        if (this.audioRequestActive || this.sessionActive) {
            this.logCh.log(10000000, 2033232);
            return;
        }
        try {
            this.audioRequestActive = true;
            this.logCh.log(10000000, 2033233, (long)this.audioConnectionID);
            this.dsiAudio.requestConnection(this.audioConnectionID);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, "[TTSManager#startSession] Requested audio connection '" + this.audioConnectionID + "' could not be established. ", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, "[TTSManager#startSession] Requested audio connection '" + this.audioConnectionID + "' could not be established. ", (Throwable)dSINonFatalException);
        }
    }

    public void stopSession() {
        if (!this.sessionActive && !this.audioRequestActive) {
            this.logCh.log(10000000, 2033234);
            return;
        }
        try {
            this.logCh.log(10000000, 2033235, (long)this.audioConnectionID);
            this.dsiAudio.releaseConnection(this.audioConnectionID);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, "[TTSManager#stopSession] Audio connection '" + this.audioConnectionID + "' can not be released. ", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, "[TTSManager#stopSession] Audio connection '" + this.audioConnectionID + "' can not be released. ", (Throwable)dSINonFatalException);
        }
    }

    public void stopAudioDone() {
        if (this.dsiAudio == null) {
            this.logCh.log(10000, 2033236);
            return;
        }
        try {
            this.logCh.log(10000000, 2033237, (long)this.audioConnectionID);
            this.dsiAudio.stopAudioDone(this.audioConnectionID);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, "[TTSManager#stopAudioDone] Call for connection '" + this.audioConnectionID + "' was not successfully.", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, "[TTSManager#stopAudioDone] Call for connection '" + this.audioConnectionID + "' was not successfully.", (Throwable)dSINonFatalException);
        }
    }

    public void speak(String string) {
        if (this.dsiTTS == null) {
            this.logCh.log(10000, 2033238);
            return;
        }
        if (!this.sessionActive) {
            this.logCh.log(10000000, 2033239);
            return;
        }
        try {
            this.logCh.log(10000000, 2033240, (Object)string, (long)this.sourceID);
            this.dsiTTS.requestAudioTrigger(this.sourceID, 0, 0, string, (short)-1);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, "[TTSManager#speak] Text " + string + "can not be played.", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, "[TTSManager#speak] Text " + string + "can not be played.", (Throwable)dSINonFatalException);
        }
    }

    public void setLanguage(String string) {
        if (this.dsiTTS == null) {
            this.logCh.log(10000, 2033241);
            return;
        }
        try {
            this.logCh.log(10000000, 2033242, (Object)string);
            this.dsiTTS.setLanguage(string);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, 2033243, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, 2033243, (Throwable)dSINonFatalException);
        }
    }

    public void singleSpeak(String string) {
        this.logCh.log(10000000, 2033244, (Object)string);
        this.text = string;
        this.startSession();
    }

    public void checkSingleSpeak() {
        this.logCh.log(10000000, 2033245);
        if (this.text != null) {
            this.logCh.log(10000000, 2033246, (Object)this.text);
            this.speak(this.text);
        }
    }

    public void abort() {
        if (this.dsiTTS == null) {
            this.logCh.log(10000, 2033247);
            return;
        }
        try {
            this.logCh.log(10000000, 2033248);
            this.dsiTTS.requestAudioTrigger(this.sourceID, 2, 0, "", (short)-1);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logCh.log(10000, 2033249, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logCh.log(10000, 2033249, (Throwable)dSINonFatalException);
        }
    }

    public DSIAudioManagementListener getAudioListener() {
        return this;
    }

    public DSITTSListener getTTSListener() {
        return this;
    }

    public void sessionStarted() {
        this.logCh.log(10000000, 2033250);
        if (this.ttsManagerListener != null) {
            this.logCh.log(10000000, 2033251);
            this.ttsManagerListener.sessionStarted();
        }
        this.checkSingleSpeak();
    }

    public void sessionStopped() {
        this.logCh.log(10000000, 2033252);
        if (this.ttsManagerListener != null) {
            this.logCh.log(10000000, 2033253);
            this.ttsManagerListener.sessionStopped();
        }
    }

    public void speakingFinished() {
        this.logCh.log(10000000, 2033254);
        if (this.text != null) {
            this.logCh.log(10000000, 2033255);
            this.text = null;
            this.stopSession();
        }
        if (this.ttsManagerListener != null) {
            this.logCh.log(10000000, 2033256);
            this.ttsManagerListener.speakingFinished();
        }
    }

    public void speakingFailed() {
        this.logCh.log(10000000, 2033257);
        if (this.text != null) {
            this.logCh.log(10000000, 2033258);
            this.text = null;
            this.stopSession();
        }
        if (this.ttsManagerListener != null) {
            this.logCh.log(10000000, 2033259);
            this.ttsManagerListener.speakingFailed();
        }
    }

    public void speakingAborted() {
        this.logCh.log(10000000, 2033260);
        if (this.text != null) {
            this.logCh.log(10000000, 2033261);
            this.text = null;
            this.stopSession();
        }
        if (this.ttsManagerListener != null) {
            this.logCh.log(10000000, 2033262);
            this.ttsManagerListener.speakingAborted();
        }
    }

    public void speakingPaused() {
        this.logCh.log(10000000, 2033263);
        if (this.ttsManagerListener != null) {
            this.logCh.log(10000000, 2033264);
            this.ttsManagerListener.speakingPaused();
        }
    }

    public void resumeSpeakingPossible() {
        this.logCh.log(10000000, 2033265);
        if (this.ttsManagerListener != null) {
            this.logCh.log(10000000, 2033266);
            this.ttsManagerListener.resumeSpeakingPossible();
        }
    }

    public void stopConnection(int n) {
        if (this.audioConnectionID != n) {
            return;
        }
        this.sessionActive = false;
        this.logCh.log(10000000, 2033267, (long)this.audioConnectionID);
        if (this.text == null) {
            this.logCh.log(10000000, 2033268);
            this.stopAudioDone();
        }
        this.ttsSynchronizer.audioConnectionStopped();
        this.sessionStopped();
    }

    public void pauseConnection(int n) {
        if (this.audioConnectionID != n) {
            return;
        }
        this.logCh.log(10000000, 2033269, (long)n);
        if (this.audioConnectionPaused) {
            this.logCh.log(10000000, 2033270);
            return;
        }
        this.audioConnectionPaused = true;
        if (this.text == null) {
            this.logCh.log(10000000, 2033268);
            this.stopAudioDone();
        }
        this.ttsSynchronizer.audioConnectionStopped();
        this.speakingPaused();
    }

    public void startConnection(int n) {
        if (this.audioConnectionID != n) {
            return;
        }
        if (this.audioRequestActive || this.audioConnectionPaused) {
            try {
                this.logCh.log(10000000, 2033271, (long)n);
                this.dsiAudio.releaseConnection(5);
                this.dsiAudio.fadeToConnection(this.audioConnectionID);
                this.ttsSynchronizer.audioConnectionStarted();
            }
            catch (DSIFatalException dSIFatalException) {
                this.logCh.log(10000, "[TTSManager#startConnection] Fading to connection '" + this.audioConnectionID + "' not possible!", (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logCh.log(10000, "[TTSManager#startConnection] Fading to connection '" + this.audioConnectionID + "' not possible!", (Throwable)dSINonFatalException);
            }
        }
    }

    public void errorConnection(int n, int n2) {
        if (this.audioConnectionID != n) {
            return;
        }
        this.logCh.log(10000000, 2033272, (long)n, (long)n2);
        this.logCh.log(10000000, 2033273);
        if (this.audioRequestActive) {
            this.audioRequestActive = false;
        }
        if (this.sessionActive) {
            this.sessionActive = false;
        }
        this.logCh.log(10000000, 2033267, (long)this.audioConnectionID);
        if (this.text == null) {
            this.logCh.log(10000000, 2033268);
            this.stopAudioDone();
        }
        this.ttsSynchronizer.audioConnectionStopped();
        this.sessionStopped();
    }

    public void fadedIn(int n) {
        if (this.audioConnectionID != n) {
            this.logCh.log(10000000, 2033274, (long)n, (long)this.audioConnectionID);
            return;
        }
        this.ttsSynchronizer.audioConnectionStarted();
        if (this.audioConnectionPaused) {
            this.audioConnectionPaused = false;
            this.logCh.log(10000000, 2033275, (long)this.audioConnectionID);
            this.resumeSpeakingPossible();
        } else {
            this.sessionActive = true;
            this.audioRequestActive = false;
            this.logCh.log(10000000, 2033276, (long)this.audioConnectionID);
            this.sessionStarted();
        }
    }

    public void responseActiveConnection(int n, int n2) {
        this.logCh.log(10000000, 2033277, (long)n, (long)n2);
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
        this.logCh.log(10000000, 2033278, (long)n, (long)n2);
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033279);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033280);
            if (this.logCh.getCurrentLogThreshold() == 10000000) {
                for (int i = 0; i < stringArray.length; ++i) {
                    this.logCh.log(10000000, 2033281, (Object)stringArray[i]);
                }
            }
        } else {
            this.logCh.log(10000000, 2033282);
        }
    }

    public void updateVoiceList(String[] stringArray, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033283);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033284);
            if (this.logCh.getCurrentLogThreshold() == 10000000) {
                for (int i = 0; i < stringArray.length; ++i) {
                    this.logCh.log(10000000, 2033285, (Object)stringArray[i]);
                }
            }
        } else {
            this.logCh.log(10000000, 2033286);
        }
    }

    public void updateMinVolume(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033287);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033288, l);
        } else {
            this.logCh.log(10000000, 2033286);
        }
    }

    public void updateMaxVolume(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033289);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033290, l);
        } else {
            this.logCh.log(10000000, 2033291);
        }
    }

    public void updateMinSpeed(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033292);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033293, l);
        } else {
            this.logCh.log(10000000, 2033294);
        }
    }

    public void updateMaxSpeed(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033295);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033296, l);
        } else {
            this.logCh.log(10000000, 2033297);
        }
    }

    public void updateMinPitch(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033298);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033299, l);
        } else {
            this.logCh.log(10000000, 2033300);
        }
    }

    public void updateMaxPitch(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033301);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033302, l);
        } else {
            this.logCh.log(10000000, 2033303);
        }
    }

    public void responseSetRole(int n) {
        this.logCh.log(10000000, 2033304, (long)n);
    }

    public void responseSetLanguage(int n) {
        this.logCh.log(10000000, 2033305, (long)n);
    }

    public void responseSetVoice(int n) {
        this.logCh.log(10000000, 2033306, (long)n);
    }

    public void responseSetVolume(int n) {
        this.logCh.log(10000000, 2033307, (long)n);
    }

    public void responseSetSpeed(int n) {
        this.logCh.log(10000000, 2033308, (long)n);
    }

    public void responseSetPitch(int n) {
        this.logCh.log(10000000, 2033309, (long)n);
    }

    public void asyncException(int n, String string, int n2) {
        this.logCh.log(10000000, 2033310, (long)n);
    }

    public void updateLanguage(String string, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033311);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033312, (Object)string);
        } else {
            this.logCh.log(10000000, 2033286);
        }
    }

    public void updateVoice(String string, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033313);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033314, (Object)string);
        } else {
            this.logCh.log(10000000, 2033315);
        }
    }

    public void updateVolume(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033316);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033317, l);
        } else {
            this.logCh.log(10000000, 2033318);
        }
    }

    public void updateSpeed(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033319);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033320, l);
        } else {
            this.logCh.log(10000000, 2033321);
        }
    }

    public void updatePitch(long l, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033322);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033323, l);
        } else {
            this.logCh.log(10000000, 2033324);
        }
    }

    public void responseAudioTrigger(short s, int n) {
        this.logCh.log(10000000, 2033325, (long)s, (long)n);
        if (s == this.sourceID) {
            if (n == 0) {
                this.logCh.log(10000000, 2033326);
                this.speakingFinished();
            } else if (n == 2) {
                this.logCh.log(10000000, 2033327, (long)n);
                this.ttsSynchronizer.ttsPaused();
                this.speakingPaused();
            } else if (n == 1) {
                this.logCh.log(10000000, 2033328, (long)n);
                this.ttsSynchronizer.ttsAborted();
                this.speakingAborted();
            } else {
                this.logCh.log(10000000, 2033329, (long)n);
                this.speakingFailed();
            }
        } else {
            this.logCh.log(10000000, 2033330);
        }
    }

    public void updateAudioRequest(TTSInfo tTSInfo, int n) {
        if (n == 2) {
            this.logCh.log(10000000, 2033331);
        } else if (n == 1) {
            this.logCh.log(10000000, 2033332, (Object)tTSInfo.toString());
        } else {
            this.logCh.log(10000000, 2033333);
        }
    }

    public void updateAMAvailable(boolean bl, int n) {
    }

    private class StopTTSSynchronizer {
        private boolean audioConnectionStopped = false;

        private StopTTSSynchronizer() {
        }

        public void audioConnectionStopped() {
            TTSManager.this.logCh.log(10000000, 2033334);
            this.audioConnectionStopped = true;
        }

        public void audioConnectionStarted() {
            TTSManager.this.logCh.log(10000000, 2033335);
            this.audioConnectionStopped = false;
        }

        public void ttsAborted() {
            TTSManager.this.logCh.log(10000000, 2033336);
            if (this.audioConnectionStopped) {
                TTSManager.this.logCh.log(10000000, 2033337);
                TTSManager.this.stopAudioDone();
            } else {
                TTSManager.this.logCh.log(10000000, 2033338);
            }
        }

        public void ttsPaused() {
            TTSManager.this.logCh.log(10000000, 2033339);
            if (this.audioConnectionStopped) {
                TTSManager.this.logCh.log(10000000, 2033340);
                TTSManager.this.stopAudioDone();
            } else {
                TTSManager.this.logCh.log(10000000, 2033341);
            }
        }
    }
}

