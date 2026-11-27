/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.log;

import de.audi.atip.util.ByteArrayData;
import java.io.InputStream;

public interface MessageFactory {
    public String getTemplate(int var1);

    public void registerTemplates(int var1, ByteArrayData var2);

    public void initLogMessagesFromData(InputStream var1, int var2, String var3);

    public void initLogMessagesFromProperties(InputStream var1, int var2);
}

