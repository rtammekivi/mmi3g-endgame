/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;

public class Logger {
    public static final int DEBUG = 10000000;
    public static final int DEBUG2 = 100000000;
    public static final int INFO = 1000000;
    public static final int WARN = 100000;
    public static final int ERROR = 10000;
    public static final int CRITICAL = 1000;
    public final LogChannel app = this.getLogChannel("App.Tone.Main");
    public final LogChannel benchmark;
    public final LogChannel dsisound;
    public final LogChannel dsiaudio;
    public final LogChannel hmi = this.getLogChannel("App.Tone.HMI");

    public Logger() {
        this.dsisound = this.getLogChannel("App.Tone.DSISound");
        this.dsiaudio = this.getLogChannel("App.Tone.DSIAudio");
        this.benchmark = this.getLogChannel("Ext.Benchmark");
        this.app.log(1000000, 655607);
    }

    public boolean isDebugEnabled(LogChannel logChannel) {
        if (logChannel.getCurrentLogThreshold() < 10000000) {
            return false;
        }
        return true;
    }

    protected LogChannel getLogChannel(String string) {
        return Framework.getLogChannel(string);
    }
}

