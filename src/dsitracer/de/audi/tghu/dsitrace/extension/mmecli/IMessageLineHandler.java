/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.extension.mmecli;

import java.io.IOException;

public interface IMessageLineHandler {
    public void handleMessageLine(String var1);

    public void handleFlush() throws IOException;
}

