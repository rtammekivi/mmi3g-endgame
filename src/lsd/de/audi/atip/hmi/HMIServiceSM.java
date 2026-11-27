/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi;

public interface HMIServiceSM {
    public void showScreen(int var1, int var2, boolean var3, boolean var4, int[] var5, boolean var6);

    public void showPopupScreen(int var1, int var2, int var3, int var4, boolean var5, boolean var6, int[] var7, boolean var8);

    public void removePopupScreen(int var1, int var2, int var3, boolean var4);

    public void replacePopupScreen(int var1, int var2, int var3, int var4, int var5, boolean var6, boolean var7, int[] var8, boolean var9);
}

