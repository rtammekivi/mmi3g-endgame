/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractFishcanWidget;
import de.audi.tghu.hmi.view.AbstractStatusBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.DisplayControllerWidget;
import de.audi.tghu.hmi.view.IMenuManagerAnimate;
import de.audi.tghu.hmi.view.ScreenWidget;
import java.util.HashMap;

public class AnimationEvolution
extends Animation
implements AnimationListener {
    private static final int TOTAL_STEPS_FISHCAN_MOVE = 10;
    protected int appChangeSteps;
    protected static float[][] animationParameters;
    protected static HashMap nestedParameters;
    protected static HashMap fastParameters;
    private static final float[] fishCanMovingValues;

    protected static void initializeAnimationParameters() {
        animationParameters = new float[63][6];
        AnimationEvolution.animationParameters[62][0] = 2.0f;
        AnimationEvolution.animationParameters[62][1] = 0.03f;
        AnimationEvolution.animationParameters[62][2] = 3.0f;
        AnimationEvolution.animationParameters[62][3] = 250.0f;
        AnimationEvolution.animationParameters[62][4] = 250.0f;
        AnimationEvolution.animationParameters[62][5] = 1.0f;
        AnimationEvolution.animationParameters[20][0] = 2.0f;
        AnimationEvolution.animationParameters[20][1] = 5.0f;
        AnimationEvolution.animationParameters[20][2] = 5.0f;
        AnimationEvolution.animationParameters[20][3] = 300.0f;
        AnimationEvolution.animationParameters[20][4] = 400.0f;
        AnimationEvolution.animationParameters[20][5] = 1.0f;
        AnimationEvolution.animationParameters[24][0] = 1.0f;
        AnimationEvolution.animationParameters[24][1] = 5.0f;
        AnimationEvolution.animationParameters[24][2] = 1.0f;
        AnimationEvolution.animationParameters[24][3] = 10.0f;
        AnimationEvolution.animationParameters[24][4] = 10.0f;
        AnimationEvolution.animationParameters[24][5] = 1.0f;
        AnimationEvolution.animationParameters[3][0] = 2.0f;
        AnimationEvolution.animationParameters[3][1] = 18.0f;
        AnimationEvolution.animationParameters[3][2] = 2.0f;
        AnimationEvolution.animationParameters[3][3] = 100.0f;
        AnimationEvolution.animationParameters[3][4] = 100.0f;
        AnimationEvolution.animationParameters[3][5] = 1.0f;
        AnimationEvolution.animationParameters[2][0] = 2.0f;
        AnimationEvolution.animationParameters[2][1] = 15.0f;
        AnimationEvolution.animationParameters[2][2] = 2.6f;
        AnimationEvolution.animationParameters[2][3] = 100.0f;
        AnimationEvolution.animationParameters[2][4] = 240.0f;
        AnimationEvolution.animationParameters[2][5] = 1.0f;
        AnimationEvolution.animationParameters[1][0] = 3.0f;
        AnimationEvolution.animationParameters[1][1] = 3.0f;
        AnimationEvolution.animationParameters[1][2] = 5.0f;
        AnimationEvolution.animationParameters[1][3] = 100.0f;
        AnimationEvolution.animationParameters[1][4] = 200.0f;
        AnimationEvolution.animationParameters[1][5] = 1.0f;
        AnimationEvolution.animationParameters[0][0] = 5.0f;
        AnimationEvolution.animationParameters[0][1] = 10.0f;
        AnimationEvolution.animationParameters[0][2] = 8.0f;
        AnimationEvolution.animationParameters[0][3] = 300.0f;
        AnimationEvolution.animationParameters[0][4] = 400.0f;
        AnimationEvolution.animationParameters[0][5] = 1.0f;
        AnimationEvolution.animationParameters[11][0] = 5.0f;
        AnimationEvolution.animationParameters[11][1] = 10.0f;
        AnimationEvolution.animationParameters[11][2] = 8.0f;
        AnimationEvolution.animationParameters[11][3] = 300.0f;
        AnimationEvolution.animationParameters[11][4] = 400.0f;
        AnimationEvolution.animationParameters[11][5] = 1.0f;
        AnimationEvolution.animationParameters[6][0] = 2.0f;
        AnimationEvolution.animationParameters[6][1] = 3.5f;
        AnimationEvolution.animationParameters[6][2] = 2.0f;
        AnimationEvolution.animationParameters[6][3] = 60.0f;
        AnimationEvolution.animationParameters[6][4] = 120.0f;
        AnimationEvolution.animationParameters[6][5] = 1.0f;
        AnimationEvolution.animationParameters[7][0] = 2.0f;
        AnimationEvolution.animationParameters[7][1] = 10.0f;
        AnimationEvolution.animationParameters[7][2] = 50.0f;
        AnimationEvolution.animationParameters[7][3] = 100.0f;
        AnimationEvolution.animationParameters[7][4] = 400.0f;
        AnimationEvolution.animationParameters[7][5] = 1.0f;
        AnimationEvolution.animationParameters[5][0] = 2.0f;
        AnimationEvolution.animationParameters[5][1] = 3.5f;
        AnimationEvolution.animationParameters[5][2] = 2.0f;
        AnimationEvolution.animationParameters[5][3] = 60.0f;
        AnimationEvolution.animationParameters[5][4] = 120.0f;
        AnimationEvolution.animationParameters[5][5] = 1.0f;
        AnimationEvolution.animationParameters[8][0] = 2.0f;
        AnimationEvolution.animationParameters[8][1] = 2.0f;
        AnimationEvolution.animationParameters[8][2] = 4.0f;
        AnimationEvolution.animationParameters[8][3] = 50.0f;
        AnimationEvolution.animationParameters[8][4] = 300.0f;
        AnimationEvolution.animationParameters[8][5] = 1.0f;
        AnimationEvolution.animationParameters[9][0] = 3.0f;
        AnimationEvolution.animationParameters[9][1] = 2.0f;
        AnimationEvolution.animationParameters[9][2] = 4.7f;
        AnimationEvolution.animationParameters[9][3] = 700.0f;
        AnimationEvolution.animationParameters[9][4] = 800.0f;
        AnimationEvolution.animationParameters[9][5] = 1.0f;
        AnimationEvolution.animationParameters[10][0] = 2.0f;
        AnimationEvolution.animationParameters[10][1] = 2.0f;
        AnimationEvolution.animationParameters[10][2] = 4.0f;
        AnimationEvolution.animationParameters[10][3] = 500.0f;
        AnimationEvolution.animationParameters[10][4] = 600.0f;
        AnimationEvolution.animationParameters[10][5] = 1.0f;
        AnimationEvolution.animationParameters[19][0] = 2.0f;
        AnimationEvolution.animationParameters[19][1] = 1.0f;
        AnimationEvolution.animationParameters[19][2] = 3.0f;
        AnimationEvolution.animationParameters[19][3] = 300.0f;
        AnimationEvolution.animationParameters[19][4] = 400.0f;
        AnimationEvolution.animationParameters[19][5] = 1.0f;
        AnimationEvolution.animationParameters[13][0] = 2.0f;
        AnimationEvolution.animationParameters[13][1] = 2.0f;
        AnimationEvolution.animationParameters[13][2] = 4.0f;
        AnimationEvolution.animationParameters[13][3] = 50.0f;
        AnimationEvolution.animationParameters[13][4] = 300.0f;
        AnimationEvolution.animationParameters[13][5] = 1.0f;
        AnimationEvolution.animationParameters[14][0] = 2.0f;
        AnimationEvolution.animationParameters[14][1] = 18.0f;
        AnimationEvolution.animationParameters[14][2] = 2.0f;
        AnimationEvolution.animationParameters[14][3] = 100.0f;
        AnimationEvolution.animationParameters[14][4] = 100.0f;
        AnimationEvolution.animationParameters[14][5] = 1.0f;
        AnimationEvolution.animationParameters[15][0] = 2.0f;
        AnimationEvolution.animationParameters[15][1] = 2.0f;
        AnimationEvolution.animationParameters[15][2] = 4.0f;
        AnimationEvolution.animationParameters[15][3] = 500.0f;
        AnimationEvolution.animationParameters[15][4] = 600.0f;
        AnimationEvolution.animationParameters[15][5] = 1.0f;
        AnimationEvolution.animationParameters[17][0] = 2.0f;
        AnimationEvolution.animationParameters[17][1] = 10.0f;
        AnimationEvolution.animationParameters[17][2] = 2.0f;
        AnimationEvolution.animationParameters[17][3] = 400.0f;
        AnimationEvolution.animationParameters[17][4] = 500.0f;
        AnimationEvolution.animationParameters[17][5] = 1.0f;
        AnimationEvolution.animationParameters[18][0] = 2.0f;
        AnimationEvolution.animationParameters[18][1] = 0.2f;
        AnimationEvolution.animationParameters[18][2] = 4.0f;
        AnimationEvolution.animationParameters[18][3] = 300.0f;
        AnimationEvolution.animationParameters[18][4] = 400.0f;
        AnimationEvolution.animationParameters[18][5] = 1.0f;
        AnimationEvolution.fishCanMovingValues[0] = 0.0f;
        AnimationEvolution.fishCanMovingValues[1] = -2.0f;
        AnimationEvolution.fishCanMovingValues[2] = -6.0f;
        AnimationEvolution.fishCanMovingValues[3] = -2.0f;
        AnimationEvolution.fishCanMovingValues[4] = 3.0f;
        AnimationEvolution.fishCanMovingValues[5] = 9.0f;
        AnimationEvolution.fishCanMovingValues[6] = 14.0f;
        AnimationEvolution.fishCanMovingValues[7] = 20.0f;
        AnimationEvolution.fishCanMovingValues[8] = 26.0f;
        AnimationEvolution.fishCanMovingValues[9] = 32.0f;
        AnimationEvolution.initializeNestedParameters();
        AnimationEvolution.initializeFastParameters();
    }

    private static void initializeNestedParameters() {
        float[][] fArray = new float[2][6];
        fArray[0][0] = 2.0f;
        fArray[0][1] = 10.0f;
        fArray[0][2] = 2.0f;
        fArray[0][3] = 300.0f;
        fArray[0][4] = 350.0f;
        fArray[0][5] = 1.0f;
        fArray[1][0] = 2.0f;
        fArray[1][1] = 2.0f;
        fArray[1][2] = 2.0f;
        fArray[1][3] = 100.0f;
        fArray[1][4] = 150.0f;
        fArray[1][5] = 1.0f;
        nestedParameters.put(new Integer(17), fArray);
    }

    private static void initializeFastParameters() {
        float[] fArray = new float[6];
        fArray[0] = 2.0f;
        fArray[1] = 10.0f;
        fArray[2] = 4.0f;
        fArray[3] = 100.0f;
        fArray[4] = 100.0f;
        fArray[5] = 1.0f;
        fastParameters.put(new Integer(17), fArray);
    }

    protected void initializeAnimation(float f, float[] fArray, float f2, int n, boolean bl, AbstractWidget abstractWidget) {
        this.appChangeSteps = 0;
        super.initializeAnimation(f, fArray, f2, n, bl, abstractWidget);
    }

    public void startScreenChangeAnimation(int n, boolean bl) {
        try {
            if (!this.isScreenChangeType(n)) {
                Animation.logAnimation.log(10000000, "AnimationEvolution#startScreenChangeAnimation type: %1 is not a valid screenChangeType, using fake animation instead", (long)n);
                n = 24;
            }
            this.type = n;
            this.fadeIn = bl;
            this.repaintTarget = this.controller.getWidget(5);
            this.animationStart = System.currentTimeMillis();
            if (n == 21 || n == 23) {
                this.startComplexAnimation();
            }
            if (n == 19) {
                this.startNestedSoftkeyFading();
            }
            if (n == 24) {
                this.startNestedFakeAnimation();
            }
            if (n == 20 || n == 22) {
                this.startNestedFishCanMove();
            }
        }
        catch (RuntimeException runtimeException) {
            Animation.logAnimation.log(1000, "AnimationEvolution#startScreenChangeAnimation exception occured: %1 trying to start fakeanimation", (Throwable)runtimeException);
            this.type = 24;
            this.fadeIn = bl;
            this.repaintTarget = this.controller.getWidget(5);
            this.animationStart = System.currentTimeMillis();
            this.startNestedFakeAnimation();
        }
    }

    public void animate(int n, float f) {
        if (this.type != 21 && this.type != 23) {
            super.animate(n, f);
        }
    }

    public void animationFinished(int n) {
        if (n == 24 && this.type != 24) {
            this.startScreenChangeAnimation(this.type, this.fadeIn);
        } else if (this.type == 21 || this.type == 23) {
            if (n == 19) {
                if (!this.fadeIn) {
                    this.startNestedFishCanMove();
                } else {
                    this.listener.animationFinished(this.type);
                }
            } else if (n == 20 || n == 22) {
                if (this.fadeIn) {
                    this.startNestedSoftkeyFading();
                } else {
                    this.listener.animationFinished(this.type);
                }
            }
        } else {
            super.animationFinished(n);
        }
    }

    private void prepareBackgroundFading(boolean bl) {
        ScreenWidget screenWidget = (ScreenWidget)this.controller.getWidget(5);
        DisplayControllerWidget displayControllerWidget = screenWidget.getDisplayController();
        if (displayControllerWidget != null) {
            if (bl) {
                displayControllerWidget.setOpacityOnBackgroundLayers(0.0f, true);
            }
        } else {
            Animation.logAnimation.log(10000000, "AnimationEvolution#prepareBackgroundFading no controller at screen!");
        }
    }

    private boolean needsBackgroundFading(int n) {
        switch (n) {
            case 22: {
                return true;
            }
            case 23: {
                return true;
            }
        }
        return false;
    }

    private void startComplexAnimation() {
        if (this.fadeIn) {
            this.controller.getTerminal().getHWGManager().setOpacity(0, 1.0f);
            this.controller.getTerminal().getHWGManager().setOpacity(1, 0.0f);
            this.startNestedFishCanMove();
        } else {
            this.startNestedSoftkeyFading();
        }
    }

    private void startNestedSoftkeyFading() {
        if (this.nestedAnimation == null) {
            this.nestedAnimation = this.controller.getAnimation();
            this.nestedAnimation.addListener(this);
        }
        this.nestedAnimation.startDynamicAnimation(0.0f, 5.0f, 19, !this.fadeIn, this.repaintTarget);
    }

    private void startNestedFakeAnimation() {
        ScreenWidget screenWidget;
        if (this.nestedAnimation == null) {
            this.nestedAnimation = this.controller.getAnimation();
            this.nestedAnimation.addListener(this);
        }
        if (this.fadeIn && (screenWidget = (ScreenWidget)this.controller.getWidget(5)).getScreenType() == 1) {
            this.controller.getTerminal().getHWGManager().setOpacity(0, 0.0f);
            this.controller.setHMIFadedIn(false);
        }
        this.nestedAnimation.startDynamicAnimation(40.0f, 40.0f, 24, this.fadeIn, this.repaintTarget);
    }

    private void startNestedFishCanMove() {
        if (this.nestedAnimation == null) {
            this.nestedAnimation = this.controller.getAnimation();
            this.nestedAnimation.addListener(this);
        }
        int n = this.type;
        if (this.type == 23) {
            n = 22;
        }
        if (this.type == 21) {
            n = 20;
        }
        if (this.needsBackgroundFading(this.type)) {
            this.prepareBackgroundFading(this.fadeIn);
        }
        if (this.fadeIn) {
            this.nestedAnimation.startDynamicAnimation(fishCanMovingValues[9], 0.0f, n, this.fadeIn, this.repaintTarget);
        } else {
            this.nestedAnimation.startDynamicAnimation(0.0f, fishCanMovingValues[9], n, this.fadeIn, this.repaintTarget);
        }
    }

    protected void calculateDelays() {
        if (this.type == 20 || this.type == 22) {
            float[] fArray = this.getAnimationParameters(this.type, this.nestedIndex, this.animateFast);
            float f = fArray[3];
            float f2 = fArray[4];
            this.minDelay = (int)(f - 20.0f - fArray[5]) / 10 - 1;
            this.maxDelay = (int)(f2 - 20.0f - fArray[5]) / 10 - 1;
            this.checkDelays();
            return;
        }
        if (this.type == 8) {
            this.minDelay = 70;
            this.maxDelay = 70;
            this.checkDelays();
            return;
        }
        super.calculateDelays();
    }

    private void setOpacityComboMorphing() {
        float f = this.progress;
        if (!this.fadeIn) {
            f = 1.0f - this.progress;
        }
        AbstractWidget abstractWidget = this.controller.getWidget(0);
        AbstractWidget abstractWidget2 = this.controller.getWidget(1);
        if (abstractWidget != null && abstractWidget2 != null) {
            abstractWidget2.setOpacity(f);
            abstractWidget.setOpacity(f + 0.2f);
        } else {
            Animation.logAnimation.log(10000000, "AnimationEvolution#setOpacityComboMorphing no members set to change opacity");
        }
    }

    private void doSoftkeyFading() {
        float f = this.progress;
        if (!this.fadeIn) {
            f = 1.0f - this.progress;
        }
        Animation.logAnimation.log(10000000, "AnimationEvolution#doSoftkeyFading setting opacity for standardlayer: %1", (double)f);
        this.controller.getTerminal().getHWGManager().setOpacity(0, f);
        this.controller.getTerminal().getHWGManager().setOpacity(1, 1.0f - f);
    }

    public void setScreenChangeType(int n) {
        if (this.isScreenChangeType(n)) {
            if (this.isValidScreenChangeUpgrade(n)) {
                if (!this.needsBackgroundFading(this.type) && this.needsBackgroundFading(n)) {
                    this.type = n;
                    this.prepareBackgroundFading(this.fadeIn);
                    if (this.nestedAnimation != null && this.nestedAnimation.isAnimating() && this.nestedAnimation.getType() == 20) {
                        this.nestedAnimation.changeType(22);
                    }
                } else {
                    this.type = n;
                }
            }
        } else {
            Animation.logAnimation.log(10000000, "AnimationEvolution#setScreenChangeType newType: %1 is not a valid screenChangeType", (long)n);
        }
    }

    private boolean isValidScreenChangeUpgrade(int n) {
        if (this.type == n) {
            Animation.logAnimation.log(10000000, "AnimationEvolution#isValidScreenChangeUpgrade types stay the same currenType: %1 new type: %2", (long)this.type, (long)n);
            return false;
        }
        if (this.type == 24) {
            Animation.logAnimation.log(10000000, "AnimationEvolution#isValidScreenChangeUpgrade upgrade needed from fake-animation currenType: %1  to new type: %2", (long)this.type, (long)n);
            return true;
        }
        if (this.type == 19 && (n == 21 || n == 23)) {
            Animation.logAnimation.log(10000000, "AnimationEvolution#isValidScreenChangeUpgrade upgrade needed from softkeyfading currenType: %1  to new type: %2", (long)this.type, (long)n);
            return true;
        }
        if (!this.needsBackgroundFading(this.type) && this.needsBackgroundFading(n)) {
            Animation.logAnimation.log(10000000, "AnimationEvolution#isValidScreenChangeUpgrade upgrade needed because backgroundfading needed currenType: %1  to new type: %2", (long)this.type, (long)n);
            return true;
        }
        Animation.logAnimation.log(10000000, "AnimationEvolution#isValidScreenChangeUpgrade no upgrade needed currenType: %1 new type: %2", (long)this.type, (long)n);
        return false;
    }

    private void setOpacityApplicationChange() {
        float f = this.progress;
        AbstractWidget abstractWidget = this.controller.getWidget(2);
        AbstractWidget abstractWidget2 = this.controller.getWidget(3);
        AbstractWidget abstractWidget3 = this.controller.getWidget(1);
        if (!this.fadeIn) {
            float f2 = 1.0f - this.progress;
            f = f2 * f2 * f2;
        } else {
            f = this.progress * this.progress;
        }
        if (abstractWidget != null) {
            abstractWidget.setOpacity(f);
        }
        if (abstractWidget3 != null) {
            abstractWidget3.setOpacity(f);
        }
        if (abstractWidget2 != null) {
            abstractWidget2.setOpacity(f);
        }
        int n = this.controller.getFadingWidgets().size();
        for (int i = 0; i < n; ++i) {
            ((AbstractWidget)this.controller.getFadingWidgets().get(i)).setOpacity(f);
        }
        ScreenWidget screenWidget;
        DisplayControllerWidget displayControllerWidget;
        if (this.needsBackgroundFading(this.type) && (displayControllerWidget = (screenWidget = (ScreenWidget)this.controller.getWidget(5)).getDisplayController()) != null) {
            displayControllerWidget.setOpacityOnBackgroundLayers(f, false);
        }
    }

    protected void doSpecializedAnimation() {
        switch (this.type) {
            case 0: 
            case 11: {
                this.doPageFlipAnimation();
                break;
            }
            case 20: 
            case 22: {
                ++this.appChangeSteps;
                this.setOpacityApplicationChange();
                this.moveFishcanBorders();
                break;
            }
            case 21: {
                break;
            }
            case 19: {
                this.doSoftkeyFading();
                break;
            }
            case 3: {
                this.animateListener();
                break;
            }
            case 2: {
                this.setOpacityComboMorphing();
                this.animateListener();
                break;
            }
            case 7: {
                Animation.logAnimation.log(10000000, "AnimationEvolution#doSpecializedAnimation ScreenFading not implemented yet");
                break;
            }
            case 8: {
                this.doWaitFading();
                break;
            }
            case 1: 
            case 5: 
            case 6: 
            case 9: 
            case 10: 
            case 13: 
            case 14: 
            case 15: 
            case 17: 
            case 18: 
            case 62: {
                this.animateListener();
                break;
            }
            default: {
                Animation.logAnimation.log(10000000, "AnimationEvolution#doSpecializedAnimation unknown animationtype: %1", (long)this.type);
            }
        }
    }

    protected void stopSpecializedAnimation() {
        switch (this.type) {
            case 0: {
                this.stopPageFlipAnimation();
                break;
            }
            case 19: {
                this.controller.setHMIFadedIn(this.fadeIn);
                Animation.logAnimation.log(10000000, "AnimationEvolution#stopSpecializedAnimation softkeyfading finished HMI faded in: %1", this.fadeIn);
                break;
            }
            case 11: {
                this.stopPageFlipAnimation();
                break;
            }
            case 1: {
                ((IMenuManagerAnimate)((Object)this.controller.getWidget(0))).animationStopped(1);
                break;
            }
            default: {
                Animation.logAnimation.log(10000000, "AnimationEvolution#stopSpecializedAnimation nothing special to do for type: %1", (long)this.type);
            }
        }
    }

    private void moveFishcanBorders() {
        AbstractFishcanWidget abstractFishcanWidget = (AbstractFishcanWidget)this.controller.getWidget(2);
        AbstractStatusBarWidget abstractStatusBarWidget = (AbstractStatusBarWidget)this.controller.getWidget(3);
        if (this.fadeIn) {
            if (abstractFishcanWidget != null) {
                abstractFishcanWidget.moveBorderComposites(fishCanMovingValues[10 - this.appChangeSteps]);
            }
            if (abstractStatusBarWidget != null) {
                abstractStatusBarWidget.moveStatusbar((int)fishCanMovingValues[10 - this.appChangeSteps]);
            }
        } else {
            if (abstractFishcanWidget != null) {
                abstractFishcanWidget.moveBorderComposites(fishCanMovingValues[this.appChangeSteps - 1]);
            }
            if (abstractStatusBarWidget != null) {
                abstractStatusBarWidget.moveStatusbar((int)fishCanMovingValues[this.appChangeSteps - 1]);
            }
        }
    }

    protected float calculateNewValue(float f) {
        float f2 = f;
        if (this.type == 20 || this.type == 22) {
            if (this.appChangeSteps < 0 || this.appChangeSteps >= 10) {
                Animation.logAnimation.log(10000, "AnimationEvolution#calculateNewValue appChangeSteps is out of range: %1", (long)this.appChangeSteps);
                return this.target;
            }
            if (this.fadeIn) {
                f2 = fishCanMovingValues[9 - this.appChangeSteps];
            } else {
                f2 = fishCanMovingValues[this.appChangeSteps];
            }
            return f2;
        }
        return super.calculateNewValue(f);
    }

    protected void calculateProgress() {
        switch (this.type) {
            case 20: 
            case 22: {
                this.progress = (float)this.appChangeSteps * 0.11111111f;
                break;
            }
            default: {
                super.calculateProgress();
            }
        }
    }

    public void setAnimationParameters(int n, float[] fArray) {
        if (n < 0 || n >= 32) {
            Animation.logAnimation.log(10000000, "AnimationEvolution#setAnimationParameters wrong animationType, %1", (long)n);
        } else if (fArray == null || fArray.length != 6) {
            Animation.logAnimation.log(10000000, "AnimationEvolution#setAnimationParameters incorrect parameters");
        } else {
            AnimationEvolution.animationParameters[n] = fArray;
        }
    }

    protected float[] getAnimationParameters(int n, int n2, boolean bl) {
        if (n == 22) {
            n = 20;
        }
        float[] fArray = null;
        if (bl) {
            if (fastParameters != null) {
                fArray = (float[])(Object)fastParameters.get(new Integer(n));
            }
            if (fArray == null) {
                Animation.logAnimation.log(10000000, "AnimationEvolution#getAnimationParameters for type: %1 are no fast values defined", (long)n);
                fArray = animationParameters[n];
            }
        } else if (n2 != -1) {
            float[][] fArray2;
            if (nestedParameters != null && (fArray2 = (float[][])(Object)nestedParameters.get(new Integer(n))) != null && n2 < fArray2.length) {
                fArray = fArray2[n2];
            }
            if (fArray == null) {
                Animation.logAnimation.log(10000000, "AnimationEvolution#getAnimationParameters for type: %1 are no subvalues for nestedIndex %2 defined.", (long)n, (long)n2);
                fArray = animationParameters[n];
            }
        } else {
            fArray = animationParameters[n];
        }
        return fArray;
    }

    protected String getConfigFileName() {
        return System.getProperty("animConfigEvolution");
    }

    protected void doErrorHandlingForScreenChange() {
        this.value = this.target;
        this.progress = 1.0f;
        this.appChangeSteps = 9;
        this.doSpecializedAnimation();
        this.stopSpecializedAnimation();
    }

    static {
        nestedParameters = new HashMap(32);
        fastParameters = new HashMap(32);
        fishCanMovingValues = new float[10];
        AnimationEvolution.initializeAnimationParameters();
    }
}

