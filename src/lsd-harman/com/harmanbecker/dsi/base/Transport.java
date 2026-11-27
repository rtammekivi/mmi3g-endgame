/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import org.dsi.ifc.base.DSINonFatalException;

public interface Transport {
    public void open() throws DSINonFatalException;

    public void close() throws DSINonFatalException;

    public InputStream getInputStream() throws IOException;

    public OutputStream getOutputStream() throws IOException;
}

