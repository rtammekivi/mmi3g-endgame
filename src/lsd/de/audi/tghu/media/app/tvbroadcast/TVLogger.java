/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.media.app.ATIPServices;

public class TVLogger {
    public static final int DEBUG = 10000000;
    public static final int DEBUG2 = 100000000;
    public static final int INFO = 1000000;
    public static final int WARN = 100000;
    public static final int ERROR = 10000;
    public static final int CRITICAL = 1000;
    public static final String LOGCHANNEL_MAIN = "App.TV.Main";
    public static final String LOGCHANNEL_DSI = "App.TV.DSI";
    public static final String LOGCHANNEL_HMI = "App.TV.HMI";
    public static final String LOGCHANNEL_TIMER = "App.TV.Timer";
    public static final String LOGCHANNEL_STORAGE = "App.TV.Storage";
    public final LogChannel dsi;
    public final LogChannel hmi;
    public final LogChannel main;
    public final LogChannel timer;
    public final LogChannel storage;

    TVLogger() {
        LogChannelFactory logChannelFactory = ATIPServices.getLogChannelFactory();
        this.main = logChannelFactory.getLogChannel(LOGCHANNEL_MAIN);
        this.dsi = logChannelFactory.getLogChannel(LOGCHANNEL_DSI);
        this.hmi = logChannelFactory.getLogChannel(LOGCHANNEL_HMI);
        this.timer = logChannelFactory.getLogChannel(LOGCHANNEL_TIMER);
        this.storage = logChannelFactory.getLogChannel(LOGCHANNEL_STORAGE);
    }
}

