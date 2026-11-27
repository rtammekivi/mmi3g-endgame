/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.media.app.ATIPServices;

public class Logger {
    public static final int BENCHMARK_STATE = 100000;
    public static final int UNEXPECTED_ERROR = 1000;
    public static final int INIT_ERROR = 10000;
    public static final int INIT_WARNING = 100000;
    public static final int INIT_INFO = 10000000;
    public static final int STORAGE_ERROR = 10000;
    public static final int STORAGE_INFO = 10000000;
    public static final int DATA_ERROR = 10000;
    public static final int DATA_ACCESS_ERROR = 10000;
    public static final int UNSUPPORTED_TYPE = 10000;
    public static final int CONTROL_INFO = 1000000;
    public static final int CONTROL_ERROR = 1000;
    public static final int AUDIO_INFO = 1000000;
    public static final int AUDIO_CONN_REGISTRATION = 1000000;
    public static final int AUDIO_CONN_REGISTRATION_MISSING = 100000;
    public static final int POWER_INFO = 1000000;
    public static final int INFO = 1000000;
    public static final int STATE_INFO = 1000000;
    public static final int HMI_BTN_EVENT = 10000000;
    public static final int HMI_UNEXPECTED_BTN_EVENT = 100000;
    public static final int HMI_UNEXPECTED_VALUE = 10000;
    public static final int HMI_DATA_INFO = 10000000;
    public static final int SDS_INIT_INFO = 10000000;
    public static final int SDS_EVENT = 10000000;
    public static final int SDS_INVALID_EVENT = 100000;
    public static final int SDS_UNEXPECTED_EVENT = 100000;
    public static final int SDS_PARAMETER_ERROR = 10000;
    public static final int SDS_CALL_FAILED = 10000;
    public static final int SM_ACTION_CALLED = 1000000;
    public static final int SM_EVENT_TRIGGER = 1000000;
    public static final int DSI_SERVICE_ERROR = 10000000;
    public static final int DSI_SERVICE_MISSING = 100000;
    public static final int DSI_INIT_INFO = 10000000;
    public static final int DSI_INIT_ERROR = 10000000;
    public static final int DSI_CALL_INFO = 10000000;
    public static final int DSI_CALL_ERROR = 10000;
    public static final int DSI_EVENT_INFO = 10000000;
    public static final int DSI_ATTRIBUTE_INVALID = 10000000;
    public static final int DSI_EXCEPTION = 10000;
    public static final int DSI_DATA = 100000000;
    public static final int DSI_DATA_ERROR = 10000;
    public static final int DSI_ERROR = 10000;
    public static final int DEBUG = 10000000;
    public static final int DEBUG2 = 100000000;
    public static final int WARN = 100000;
    public static final int ERROR = 10000;
    public static final int CRITICAL = 1000;
    private static final String LOG_CH_BENCHMARK = "Ext.Benchmark";
    private static final String LOG_CH_MEDIA = "App.Media.Main";
    private static final String LOG_CH_HMI = "App.Media.HMI";
    private static final String LOG_CH_SDS = "App.Media.SDS";
    private static final String LOG_CH_SM = "App.Media.SM";
    private static final String LOG_CH_DSI = "App.Media.DSI";
    private static final String LOG_CH_DSI_PERIODIC = "App.Media.DSI.periodic";
    private static final String LOG_CH_DISPLAY = "App.Media.Display";
    private static final String LOG_CH_AUDIO = "App.Media.Audio";
    private static final String LOG_CH_AV = "App.Media.AV";
    public LogChannel benchmark;
    public LogChannel dsi;
    public LogChannel dsiPeriodic;
    public LogChannel hmi;
    public LogChannel sds;
    public LogChannel main;
    public LogChannel sm;
    public LogChannel display;
    public LogChannel audio;
    public LogChannel av;
    private LogChannelFactory logChFactory = ATIPServices.getLogChannelFactory();

    public Logger() {
        this.initLogChannels();
    }

    private void initLogChannels() {
        this.benchmark = this.logChFactory.getLogChannel(LOG_CH_BENCHMARK);
        this.main = this.logChFactory.getLogChannel(LOG_CH_MEDIA);
        this.hmi = this.logChFactory.getLogChannel(LOG_CH_HMI);
        this.sds = this.logChFactory.getLogChannel(LOG_CH_SDS);
        this.sm = this.logChFactory.getLogChannel(LOG_CH_SM);
        this.dsi = this.logChFactory.getLogChannel(LOG_CH_DSI);
        this.dsiPeriodic = this.logChFactory.getLogChannel(LOG_CH_DSI_PERIODIC);
        this.display = this.logChFactory.getLogChannel(LOG_CH_DISPLAY);
        this.audio = this.logChFactory.getLogChannel(LOG_CH_AUDIO);
        this.av = this.logChFactory.getLogChannel(LOG_CH_AV);
        this.main.log(10000000, 131135);
    }

    public boolean isDebugEnabled(LogChannel logChannel) {
        if (logChannel.getCurrentLogThreshold() < 10000000) {
            return false;
        }
        return true;
    }
}

