/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.swdl;

import de.audi.atip.swdl.CustomerUpdateModelAccess;

public interface CustomerUpdate {
    public void startLanguageChange(String var1);

    public void finishLangChangeDownload();

    public void initCustomerUpdate(CustomerUpdateModelAccess var1, int var2, int var3, boolean var4);

    public void abortProgress();

    public void abortProgressError();

    public void abortProgressInterrupt();

    public void abortSelection();

    public void leaveCustomerUpdate();

    public void readyForCustomerUpdate();
}

