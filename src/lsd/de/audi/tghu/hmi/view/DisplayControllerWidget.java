/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.IDisplayManager;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.RedrawContext;

public class DisplayControllerWidget
extends AbstractWidget {
    protected int[][] positionsOfDisplayables;
    protected int[][] maxOpacities;
    protected boolean displayablesPositioned = false;
    protected boolean[] maxOpacitiesSet;
    private int previousCompositeID = -1;
    protected static LogChannel logDisplay = null;
    protected float backgroundOpacity = 1.0f;

    public DisplayControllerWidget() {
        if (logDisplay == null) {
            logDisplay = Framework.getLogChannel("Fw.Display");
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.positionsOfDisplayables != null && !this.displayablesPositioned) {
            this.positionDisplayables();
        }
        if (this.maxOpacities != null && this.maxOpacitiesSet != null) {
            this.setMaxOpacities();
        }
    }

    private void setMaxOpacities() {
        for (int i = 0; i < this.maxOpacities.length; ++i) {
            if (!this.maxOpacitiesSet[i]) {
                logDisplay.log(10000000, "DisplayControllerWidget#setMaxOpacities setting maxOpacity %1 for displayable %2 ", (long)this.maxOpacities[i][1], (long)this.maxOpacities[i][0]);
                this.setOpacity(this.maxOpacities[i][0], (float)this.maxOpacities[i][1] / 100.0f);
                this.maxOpacitiesSet[i] = true;
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        this.previousCompositeID = redrawContext.getCompositeID();
        redrawContext.setCompositeID(1);
    }

    protected void afterPaint(RedrawContext redrawContext) {
        if (this.previousCompositeID != -1) {
            redrawContext.setCompositeID(this.previousCompositeID);
        } else {
            logDisplay.log(10000, "MapControllerWidgetEvolution#afterPaint no previous composite ID to set - setting SCREEN_STANDARD composite ID");
            redrawContext.setCompositeID(0);
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        logDisplay.log(10000000, "DisplayControllerWidget#processModelUpdateEvent");
        this.setOpacityOnBackgroundLayers(this.backgroundOpacity, true);
        this.switchToModelContext();
        this.terminal.getHWGManager().updateBackground();
    }

    protected void positionDisplayables() {
        for (int i = 0; i < this.positionsOfDisplayables.length; ++i) {
            if (this.positionsOfDisplayables[i].length == 3) {
                this.setPosition(this.positionsOfDisplayables[i][0], this.positionsOfDisplayables[i][1], this.positionsOfDisplayables[i][2]);
                continue;
            }
            logDisplay.log(10000000, "DisplayControllerWidget#positionDisplayables length of array != 3");
        }
        this.displayablesPositioned = true;
    }

    public void switchToModelContext() {
        logDisplay.log(10000000, "DisplayControllerWidget#switchToModelContext context: %1", (long)this.getModelContextID());
        AbstractWidget.hmiService.getDisplayManager().switchContext(this.getModelContextID(), this.terminal.getTerminalID());
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public void setOpacity(int n, float f) {
        if (this.maxOpacities != null) {
            float f2 = this.getMaxOpacity(n);
            int n2 = this.getMaxOpacityIndex(n);
            if (f2 < f && n2 < this.maxOpacitiesSet.length) {
                if (!this.maxOpacitiesSet[n2]) {
                    logDisplay.log(10000000, "DisplayControllerWidget#setOpacity maxOpacity for displayable %1 is %2 ", (double)n, (double)(f2 * 100.0f));
                    f = f2;
                    this.maxOpacitiesSet[n2] = true;
                } else {
                    return;
                }
            } else if (this.maxOpacitiesSet != null && n2 < this.maxOpacitiesSet.length && this.maxOpacitiesSet[n2]) {
                this.maxOpacitiesSet[n2] = false;
            }
        }
        logDisplay.log(10000000, "DisplayControllerWidget#setOpacity displayable: %1, opacity: %2", (double)n, (double)f);
        AbstractWidget.hmiService.getDisplayManager().setOpacity(n, this.terminal.getTerminalID(), (int)(f * 100.0f));
    }

    private int getMaxOpacityIndex(int n) {
        int n2;
        for (n2 = 0; n2 < this.maxOpacities.length; ++n2) {
            if (n == this.maxOpacities[n2][0]) {
                break;
            }
        }
        return n2;
    }

    protected float getMaxOpacity(int n) {
        float f = 1.0f;
        if (this.maxOpacities != null) {
            for (int i = 0; i < this.maxOpacities.length; ++i) {
                if (n == this.maxOpacities[i][0]) {
                    f = (float)this.maxOpacities[i][1] / 100.0f;
                    break;
                }
            }
        }
        return f;
    }

    public void setOpacityOnBackgroundLayers(final float backgroundOpacity, final boolean b) {
        this.backgroundOpacity = backgroundOpacity;
        int n;
        if (b) {
            n = this.getModelContextID();
        }
        else {
            n = AbstractWidget.hmiService.getDisplayManager().getCurrentContextID(super.terminal.getTerminalID());
        }
        DisplayControllerWidget.logDisplay.log(10000000, "DisplayControllerWidget#setOpacityOnBackgroundLayers setting opacity on backgroundlayers for context: %1", n);
        final int[] displayables = AbstractWidget.hmiService.getDisplayManager().getDisplayables(n);
        if (displayables != null) {
            for (int i = 0; i < displayables.length; ++i) {
                if (displayables[i] != IDisplayManager.displayableMapping[0]) {
                    this.setOpacity(displayables[i], backgroundOpacity);
                }
            }
        }
    }

    public void fadeBackgroundLayers(final int n, final int n2) {
        final IDisplayManager displayManager = AbstractWidget.hmiService.getDisplayManager();
        final int currentContextID = displayManager.getCurrentContextID(super.terminal.getTerminalID());
        final int[] displayables = displayManager.getDisplayables(currentContextID);
        if (displayables != null) {
            DisplayControllerWidget.logDisplay.log(10000000, "DisplayControllerWidget#fadeBackgroundLayers context with id: %1 consists of: %2 displayables", currentContextID, displayables.length);
            for (int i = 0; i < displayables.length; ++i) {
                if (displayables[i] != IDisplayManager.displayableMapping[0]) {
                    DisplayControllerWidget.logDisplay.log(10000000, "DisplayControllerWidget#fadeBackgroundLayers fading displayable: %1 to opacity: %2 in: %3 ms", displayables[i], n, n2);
                    displayManager.fadeToOpacity(displayables[i], super.terminal.getTerminalID(), n, n2);
                }
            }
        }
    }

    public int getModelContextID() {
        HMIModel hMIModel;
        if (this.model != null) {
            return ((ChoiceModelGUI)this.model).getValue();
        }
        if (this.modelID > 0 && (hMIModel = AbstractWidget.hmiService.getModel(this.modelID)) != null) {
            logDisplay.log(10000000, "DisplayControllerWidget#getContextID returning explictely fetched model !!!!! ID = %1", (long)this.modelID);
            return ((ChoiceModelGUI)((Object)hMIModel)).getValue();
        }
        logDisplay.log(10000000, "DisplayControllerWidget#getContextID no model present, returning CONTEXT.HMI");
        return 0;
    }

    public void setPosition(int n, int n2, int n3) {
        logDisplay.log(10000000, "DisplayControllerWidget#setPosition displayable: %1, xPos: %2, yPos %3", (long)n, (long)n2, (long)n3);
        AbstractWidget.hmiService.getDisplayManager().setPosition(n, this.terminal.getTerminalID(), n2, n3);
    }

    public void setDisplayablePositions(int[][] nArray) {
        this.positionsOfDisplayables = nArray;
    }

    public void disconnecting() {
        super.disconnecting();
        if (this.maxOpacitiesSet != null) {
            for (int i = 0; i < this.maxOpacitiesSet.length; ++i) {
                this.maxOpacitiesSet[i] = false;
            }
        }
        this.backgroundOpacity = 1.0f;
    }

    public void setMaxOpacities(int[][] nArray) {
        this.maxOpacities = nArray;
        if (nArray != null && nArray.length > 0 && nArray[0].length == 2) {
            this.maxOpacitiesSet = new boolean[nArray.length];
        } else {
            nArray = null;
            logDisplay.log(10000, "DisplayControllerWidget#setMaxOpacities maxOpacities doesn't have right dimensions");
        }
    }
}

