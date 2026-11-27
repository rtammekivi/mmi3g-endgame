/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.waveplayer;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;

public class ATIPServices {
    private static LogChannelFactory lcFactory;

    public static void init(LogChannelFactory logChannelFactory) {
        lcFactory = logChannelFactory;
    }

    static LogChannel getLogChannel(String string) {
        return lcFactory.getLogChannel(string);
    }

    static {
        ATIPServices.init(Framework.getLogChannelFactory());
    }
}

