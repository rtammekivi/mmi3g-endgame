/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.log;

import java.io.ByteArrayOutputStream;
import java.io.PrintStream;

public interface LogEntry {
    public String getChannelName();

    public Throwable getException();

    public String getFormatedTimestamp();

    public int getLevel();

    public String getMsg();

    public ByteArrayOutputStream getOutStream();

    public long getTimeStamp();

    public void closeEntry();

    public void occupyEntry();

    public String toString();

    public void print(PrintStream var1);
}

