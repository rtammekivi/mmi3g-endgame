/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public interface MenuItem {
    public void releaseStaticComposites();

    public boolean isEnabled();

    public boolean isFocusable(int var1);

    public void setHighlighted(int var1);

    public boolean isHighlighted(int var1);

    public int getMaxNumberOfRows();

    public int getNumberOfRows();

    public int getRowsToFocus();

    public void setOnScreen(boolean var1);

    public void setPaintArea(int var1, int var2, int var3, int var4, int var5, int var6, int var7);

    public int getSelected();

    public int getSizeForTabulator(int var1);

    public boolean isVisible();

    public void setVisibleRowsPerPage(int var1);

    public void comboBoxOpened(boolean var1);

    public void connected(HMITerminalImpl var1, AbstractScreenFactory var2, boolean var3);

    public void keyPressed(KeyEvent var1, int var2);

    public void keyReleased(KeyEvent var1, int var2);

    public void keyTurned(WheelButtonEvent var1);

    public void notifyFocusedPosition(int var1);

    public void preparePageFlipAnimation(int var1);

    public void pageFlipStopped();

    public int renderNextLine(int var1, int var2, int var3, int var4);

    public int renderPreviousLine(int var1, int var2, int var3, int var4, int var5);

    public int releasePreviousLine(int var1);

    public int releaseNextLine(int var1);

    public void setOpacity(float var1);

    public boolean supportsToolTip();

    public void showToolTip(int var1, int var2, boolean var3);

    public void setWidgetID(int var1);

    public int getWidgetID();

    public boolean isEnumerable(int var1);

    public void setSDSMode(boolean var1);
}

