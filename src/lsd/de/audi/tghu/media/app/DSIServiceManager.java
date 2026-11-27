/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.interapp.HMIAudioManagementListener;
import org.dsi.ifc.base.DSIListener;

public interface DSIServiceManager {
    public void registerDSIListener(String var1, int var2, DSIListener var3);

    public void registerHMIAudioManagementListener(HMIAudioManagementListener var1);
}

