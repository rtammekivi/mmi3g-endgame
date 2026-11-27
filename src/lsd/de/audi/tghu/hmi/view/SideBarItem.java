/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;

public interface SideBarItem {
    public static final int VISIBILITY_BOTH = 0;
    public static final int VISIBILITY_OPEN = 1;
    public static final int VISIBILITY_CLOSED = 2;

    public void keyPressed(KeyEvent var1);

    public void keyReleased(KeyEvent var1);

    public void keyTurned(WheelButtonEvent var1);

    public void itemFocused(int var1);

    public boolean isFocusable();

    public void setHighlighted(boolean var1);

    public void setOnScreen(boolean var1);

    public void setActive(boolean var1);

    public int getRightEdge();

    public void setOpacity(float var1);

    public void setVisibility(int var1);

    public int getVisibility();

    public void setClosedConsumer(boolean var1);

    public boolean isClosedConsumer();

    public void setClosedConsumerActive(boolean var1);

    public boolean isSelected();

    public void setItemID(int var1);

    public int getItemID();
}

