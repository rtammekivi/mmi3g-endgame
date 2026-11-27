/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public interface DSIChannel {
    public static final int CHANNELSTATE_UNKNOWN = 0;
    public static final int CHANNELSTATE_INACTIVE = 1;
    public static final int CHANNELSTATE_STARTING = 2;
    public static final int CHANNELSTATE_STARTED = 3;
    public static final int CHANNELSTATE_RUNNING = 4;
    public static final int CHANNELSTATE_INTERRUPTING = 5;
    public static final int CHANNELSTATE_INTERRUPTED = 6;
    public static final int CHANNELSTATE_ERROR = 7;
    public static final int CHANNELSTATE_LAST = 8;
    public static final int NOTIFYTYPE_RECEIPT = 1;

    public void start();

    public void run();

    public void interrupt();

    public void sendStream(DSIStream var1) throws DSIFatalException, DSINonFatalException;

    public int getChannelState();

    public void setChannelState(int var1);

    public String getDiagnosticValues();
}

