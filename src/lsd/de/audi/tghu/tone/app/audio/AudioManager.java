/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app.audio;

import de.audi.atip.base.Framework;
import de.audi.atip.interapp.HMIAudioManagementListener;
import de.audi.atip.log.LogChannel;

public class AudioManager
implements HMIAudioManagementListener {
    private static final int LISTENERS_COUNT = 6;
    public final LogChannel lc = Framework.getLogChannel((String)"Fw.Audio");
    private final HMIAudioManagementListener[] listeners = new HMIAudioManagementListener[6];
    private final String[] names = new String[6];
    private Boolean amAvailable = null;

    private AudioManager() {
        this.names[0] = "TUNER";
        this.names[1] = "MEDIA";
        this.names[2] = "POWER";
        this.names[3] = "TIM";
        this.names[4] = "SWDL";
        this.names[5] = "PHONE";
    }

    public void register(int n, HMIAudioManagementListener hMIAudioManagementListener) {
        this.lc.log((int)1000000, (int)655686, (Object)this.getName((int)n), (Object)hMIAudioManagementListener);
        this.listeners[n] = hMIAudioManagementListener;
        if (this.amAvailable != null) {
            this.callUpdateAMAvailable((int)n);
        }
    }

    public void updateAMAvailable(boolean bl) {
        if (this.amAvailable == null || this.amAvailable.booleanValue() != bl) {
            this.lc.log((int)1000000, (int)655687, (boolean)bl);
            this.amAvailable = new Boolean((boolean)bl);
            this.callUpdateAMAvailable((int)2);
            this.callUpdateAMAvailable((int)4);
            this.callUpdateAMAvailable((int)3);
            this.callUpdateAMAvailable((int)5);
            this.callUpdateAMAvailable((int)0);
            this.callUpdateAMAvailable((int)1);
        } else {
            this.lc.log((int)1000000, (int)655688, (boolean)bl);
        }
    }

    private void callUpdateAMAvailable(int n) {
        HMIAudioManagementListener hMIAudioManagementListener = this.listeners[n];
        if (hMIAudioManagementListener != null) {
            this.lc.log((int)1000000, (int)655689, (Object)this.names[n], (Object)this.amAvailable);
            hMIAudioManagementListener.updateAMAvailable((boolean)this.amAvailable.booleanValue());
        }
    }

    private String getName(int n) {
        try {
            return this.names[n];
        }
        catch (Exception exception) {
            return "UNKNOWN_" + n;
        }
    }

    public static AudioManager getInstance() {
        return SingletonHolder.instance;
    }

    private static class SingletonHolder {
        static final AudioManager instance = new AudioManager();

        private SingletonHolder() {
        }
    }
}

