/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import de.audi.atip.sds.SDSApplication;
import de.audi.atip.sds.SDSService;
import org.dsi.ifc.dabtuner.EnsembleInfo;

public interface ISDSHandler
extends SDSApplication {
    public void sendVEDeleteEvent(int var1);

    public void setSDSService(SDSService var1);

    public void updateTEFContent();

    public void updateTEFContent(EnsembleInfo[] var1);

    public int getType();

    public void sendPauseEvent();

    public boolean isSDSSessionActive();

    public void sendResumeEvent(boolean var1);

    public void setIgnoreSilentAbort(boolean var1);

    public void silentAbort();
}

