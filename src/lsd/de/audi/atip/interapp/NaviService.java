/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp;

public interface NaviService {
    public static final String NAVI_SERVICE_NAME = "AppNavi";

    public int computeRelativeDirection(int var1, int var2);

    public int computeRelativeAirDistance(int var1, int var2);
}

