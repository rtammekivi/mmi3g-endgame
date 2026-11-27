/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.DisplayControllerWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.evolution.AnimationEvolution;

public class AnimationControllerEvolution
extends AnimationController {
    private static final boolean logScreenChange = System.getProperty("logScreenChange", "true").equals("true");
    private int computedScreenLeaveBitfield = 0;
    private int computedScreenEnterBitfield = 0;
    private int currentScreenLeaveBitfield = 0;
    private int modelledScreenLeaveBifield = 0;
    private int modelledScreenEnterBifield = 0;
    private Screen currentScreen;
    private Screen targetScreen;
    private int currentScreenType = 0;
    private int targetScreenType = 0;
    private int currentContextID = 0;
    private int targetContextID = 0;
    private static final int NO_ANIMATION = 0;
    private static final int FAKE_ANIMATION = 1;
    private static final int CROSS_FADING = 2;
    private static final int FISHCAN_MOVE = 4;
    private static final int BACKGROUND_FADING = 8;

    protected Animation createAnimation() {
        return new AnimationEvolution();
    }

    public int[] getScreenChangeTypes(int[] nArray, Screen screen, Screen screen2, int n) {
        if (!this.checkParameters(nArray, screen, screen2, n)) {
            Animation.logAnimation.log(10000, "AnimationControllerEvolution#getScreenChangeTypes invalid parameters");
            return AnimationController.noAnimationNeeded;
        }
        if (screen == null) {
            return AnimationController.noAnimationNeeded;
        }
        this.initialize(nArray, screen, screen2, n);
        int[] nArray2 = this.computeAnimationTypes();
        if (logScreenChange) {
            this.logScreenChangeEngine(nArray, screen, screen2, n, nArray2);
        }
        return nArray2;
    }

    private void initialize(int[] nArray, Screen screen, Screen screen2, int n) {
        this.currentScreen = screen;
        this.targetScreen = screen2;
        this.computedScreenLeaveBitfield = 0;
        this.computedScreenEnterBitfield = 0;
        this.currentScreenLeaveBitfield = this.computeScreenChangeBitfield(n);
        this.modelledScreenLeaveBifield = this.computeScreenChangeBitfield(nArray[0]);
        this.modelledScreenEnterBifield = this.computeScreenChangeBitfield(nArray[1]);
        this.currentScreenType = ((ScreenWidget)screen).getScreenType();
        this.targetScreenType = ((ScreenWidget)screen2).getScreenType();
        this.currentContextID = AbstractWidget.hmiService.getDisplayManager().getCurrentContextID(this.getTerminal().getTerminalID());
        this.targetContextID = 0;
        DisplayControllerWidget displayControllerWidget = ((ScreenWidget)screen2).getDisplayController();
        if (displayControllerWidget != null) {
            this.targetContextID = displayControllerWidget.getModelContextID();
        }
    }

    private void checkForCurrentScreenLeaveType() {
        if (this.currentScreenLeaveBitfield != 0) {
            if (this.currentScreen == this.targetScreen) {
                this.computedScreenLeaveBitfield = this.currentScreenLeaveBitfield;
                this.computedScreenEnterBitfield = this.currentScreenLeaveBitfield;
            }
            this.computedScreenLeaveBitfield |= this.currentScreenLeaveBitfield;
            if ((this.computedScreenLeaveBitfield & 4) > 0) {
                this.computedScreenEnterBitfield |= 4;
            }
            if (this.currentContextID == this.targetContextID && (this.computedScreenLeaveBitfield & 8) > 0) {
                this.computedScreenEnterBitfield |= 8;
            }
        }
    }

    private void checkHMIVisibilityTargetScreen() {
        if (!this.isMapScreen(this.currentScreenType) && this.isMapScreen(this.targetScreenType) || this.isAnimatedMapMapChange() || this.targetScreenType == 4) {
            this.computedScreenEnterBitfield |= 2;
        }
    }

    private boolean isAnimatedMapMapChange() {
        return this.isMapScreen(this.currentScreenType) && this.isMapScreen(this.targetScreenType) && this.modelledScreenLeaveBifield == 4 && this.modelledScreenEnterBifield == 4;
    }

    private void checkBackgroundFadeInTargetScreen() {
        if (this.currentContextID != this.targetContextID) {
            if (this.targetContextID != 0) {
                this.computedScreenEnterBitfield |= 0xC;
            }
        } else if ((this.computedScreenLeaveBitfield & 8) > 0) {
            this.computedScreenEnterBitfield |= 0xC;
        }
    }

    private void checkBackgroundFadeOutCurrentScreen() {
        if (this.currentContextID != this.targetContextID && this.currentContextID != 0) {
            this.computedScreenLeaveBitfield |= 0xC;
        }
    }

    private int[] computeAnimationTypes() {
        if (this.handleAsSameScreenType()) {
            this.changeWithSameScreenTypes();
        } else {
            this.changeWithDifferentScreenTypes();
        }
        this.checkHMIVisibilityCurrentScreen();
        this.checkForFishcanMove();
        this.checkBackgroundFadeOutCurrentScreen();
        this.checkHMIVisibilityTargetScreen();
        this.checkBackgroundFadeInTargetScreen();
        this.checkForCurrentScreenLeaveType();
        int[] nArray = new int[2];
        nArray[0] = this.computeScreenChangeType(this.computedScreenLeaveBitfield);
        nArray[1] = this.computeScreenChangeType(this.computedScreenEnterBitfield);
        return nArray;
    }

    private void checkForFishcanMove() {
        if (this.currentContextID != this.targetContextID || this.modelledScreenLeaveBifield == 4 || this.modelledScreenEnterBifield == 4) {
            this.computedScreenLeaveBitfield |= 4;
            this.computedScreenEnterBitfield |= 4;
        }
    }

    private void checkHMIVisibilityCurrentScreen() {
        if (!this.isHMIFadedIn()) {
            if (this.isMapScreen(this.currentScreenType) && this.isMapScreen(this.targetScreenType) && !this.isAnimatedMapMapChange()) {
                return;
            }
            this.computedScreenLeaveBitfield |= 2;
        }
    }

    private boolean handleAsSameScreenType() {
        if (this.currentScreenType == this.targetScreenType) {
            return true;
        }
        if (this.currentScreenType == 2 && this.targetScreenType == 3) {
            return true;
        }
        if (this.currentScreenType == 3 && this.targetScreenType == 2) {
            return true;
        }
        return false;
    }

    private void changeWithDifferentScreenTypes() {
        if (this.isMediaScreen(this.targetScreenType) || this.isMediaScreen(this.currentScreenType)) {
            this.changeDifferentScreenTypesMedia();
        } else if (this.isMapScreen(this.targetScreenType) && this.isMapScreen(this.currentScreenType)) {
            this.changeMapMap();
        } else if (this.isBrowserScreen(this.targetScreenType) && this.isBrowserScreen(this.currentScreenType)) {
            this.changeBrowserToBrowserBookmark();
        } else {
            this.computedScreenLeaveBitfield |= 4;
            this.computedScreenEnterBitfield |= 4;
        }
        if (this.targetScreenType == 5) {
            this.computedScreenEnterBitfield |= 8;
        }
        if (this.currentScreenType == 5) {
            this.computedScreenLeaveBitfield |= 8;
        }
    }

    private boolean isMediaScreen(int n) {
        return n == 3 || n == 2 || n == 6;
    }

    private boolean isMapScreen(int n) {
        return n == 1 || n == 7;
    }

    private boolean isBrowserScreen(int n) {
        return n == 4 || n == 8;
    }

    private void changeDifferentScreenTypesMedia() {
        if (this.currentScreenType == 6 || this.targetScreenType == 6) {
            this.computedScreenLeaveBitfield |= 4;
            this.computedScreenEnterBitfield |= 4;
        }
    }

    private void changeBrowserToBrowserBookmark() {
        if (this.currentScreenType == 4) {
            this.computedScreenLeaveBitfield |= 6;
            this.computedScreenEnterBitfield |= 4;
        } else {
            this.computedScreenLeaveBitfield |= 4;
            this.computedScreenEnterBitfield |= 6;
        }
    }

    private void changeWithSameScreenTypes() {
        switch (this.currentScreenType) {
            case 1: {
                this.changeMapMap();
                break;
            }
            case 4: {
                this.changeBrowserBrowser();
                break;
            }
            default: {
                Animation.logAnimation.log(10000000, "AnimationController#changeWithSameScreenTypes no special handling for screenType: %1", (long)this.currentScreenType);
            }
        }
    }

    private void changeBrowserBrowser() {
        this.computedScreenLeaveBitfield |= 0xE;
        this.computedScreenEnterBitfield |= 0xE;
    }

    private void changeMapMap() {
        if (this.modelledScreenLeaveBifield == 4 && this.modelledScreenEnterBifield == 4) {
            this.computedScreenLeaveBitfield |= 0xE;
            this.computedScreenEnterBitfield |= 0xE;
        } else {
            this.computedScreenLeaveBitfield |= 1;
            this.computedScreenEnterBitfield |= 1;
        }
    }

    protected boolean isHidingNeededForStandardComposite(ScreenWidget screenWidget) {
        int n = screenWidget.getScreenType();
        return n == 4 || n == 1 || n == 7;
    }

    private int computeScreenChangeBitfield(int n) {
        switch (n) {
            case 25: {
                return 0;
            }
            case 24: {
                return 1;
            }
            case 19: {
                return 2;
            }
            case 20: {
                return 4;
            }
            case 21: {
                return 6;
            }
            case 22: {
                return 12;
            }
            case 23: {
                return 14;
            }
        }
        return 0;
    }

    private int computeScreenChangeType(int n) {
        switch (n) {
            case 0: {
                return 25;
            }
            case 1: {
                return 24;
            }
            case 2: {
                return 19;
            }
            case 4: {
                return 20;
            }
        }
        return this.computeCompoundScreenChangeType(n);
    }

    private int computeCompoundScreenChangeType(int n) {
        if ((n & 4) > 0) {
            if ((n & 8) > 0) {
                if ((n & 2) > 0) {
                    return 23;
                }
                return 22;
            }
            if ((n & 2) > 0) {
                return 21;
            }
            Animation.logAnimation.log(10000, "AnimationController#computeCompoundScreenChangeType screenChangeBitfield: %1 is not a compoundType", (long)n);
            return 20;
        }
        if ((n & 2) > 0) {
            if ((n & 8) > 0) {
                Animation.logAnimation.log(10000, "AnimationController#computeCompoundScreenChangeType screenChangeBitfield: %1 is not a valid compound type", (long)n);
                return 23;
            }
            Animation.logAnimation.log(10000, "AnimationController#computeCompoundScreenChangeType screenChangeBitfield: %1 is not a valid compound type", (long)n);
            return 19;
        }
        Animation.logAnimation.log(10000, "AnimationController#computeCompoundScreenChangeType screenChangeBitfield: %1 is not a valid compound type", (long)n);
        return 22;
    }
}

