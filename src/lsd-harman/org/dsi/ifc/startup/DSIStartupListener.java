/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.startup;

import org.dsi.ifc.base.DSIListener;

public interface DSIStartupListener
extends DSIListener {
    public void updateDomainStatus_Root(int var1, int var2);

    public void updateDomainStatus_Tuner(int var1, int var2);

    public void updateDomainStatus_Media(int var1, int var2);

    public void updateDomainStatus_Addressbook(int var1, int var2);

    public void updateDomainStatus_Phone(int var1, int var2);

    public void updateDomainStatus_Nav(int var1, int var2);

    public void updateDomainStatus_Info(int var1, int var2);

    public void updateDomainStatus_Car(int var1, int var2);

    public void updateDomainStatus_Audio(int var1, int var2);

    public void updateDomainStatus_SDS(int var1, int var2);

    public void updateDomainStatus_SWDL(int var1, int var2);

    public void updateDomainStatus_EarlyApps(int var1, int var2);

    public void updateDomainStatus_PostStartup(int var1, int var2);

    public void startDomain(int var1, int var2);
}

