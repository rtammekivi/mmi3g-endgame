/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.hmi.view.IDisplayManager;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.DisplayControllerWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.MixedListControllerWidget;
import de.audi.tghu.hmi.view.NaviMapInfoTextWidget;
import de.audi.tghu.hmi.view.SideBarLeftWidget;

public class MapControllerWidget
extends DisplayControllerWidget
implements AnimationListener {
    public static final int BEHAVIOUR_EVOLUTION_EU_NAR = 0;
    public static final int BEHAVIOUR_EVOLUTION_ASIA = 1;
    private static final int FADING_IN = 0;
    private static final int FADING_OUT = 1;
    private ISideBarMenuManager leftBar = null;
    private ISideBarMenuManager rightBar = null;
    private MixedListControllerWidget mixedList = null;
    private NaviMapInfoTextWidget mapInfoText = null;
    private int currentAnimatedDisplayable = -1;
    private float currentAnimatedOpacity = 0.0f;
    private int fadingState = -1;
    private Animation animation;
    private boolean waitForAnimation = false;
    private int behaviour = 0;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.animation == null) {
            this.animation = hMITerminalImpl.getAnimationController().getAnimation();
            this.animation.addListener(this);
        }
        this.waitForAnimation = false;
    }

    public void disconnecting() {
        super.disconnecting();
        if (this.animation != null) {
            if (this.animation.isAnimating()) {
                this.animation.stopAnimation();
            }
            this.terminal.getAnimationController().releaseAnimation(this.animation);
            this.animation = null;
        }
        this.waitForAnimation = false;
        this.currentAnimatedDisplayable = -1;
        this.currentAnimatedOpacity = 1.0f;
        this.fadingState = -1;
    }

    public void setLeftSideBar(SideBarLeftWidget sideBarLeftWidget) {
        if (this.leftBar != null) {
            this.remove((AbstractWidget)((Object)this.leftBar));
        }
        this.leftBar = sideBarLeftWidget;
        this.add((AbstractWidget)((Object)this.leftBar));
    }

    public void setRightSideBar(ISideBarMenuManager iSideBarMenuManager) {
        if (this.rightBar != null) {
            this.remove((AbstractWidget)((Object)this.rightBar));
        }
        this.rightBar = iSideBarMenuManager;
        this.add((AbstractWidget)((Object)this.rightBar));
    }

    public void setTurnList(MixedListControllerWidget mixedListControllerWidget) {
        if (this.mixedList != null) {
            this.remove(this.mixedList);
        }
        this.mixedList = mixedListControllerWidget;
        this.add(this.mixedList);
    }

    public void setToolTipPopup(NaviMapInfoTextWidget naviMapInfoTextWidget) {
        if (this.mapInfoText != null) {
            this.remove(this.mapInfoText);
        }
        this.mapInfoText = naviMapInfoTextWidget;
        this.add(this.mapInfoText);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (this.fadeOutNeeded()) {
            this.doFadeOut();
        } else if (this.fadeInNeeded()) {
            this.doFadeIn();
        } else if (this.getModelContextID() != 0) {
            this.switchToModelContext();
        }
    }

    private void doFadeOut() {
        this.fadingState = 1;
        if (this.animation.isAnimating()) {
            this.animation.setTarget(0.0f);
            DisplayControllerWidget.logDisplay.log(10000000, "MapControllerWidget#doFadeOut setting new target on displayable: %1", (long)this.currentAnimatedDisplayable);
        } else {
            DisplayControllerWidget.logDisplay.log(10000000, "MapControllerWidget#doFadeOut starting fading out of displayable: %1", (long)this.currentAnimatedDisplayable);
            this.animation.startDynamicAnimation(this.getMaxOpacity(this.currentAnimatedDisplayable), 0.0f, 18, false, this);
        }
        this.waitForAnimation = true;
    }

    private boolean fadeOutNeeded() {
        if (this.behaviour == 0) {
            IDisplayManager iDisplayManager = AbstractWidget.hmiService.getDisplayManager();
            int n = iDisplayManager.getCurrentContextID(this.terminal.getTerminalID());
            int n2 = this.getModelContextID();
            DisplayControllerWidget.logDisplay.log(10000000, "MapControllerWidget#fadeOutNeeded currentContext: %1 newContext: %2 currentAnimatedDisplayable: %3", (long)n, (long)n2, (long)this.currentAnimatedDisplayable);
            if (n2 != n && this.currentAnimatedDisplayable != -1) {
                return true;
            }
        }
        return false;
    }

    private boolean fadeInNeeded() {
        if (this.behaviour == 0) {
            IDisplayManager iDisplayManager = AbstractWidget.hmiService.getDisplayManager();
            int n = iDisplayManager.getCurrentContextID(this.terminal.getTerminalID());
            int n2 = this.getModelContextID();
            if (n2 != n || this.currentAnimatedDisplayable == -1 || this.fadingState == 1) {
                switch (n2) {
                    case 7: {
                        return true;
                    }
                    case 9: {
                        return true;
                    }
                    case 8: {
                        return true;
                    }
                    case 13: {
                        return true;
                    }
                }
                return false;
            }
        }
        return false;
    }

    public void setOpacityOnBackgroundLayers(final float n, final boolean b) {
        super.backgroundOpacity = n;
        int n2;
        if (b) {
            n2 = this.getModelContextID();
        }
        else {
            n2 = AbstractWidget.hmiService.getDisplayManager().getCurrentContextID(super.terminal.getTerminalID());
        }
        DisplayControllerWidget.logDisplay.log(10000000, "DisplayControllerWidget#setOpacityOnBackgroundLayers setting opacity on backgroundlayers for context: %1", n2);
        final int[] displayables = AbstractWidget.hmiService.getDisplayManager().getDisplayables(n2);
        if (displayables != null) {
            for (int i = 0; i < displayables.length; ++i) {
                if (displayables[i] != IDisplayManager.displayableMapping[0]) {
                    if (this.currentAnimatedDisplayable == displayables[i] && this.animation.isAnimating()) {
                        if (this.currentAnimatedOpacity > n) {
                            this.animation.stopAnimation();
                            this.setOpacity(displayables[i], n);
                            this.currentAnimatedOpacity = n;
                        }
                    }
                    else {
                        this.setOpacity(displayables[i], n);
                    }
                }
            }
        }
    }

    public void switchToModelContext() {
        this.currentAnimatedDisplayable = this.getDisplayableIDForFadingIn();
        super.switchToModelContext();
    }

    private int getDisplayableIDForFadingIn() {
        int n = this.getModelContextID();
        switch (n) {
            case 7: {
                return IDisplayManager.displayableMapping[5];
            }
            case 9: {
                return IDisplayManager.displayableMapping[7];
            }
            case 8: {
                return IDisplayManager.displayableMapping[12];
            }
            case 13: {
                return IDisplayManager.displayableMapping[13];
            }
        }
        return -1;
    }

    private void doFadeIn() {
        this.fadingState = 0;
        if (this.animation.isAnimating()) {
            DisplayControllerWidget.logDisplay.log(10000000, "MapControllerWidget#doFadeIn setting new target on displayable: %1", (long)this.currentAnimatedDisplayable);
            this.animation.setTarget(this.getMaxOpacity(this.currentAnimatedDisplayable));
        } else {
            this.currentAnimatedDisplayable = this.getDisplayableIDForFadingIn();
            DisplayControllerWidget.logDisplay.log(10000000, "MapControllerWidget#doFadeIn starting fading in of displayable: %1", (long)this.currentAnimatedDisplayable);
            this.currentAnimatedOpacity = 0.0f;
            this.setOpacity(this.currentAnimatedDisplayable, this.currentAnimatedOpacity);
            if (this.getModelContextID() == 13) {
                this.handleSwitchWithLandmarkView(true);
            }
            this.switchToModelContext();
            this.animation.startDynamicAnimation(0.0f, this.getMaxOpacity(this.currentAnimatedDisplayable), 18, false, this);
        }
        this.waitForAnimation = true;
    }

    public void animate(int n, float f) {
        if (this.waitForAnimation) {
            this.currentAnimatedOpacity = f;
            this.setOpacity(this.currentAnimatedDisplayable, this.currentAnimatedOpacity);
            if (this.currentAnimatedDisplayable == IDisplayManager.displayableMapping[13] && this.mapInfoText != null) {
                this.mapInfoText.setOpacity(this.currentAnimatedOpacity);
            }
            DisplayControllerWidget.logDisplay.log(10000000, "MapControllerWidget#animate set opacity: %1 on displayable: %2", (double)(f / 100.0f), (double)this.currentAnimatedDisplayable);
        }
    }

    public void animationFinished(int n) {
        if (this.waitForAnimation) {
            DisplayControllerWidget.logDisplay.log(10000000, "MapControllerWidget#animationFinished on displayable: %1 fadingtype was: %2", (long)this.currentAnimatedDisplayable, (long)this.fadingState);
            if (this.fadeInNeeded()) {
                this.doFadeIn();
            } else {
                if (this.fadingState == 1) {
                    IDisplayManager iDisplayManager = AbstractWidget.hmiService.getDisplayManager();
                    int n2 = iDisplayManager.getCurrentContextID(this.terminal.getTerminalID());
                    if (n2 == 13) {
                        this.handleSwitchWithLandmarkView(false);
                    }
                    this.switchToModelContext();
                    this.currentAnimatedDisplayable = -1;
                    this.currentAnimatedOpacity = 0.0f;
                    this.fadingState = -1;
                }
                ((ChoiceModelGUI)this.model).itemSelected(this.getModelContextID(), this.terminal.getTerminalID());
            }
        }
    }

    private void handleSwitchWithLandmarkView(boolean bl) {
        if (bl) {
            if (this.mapInfoText != null) {
                this.mapInfoText.setVisible(true);
                this.mapInfoText.setOpacity(0.0f);
                int n = this.mapInfoText.getDisplayablePositionLandmarkX();
                int n2 = this.mapInfoText.getDisplayablePositionLandmarkY();
                int n3 = IDisplayManager.displayableMapping[13];
                this.setPosition(n3, n, n2);
            }
        } else if (this.mapInfoText != null) {
            this.mapInfoText.setVisible(false);
        }
    }

    public void setBehaviour(int n) {
        this.behaviour = n;
    }
}

