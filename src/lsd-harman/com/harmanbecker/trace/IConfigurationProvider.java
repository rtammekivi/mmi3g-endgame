/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.trace;

import com.harmanbecker.trace.IConfigurationListener;

public interface IConfigurationProvider {
    public void updateConfig(boolean var1);

    public void updateConfig(String var1, int var2);

    public boolean addConfigListener(IConfigurationListener var1);

    public boolean removeConfigListener(IConfigurationListener var1);
}

