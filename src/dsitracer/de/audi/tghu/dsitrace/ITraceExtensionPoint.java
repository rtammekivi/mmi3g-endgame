/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.ITraceRegistry;

public interface ITraceExtensionPoint {
    public ITraceRegistry getTraceRegistry();

    public void registerAdapter(String var1, Object var2);

    public Object getAdapter(String var1, int var2);

    public Object[] getAdapter(String var1);
}

