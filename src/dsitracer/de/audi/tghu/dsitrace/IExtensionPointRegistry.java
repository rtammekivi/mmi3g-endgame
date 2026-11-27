/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.IRunnableExtension;

public interface IExtensionPointRegistry {
    public Object getExtensionPoint(Class var1);

    public IRunnableExtension getExtension(String var1, Class var2);

    public boolean registerExtensionPoint(Class var1, Object var2);
}

