/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp.maptmc;

import de.audi.atip.interapp.maptmc.MapTmcMessage;

public interface MapService {
    public static final int MAP_MODE_TMC_MAP = 0;
    public static final int MAP_MODE_BREAKFAST_MAP = 1;

    public void mapEntered(int var1);

    public void mapLeft();

    public void showTmcMessage(int var1, MapTmcMessage var2);

    public void enableAutomaticRouteDiversion(boolean var1);
}

