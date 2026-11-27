/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import java.io.IOException;
import java.io.OutputStream;
import java.io.Writer;

public interface ITraceEvent {
    public void writeTo(Writer var1, String var2) throws IOException;

    public void writeBytesTo(OutputStream var1) throws IOException;

    public void getChars(char[] var1, int var2);

    public int length();
}

