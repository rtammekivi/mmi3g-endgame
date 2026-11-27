/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.log.LogChannel;

public class CombiUtil {
    private static LogChannel logChannel;

    public static LogChannel getLogChannel() {
        return logChannel;
    }

    public static void setLogChannel(LogChannel logChannel) {
        CombiUtil.logChannel = logChannel;
    }
}

