/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.view;

import de.audi.atip.hmi.view.IAnimation;
import de.audi.atip.hmi.view.Screen;

public interface IAnimationController {
    public IAnimation getIAnimation();

    public void releaseAnimation(IAnimation var1);

    public int[] getScreenChangeTypes(int[] var1, Screen var2, Screen var3, int var4);
}

