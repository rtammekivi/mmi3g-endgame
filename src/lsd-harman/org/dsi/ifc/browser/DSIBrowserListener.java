/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.browser;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.browser.Medium;

public interface DSIBrowserListener
extends DSIListener {
    public void updateBrowserState(int var1, int var2);

    public void updatePageTitle(String var1, int var2);

    public void updateActiveUrl(String var1, int var2);

    public void updateZoomFactor(int var1, int var2);

    public void updateAvailableMediaList(Medium[] var1, int var2);

    public void updateCurrMedium(int var1, int var2);

    public void updatePreference(int var1, int var2, String var3);

    public void startBrowser(int var1);

    public void updateButtonState(int var1, int var2);

    public void updateError(int var1);
}

