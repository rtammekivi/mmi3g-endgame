/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi;

public interface KbdService {
    public void setHKIlluminationOff();

    public void setSKIlluminationOff();

    public void setHKIllumination(int var1, boolean var2);

    public void setHKIlluminationExclusive(int var1, boolean var2);

    public void setSKIllumination(int var1, boolean var2);

    public void setSKIlluminationExclusive(int var1, boolean var2);

    public void setKbdServiceHandler(KbdService var1);

    public KbdService getKbdServiceHandler();
}

