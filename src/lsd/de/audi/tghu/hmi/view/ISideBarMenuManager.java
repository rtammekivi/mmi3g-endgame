/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.SideBarItem;

public interface ISideBarMenuManager {
    public static final int ANIMATION_STYLE_MORPHING = 0;
    public static final int ANIMATION_STYLE_SLIDING = 1;
    public static final int BEHAVIOR_DYNAMICALLY_INTERNAL = 0;
    public static final int BEHAVIOR_DYNAMICALLY_EXTERNAL = 1;
    public static final int BEHAVIOR_ALWAYS_CLOSED = 2;
    public static final int BEHAVIOR_ALWAYS_OPEN = 3;
    public static final int BEHAVIOR_ASIA = 4;
    public static final int BEHAVIOR_ASIA_EXTERNAL = 5;
    public static final int BEHAVIOR_MAX = 6;

    public void selectionChanged(SideBarItem var1);

    public void setSeparatorPositions(int[] var1, int[] var2);

    public void setItems(AbstractCursorBarWidget var1, SideBarItem[] var2, SideBarItem[] var3);

    public void itemChanged(SideBarItem var1);

    public void setOpenAnimationStyle(int var1);

    public void setOpenCloseBehavior(int var1);
}

