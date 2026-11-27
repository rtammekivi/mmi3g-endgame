/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;

public class Logger {
    public static final int DEBUG = 10000000;
    public static final int INFO = 1000000;
    public static final int WARN = 100000;
    public static final int ERROR = 10000;
    public static final int CRITICAL = 1000;
    public final LogChannel COMBI_DSI = this.getLogChannel("App.Combi.DSI");
    public final LogChannel COMBI_WIDGETCONNECTOR = this.getLogChannel("App.Combi.CONNECTOR");
    public final LogChannel COMBI_DRIVER = this.getLogChannel("App.Combi.DRIVER");
    public final LogChannel COMBI_BUFFER = this.getLogChannel("App.Combi.BUFFER");
    public final LogChannel COMBI_COMMANDS = this.getLogChannel("App.Combi.COMMANDS");
    private static Logger logger;

    private Logger() {
        this.COMBI_DRIVER.log(1000000, 1245208);
    }

    public static synchronized Logger getInstance() {
        if (logger == null) {
            logger = new Logger();
        }
        return logger;
    }

    public void deleteChannels() {
        Framework.getLogChannelFactory().deleteChannel("App.Combi.DSI");
        Framework.getLogChannelFactory().deleteChannel("App.Combi.DRIVER");
        Framework.getLogChannelFactory().deleteChannel("App.Combi.CONNECTOR");
        Framework.getLogChannelFactory().deleteChannel("App.Combi.BUFFER");
        Framework.getLogChannelFactory().deleteChannel("App.Combi.COMMANDS");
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

