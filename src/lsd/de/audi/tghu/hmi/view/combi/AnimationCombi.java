/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.IMenuManagerAnimate;

public class AnimationCombi
extends Animation {
    protected static float[][] animationParameters;

    public void startDynamicAnimation(float f, float f2, int n, boolean bl, AbstractWidget abstractWidget) {
        switch (n) {
            case 1: {
                super.startDynamicAnimation(f, f, n, bl, abstractWidget);
                break;
            }
            case 5: {
                super.startDynamicAnimation(f, f, n, bl, abstractWidget);
                break;
            }
            case 6: {
                super.startDynamicAnimation(f, f, n, bl, abstractWidget);
                break;
            }
            case 2: {
                this.fadeIn = bl;
                this.setComboBoxState();
                abstractWidget.triggerRepaint();
                break;
            }
            case 7: {
                Animation.logAnimation.log(1000000, "AnimationClassic#startDynamicAnimation no classic animation for screen fading");
                return;
            }
            case 8: {
                Animation.logAnimation.log(1000000, "AnimationClassic#startDynamicAnimation no classic animation for cursor wait fading");
                return;
            }
            default: {
                super.startDynamicAnimation(f, f2, n, bl, abstractWidget);
            }
        }
    }

    protected void stopSpecializedAnimation() {
        switch (this.type) {
            case 0: {
                this.stopPageFlipAnimation();
                break;
            }
            case 4: {
                break;
            }
            case 3: {
                break;
            }
            case 2: {
                break;
            }
            case 1: {
                ((IMenuManagerAnimate)((Object)this.controller.getWidget(0))).animationStopped(1);
                break;
            }
            case 5: {
                break;
            }
            case 6: {
                break;
            }
            case 7: {
                break;
            }
            default: {
                Animation.logAnimation.log(10000000, "AnimationClassic#stopSpecializedAnimation unknown animationtype: %1", (long)this.type);
            }
        }
    }

    protected void doSpecializedAnimation() {
        switch (this.type) {
            case 0: {
                this.doPageFlipAnimation();
                break;
            }
            case 4: {
                this.value = this.target;
                Animation.logAnimation.log(10000000, "AnimationClassic#doSpecializedAnimation application change not implemented for classic skin");
                break;
            }
            case 3: {
                this.value = this.target;
                Animation.logAnimation.log(10000000, "AnimationClassic#doSpecializedAnimation combobox cursor animation not implemented for classic skin");
                break;
            }
            case 2: {
                this.value = this.target;
                Animation.logAnimation.log(10000000, "AnimationClassic#doSpecializedAnimation combobox morphing not implemented for classic skin");
                break;
            }
            case 1: {
                this.value = this.target;
                Animation.logAnimation.log(10000000, "AnimationClassic#doSpecializedAnimation cursorbar animation not implemented for classic skin");
                break;
            }
            case 5: {
                this.value = this.target;
                Animation.logAnimation.log(10000000, "AnimationClassic#doSpecializedAnimation no cursor animation for the speller in classic skin");
                break;
            }
            case 6: {
                this.value = this.target;
                Animation.logAnimation.log(10000000, "AnimationClassic#doSpecializedAnimation no cursor animation for the rotary in classic skin");
                break;
            }
            case 7: {
                this.value = this.target;
                Animation.logAnimation.log(10000000, "AnimationClassic#doSpecializedAnimation ScreenFading not implemented yet");
                break;
            }
            case 8: {
                break;
            }
            case 9: {
                this.animateListener();
                break;
            }
            case 10: {
                this.animateListener();
                break;
            }
            default: {
                Animation.logAnimation.log(10000000, "AnimationClassic#doSpecializedAnimation unknown animationtype: %1", (long)this.type);
            }
        }
    }

    private void setComboBoxState() {
        IMenuManagerAnimate iMenuManagerAnimate = (IMenuManagerAnimate)((Object)this.controller.getWidget(0));
        if (iMenuManagerAnimate != null) {
            iMenuManagerAnimate.comboBoxStateChanged(this.fadeIn);
        }
    }

    public void startApplicationChangeAnimation(boolean bl) {
        this.repaintTarget = this.controller.getWidget(5);
        this.startDynamicAnimation(40.0f, 40.0f, 4, bl, this.repaintTarget);
    }

    private static void initializeAnimationParameters() {
        animationParameters = new float[32][6];
        AnimationCombi.animationParameters[4][0] = 2.0f;
        AnimationCombi.animationParameters[4][1] = 5.0f;
        AnimationCombi.animationParameters[4][2] = 5.0f;
        AnimationCombi.animationParameters[4][3] = 100.0f;
        AnimationCombi.animationParameters[4][4] = 400.0f;
        AnimationCombi.animationParameters[4][5] = 1.0f;
        AnimationCombi.animationParameters[3][0] = 2.0f;
        AnimationCombi.animationParameters[3][1] = 6.0f;
        AnimationCombi.animationParameters[3][2] = 20.0f;
        AnimationCombi.animationParameters[3][3] = 100.0f;
        AnimationCombi.animationParameters[3][4] = 300.0f;
        AnimationCombi.animationParameters[3][5] = 1.0f;
        AnimationCombi.animationParameters[2][0] = 2.0f;
        AnimationCombi.animationParameters[2][1] = 40.0f;
        AnimationCombi.animationParameters[2][2] = 80.0f;
        AnimationCombi.animationParameters[2][3] = 200.0f;
        AnimationCombi.animationParameters[2][4] = 500.0f;
        AnimationCombi.animationParameters[2][5] = 1.0f;
        AnimationCombi.animationParameters[1][0] = 2.0f;
        AnimationCombi.animationParameters[1][1] = 3.0f;
        AnimationCombi.animationParameters[1][2] = 18.0f;
        AnimationCombi.animationParameters[1][3] = 100.0f;
        AnimationCombi.animationParameters[1][4] = 300.0f;
        AnimationCombi.animationParameters[1][5] = 1.0f;
        AnimationCombi.animationParameters[0][0] = 5.0f;
        AnimationCombi.animationParameters[0][1] = 10.0f;
        AnimationCombi.animationParameters[0][2] = 8.0f;
        AnimationCombi.animationParameters[0][3] = 300.0f;
        AnimationCombi.animationParameters[0][4] = 400.0f;
        AnimationCombi.animationParameters[0][5] = 1.0f;
        AnimationCombi.animationParameters[6][0] = 2.0f;
        AnimationCombi.animationParameters[6][1] = 5.0f;
        AnimationCombi.animationParameters[6][2] = 50.0f;
        AnimationCombi.animationParameters[6][3] = 100.0f;
        AnimationCombi.animationParameters[6][4] = 300.0f;
        AnimationCombi.animationParameters[6][5] = 1.0f;
        AnimationCombi.animationParameters[7][0] = 2.0f;
        AnimationCombi.animationParameters[7][1] = 5.0f;
        AnimationCombi.animationParameters[7][2] = 50.0f;
        AnimationCombi.animationParameters[7][3] = 100.0f;
        AnimationCombi.animationParameters[7][4] = 400.0f;
        AnimationCombi.animationParameters[7][5] = 1.0f;
        AnimationCombi.animationParameters[5][0] = 2.0f;
        AnimationCombi.animationParameters[5][1] = 5.0f;
        AnimationCombi.animationParameters[5][2] = 50.0f;
        AnimationCombi.animationParameters[5][3] = 100.0f;
        AnimationCombi.animationParameters[5][4] = 300.0f;
        AnimationCombi.animationParameters[5][5] = 1.0f;
        AnimationCombi.animationParameters[8][0] = 2.0f;
        AnimationCombi.animationParameters[8][1] = 2.0f;
        AnimationCombi.animationParameters[8][2] = 4.0f;
        AnimationCombi.animationParameters[8][3] = 50.0f;
        AnimationCombi.animationParameters[8][4] = 300.0f;
        AnimationCombi.animationParameters[8][5] = 1.0f;
        AnimationCombi.animationParameters[9][0] = 2.0f;
        AnimationCombi.animationParameters[9][1] = 2.0f;
        AnimationCombi.animationParameters[9][2] = 4.0f;
        AnimationCombi.animationParameters[9][3] = 1000.0f;
        AnimationCombi.animationParameters[9][4] = 1000.0f;
        AnimationCombi.animationParameters[9][5] = 1.0f;
        AnimationCombi.animationParameters[10][0] = 2.0f;
        AnimationCombi.animationParameters[10][1] = 2.0f;
        AnimationCombi.animationParameters[10][2] = 4.0f;
        AnimationCombi.animationParameters[10][3] = 500.0f;
        AnimationCombi.animationParameters[10][4] = 700.0f;
        AnimationCombi.animationParameters[10][5] = 1.0f;
    }

    public void setAnimationParameters(int n, float[] fArray) {
        if (n < 0 || n >= 32) {
            Animation.logAnimation.log(10000000, "AnimationClassic#setAnimationParameters wrong animationType, %1", (long)n);
        } else if (fArray == null || fArray.length != 6) {
            Animation.logAnimation.log(10000000, "AnimationClassic#setAnimationParameters incorrect parameters");
        } else {
            AnimationCombi.animationParameters[n] = fArray;
        }
    }

    protected float[] getAnimationParameters(int n, int n2, boolean bl) {
        return animationParameters[n];
    }

    protected String getConfigFileName() {
        return System.getProperty("animConfigCombi");
    }

    static {
        AnimationCombi.initializeAnimationParameters();
    }
}

