/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import java.util.Properties;

public interface IRunnableExtension {
    public void start(IExtensionPointRegistry var1, Properties var2) throws Exception;

    public void stop(IExtensionPointRegistry var1) throws Exception;
}

