/*
 * Decompiled with CFR 0.152.
 */
package de.audi.commons.tools;

import java.io.IOException;

public interface TokenReaderIFC {
    public boolean ready() throws IOException;

    public String[] readTokens() throws IOException;

    public String getFileName();

    public int getCurrentLine();

    public String getToken(int var1);

    public void setReReadLastLine();
}

