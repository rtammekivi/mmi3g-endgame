/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.combi.AnimationCombi;

public class AnimationControllerCombi
extends AnimationController {
    protected Animation createAnimation() {
        return new AnimationCombi();
    }

    public int[] getScreenChangeTypes(int[] nArray, Screen screen, Screen screen2, int n) {
        return AnimationController.noAnimationNeeded;
    }

    protected boolean isHidingNeededForStandardComposite(ScreenWidget screenWidget) {
        return false;
    }
}

