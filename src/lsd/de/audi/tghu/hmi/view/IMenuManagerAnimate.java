/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.IMenuManager;

public interface IMenuManagerAnimate
extends IMenuManager {
    public float renderNextLine(float var1, boolean var2);

    public float renderPreviousLine(float var1, boolean var2);

    public void releaseNextLine();

    public void releasePreviousLine();

    public int getVisibleRows();

    public void animationStopped(int var1);

    public int getX();

    public int getY();

    public void setOpacity(float var1);
}

