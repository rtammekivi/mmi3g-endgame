/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.tghu.settings.app.LanguageProcessor;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tts.DSITTSListener;
import org.dsi.ifc.tts.TTSInfo;

public class TTSListener
implements DSITTSListener {
    LanguageProcessor languageProcessor;
    short[] attributes = new short[]{2, 7};

    public void setDSIValue(int n) {
    }

    public TTSListener(LanguageProcessor languageProcessor) {
        this.languageProcessor = languageProcessor;
        this.createTTSListener();
    }

    void createTTSListener() {
        if (this.languageProcessor.dsiTTS != null) {
            try {
                this.languageProcessor.dsiTTS.setNotification(this.attributes, (DSIListener)this);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.languageProcessor.logMain.log(10000000, 721006);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.languageProcessor.logMain.log(10000000, 721007);
                dSIFatalException.printStackTrace();
            }
            this.languageProcessor.logMain.log(10000000, 721119);
        } else {
            this.languageProcessor.logMain.log(10000000, 721120);
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateAudioRequest(TTSInfo tTSInfo, int n) {
    }

    public void updateVoice(String string, int n) {
    }

    public void updateVolume(long l, int n) {
    }

    public void updateSpeed(long l, int n) {
    }

    public void updatePitch(long l, int n) {
    }

    public void updateLanguageList(String[] stringArray, int n) {
    }

    public void updateLanguage(String string, int n) {
        this.languageProcessor.logDSI.log(1000000, 721121, (Object)string, (long)n);
        if (n != 1) {
            this.languageProcessor.logDSI.log(1000000, 721011);
            return;
        }
        this.languageProcessor.currentTTSLanguage = string;
        this.languageProcessor.languageChanged();
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
        this.languageProcessor.logDSI.log(1000000, 721122, (Object)stringArray, (long)n);
        if (n != 1) {
            this.languageProcessor.logDSI.log(1000000, 721011);
            return;
        }
        for (int i = 0; i < stringArray.length; ++i) {
            this.languageProcessor.logDSI.log(1000000, 721123, (Object)stringArray[i]);
        }
        this.languageProcessor.availableTTSLanguages = stringArray;
    }

    public void updateVoiceList(String[] stringArray, int n) {
        if (n != 1) {
            return;
        }
        this.languageProcessor.logDSI.log(1000000, 721124, (Object)stringArray);
    }

    public void updateMinVolume(long l, int n) {
    }

    public void updateMaxVolume(long l, int n) {
    }

    public void updateMinSpeed(long l, int n) {
    }

    public void updateMaxSpeed(long l, int n) {
    }

    public void updateMinPitch(long l, int n) {
    }

    public void updateMaxPitch(long l, int n) {
    }

    public void responseSetRole(int n) {
    }

    public void responseAudioTrigger(short s, int n) {
    }

    public void responseSetLanguage(int n) {
        this.languageProcessor.logDSI.log(1000000, 721125, (long)n);
    }

    public void responseSetVoice(int n) {
    }

    public void responseSetVolume(int n) {
    }

    public void responseSetSpeed(int n) {
    }

    public void responseSetPitch(int n) {
    }
}

