/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.MixedListLocationWidget;
import de.audi.tghu.hmi.view.MixedListWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import java.util.Date;

public class MixedListControllerWidget
extends AbstractWidget
implements AnimationListener {
    public static final int MIXED_LIST_ITEM_HEIGHT = 102;
    public static final int RCCI_ITEM_HEIGHT = 195;
    public static final int MIXED_LIST_ITEM_GAP = 4;
    public static final int MIXED_LIST_LOCATION_HEIGHT = 33;
    public static final int MIXED_LIST_ITEM_LOCATION_GAP = 16;
    public static final int MODE_MIXED_LIST = 0;
    public static final int MODE_RCCI = 1;
    protected static final int SCROLL_DISTANCE = 106;
    private static final int POS_CLIPPED_TOP = 0;
    private static final int POS_0 = 1;
    private static final int POS_1 = 2;
    private static final int POS_2 = 3;
    private static final int POS_CLIPPED_BOTTOM = 4;
    private Animation animation;
    private MixedListLocationWidget location;
    private MixedListWidget mixedList;
    private int[] mixedListItemPositionsY;
    private int command = -1;
    private boolean isShown = false;
    private int mode = 0;
    private static final boolean showDebugInfo = System.getProperty("debugMixedList") != null;

    public MixedListControllerWidget(int n, int n2, int n3, int n4) {
        this.setBounds(n, n2, n3, n4);
    }

    public MixedListControllerWidget() {
    }

    public void setOpacity(float f) {
        super.setOpacity(f);
        int n = 0;
        if (this.children != null) {
            n = this.children.size();
        }
        for (int i = 0; i < n; ++i) {
            if (this.children.get(i) != null) {
                ((AbstractWidget)this.children.get(i)).setOpacity(f);
            }
        }
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        int n = 0;
        if (this.children != null) {
            n = this.children.size();
        }
        for (int i = 0; i < n; ++i) {
            if (this.children.get(i) != null) {
                ((AbstractWidget)this.children.get(i)).setVisible(bl);
            }
        }
    }

    public void animate(int n, float f) {
        switch (this.command) {
            case 1: {
                this.setAnimatedX((int)f);
                this.setOpacity(this.animation.getProgress());
                break;
            }
            case 2: {
                this.setAnimatedX((int)f);
                this.setOpacity(1.0f - this.animation.getProgress());
                break;
            }
            case 7: {
                this.mixedList.setY(0, this.mixedListItemPositionsY[0] + (int)f);
                this.mixedList.setY(1, this.mixedListItemPositionsY[1] + (int)f);
                this.mixedList.setOpacity(0, this.animation.getProgress());
                this.mixedList.setOpacity(1, 1.0f - this.animation.getProgress());
                break;
            }
            case 8: {
                this.mixedList.setY(0, this.mixedListItemPositionsY[0] + (int)f);
                this.mixedList.setY(1, this.mixedListItemPositionsY[1] + (int)f);
                this.mixedList.setY(2, this.mixedListItemPositionsY[2] + (int)f);
                this.mixedList.setOpacity(0, this.animation.getProgress());
                this.mixedList.setOpacity(2, 1.0f - this.animation.getProgress());
                break;
            }
            case 9: {
                this.mixedList.setY(0, this.mixedListItemPositionsY[0] + (int)f);
                this.mixedList.setY(1, this.mixedListItemPositionsY[1] + (int)f);
                this.mixedList.setY(2, this.mixedListItemPositionsY[2] + (int)f);
                this.mixedList.setY(3, this.mixedListItemPositionsY[3] + (int)f);
                this.mixedList.setOpacity(0, this.animation.getProgress());
                this.mixedList.setOpacity(3, 1.0f - this.animation.getProgress());
                break;
            }
            case 10: {
                this.mixedList.setY(0, this.mixedListItemPositionsY[1] + (int)f);
                this.mixedList.setY(1, this.mixedListItemPositionsY[2] + (int)f);
                this.mixedList.setOpacity(0, 1.0f - this.animation.getProgress());
                this.mixedList.setOpacity(1, this.animation.getProgress());
                break;
            }
            case 11: {
                this.mixedList.setY(0, this.mixedListItemPositionsY[1] + (int)f);
                this.mixedList.setY(1, this.mixedListItemPositionsY[2] + (int)f);
                this.mixedList.setY(2, this.mixedListItemPositionsY[3] + (int)f);
                this.mixedList.setOpacity(0, 1.0f - this.animation.getProgress());
                this.mixedList.setOpacity(2, this.animation.getProgress());
                break;
            }
            case 12: {
                this.mixedList.setY(0, this.mixedListItemPositionsY[1] + (int)f);
                this.mixedList.setY(1, this.mixedListItemPositionsY[2] + (int)f);
                this.mixedList.setY(2, this.mixedListItemPositionsY[3] + (int)f);
                this.mixedList.setY(3, this.mixedListItemPositionsY[4] + (int)f);
                this.mixedList.setOpacity(0, 1.0f - this.animation.getProgress());
                this.mixedList.setOpacity(3, this.animation.getProgress());
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "MixedListControllerWidget#animate no animation for command: %1", (long)this.command);
            }
        }
    }

    public void animationFinished(int n) {
        switch (this.command) {
            case 1: {
                this.showMixedList();
                break;
            }
            case 2: {
                this.hideMixedList();
                break;
            }
            case 7: {
                this.mixedList.setOpacity(1, 0.0f);
                this.mixedList.removeItem(1);
                this.setInitialItemParameters();
                this.mixedList.setOpacity(0, 1.0f);
                break;
            }
            case 8: {
                this.mixedList.setOpacity(2, 0.0f);
                this.mixedList.removeItem(2);
                this.setInitialItemParameters();
                this.mixedList.setOpacity(0, 1.0f);
                break;
            }
            case 9: {
                this.mixedList.setOpacity(3, 0.0f);
                this.mixedList.removeItem(3);
                this.setInitialItemParameters();
                this.mixedList.setOpacity(0, 1.0f);
                break;
            }
            case 10: 
            case 11: 
            case 12: {
                this.mixedList.setOpacity(0, 0.0f);
                this.mixedList.removeItem(0);
                this.setInitialItemParameters();
                this.mixedList.setOpacity(0, 1.0f);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "MixedListControllerWidget#animationFinished no animation for command: %1", (long)this.command);
            }
        }
        this.updateMixedListItems();
        this.checkForVisibilityChange();
        ((ChoiceModelGUI)this.model).itemSelected(this.command, this.terminal.getTerminalID());
    }

    private void checkForVisibilityChange() {
        int n = this.model.getStatus();
        if (n == 1 && !this.isShown) {
            this.command = 1;
            this.startAnimation();
        } else if (n != 1 && this.isShown) {
            this.command = 2;
            this.startAnimation();
        }
    }

    private void hideMixedList() {
        this.setAnimatedX(-this.width);
        this.setOpacity(0.0f);
        this.setVisible(false);
        this.isShown = false;
    }

    private void showMixedList() {
        this.setAnimatedX(this.x);
        this.setOpacity(1.0f);
        this.setVisible(true);
        this.isShown = true;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        if (this.children != null && this.children.size() == 2) {
            this.initializeChildren();
            this.computeEndPositions();
        } else {
            AbstractWidget.logChannel.log(10000, "MixedListController#connected mixedListWidget or mixedLocationWidget missing");
        }
        if (this.animation == null) {
            this.animation = hMITerminalImpl.getAnimationController().getAnimation();
            this.animation.addListener(this);
        }
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.updateVisbilityStatus();
        if (showDebugInfo) {
            hMITerminalImpl.getStatistics().showStatistics(5, new String[]{"No modelupdate yet"}, false);
        }
        ((ChoiceModelGUI)this.model).itemSelected(((ChoiceModelGUI)this.model).getValue(), hMITerminalImpl.getTerminalID());
    }

    private void updateVisbilityStatus() {
        if (this.model != null && this.model.getModelType() == 2) {
            int n = this.model.getStatus();
            if (n == 1) {
                this.showMixedList();
            } else {
                this.hideMixedList();
            }
        } else {
            this.hideMixedList();
        }
    }

    public void disconnecting() {
        if (this.animation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.animation);
            this.animation = null;
        }
        super.disconnecting();
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.update(modelUpdateEvent);
                modelUpdateEvent.consume();
                break;
            }
            default: {
                AbstractWidget.logChannel.log(1000000, "MixedListControllerWidget#processModelUpdateEvent unhandled updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        AbstractWidget.logChannel.log(1000000, "MixedListControllerWidget#render controller itself doesn't render anything");
    }

    private void setAnimatedX(int n) {
        int n2 = 0;
        if (this.children != null) {
            n2 = this.children.size();
        }
        for (int i = 0; i < n2; ++i) {
            if (this.children.get(i) != null) {
                ((AbstractWidget)this.children.get(i)).setX(n);
            }
        }
    }

    private void setInitialItemParameters() {
        this.mixedList.setY(0, this.mixedListItemPositionsY[1]);
        this.mixedList.setY(1, this.mixedListItemPositionsY[2]);
        this.mixedList.setY(2, this.mixedListItemPositionsY[3]);
        for (int i = 0; i < 3; ++i) {
            this.mixedList.setDepthOfItem(i, 10);
        }
    }

    private void computeEndPositions() {
        if (this.mode == 0 && this.mixedListItemPositionsY == null) {
            this.mixedListItemPositionsY = new int[5];
            this.mixedListItemPositionsY[0] = this.y - 106;
            this.mixedListItemPositionsY[1] = this.y;
            this.mixedListItemPositionsY[2] = this.y + 106;
            this.mixedListItemPositionsY[3] = this.y + 212;
            this.mixedListItemPositionsY[4] = this.y + 318;
        } else if (this.mode == 1 && this.mixedListItemPositionsY == null) {
            this.mixedListItemPositionsY = new int[5];
            this.mixedListItemPositionsY[0] = 0;
            this.mixedListItemPositionsY[1] = 0;
            this.mixedListItemPositionsY[2] = 0;
            int n = 89;
            this.mixedListItemPositionsY[3] = this.y + 212 - n;
            this.mixedListItemPositionsY[4] = this.y + 318;
        }
    }

    private void initializeChildren() {
        if (this.mixedList == null || this.location == null) {
            if (((AbstractWidget)this.children.get(0)).isInstance(256)) {
                this.mixedList = (MixedListWidget)this.children.get(0);
                this.location = (MixedListLocationWidget)this.children.get(1);
            } else {
                this.mixedList = (MixedListWidget)this.children.get(1);
                this.location = (MixedListLocationWidget)this.children.get(0);
            }
            this.mixedList.setMode(this.mode);
            if (this.mode == 1) {
                this.mixedList.setBounds(this.x, this.y, this.width, this.height);
                this.location.setBounds(this.x, 500, this.width, 33);
            } else {
                this.mixedList.setBounds(this.x, this.y, this.width, this.height - 16 - 33);
                this.location.setBounds(this.x, this.y + this.height - 33, this.width, 33);
            }
        }
    }

    private void startAnimation() {
        switch (this.command) {
            case 1: {
                this.updateMixedListItems();
                this.setVisible(true);
                this.setAnimatedX(-this.width);
                this.setOpacity(0.0f);
                this.isShown = true;
                this.animation.startDynamicAnimation(-this.width, this.x, 9, true, this);
                break;
            }
            case 2: {
                this.setVisible(true);
                this.setAnimatedX(this.x);
                this.setOpacity(1.0f);
                this.isShown = false;
                this.animation.startDynamicAnimation(this.x, -this.width, 9, false, this);
                break;
            }
            case 10: {
                this.startInsertAnimation(1);
                break;
            }
            case 11: {
                this.startInsertAnimation(2);
                break;
            }
            case 12: {
                this.startInsertAnimation(3);
                break;
            }
            case 7: {
                this.startRemoveAnimation(1);
                break;
            }
            case 8: {
                this.startRemoveAnimation(2);
                break;
            }
            case 9: {
                this.startRemoveAnimation(3);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "MixedListControllerWidget#startAnimation animation for type: %1 not yet supported", (long)this.command);
            }
        }
    }

    private void startInsertAnimation(int n) {
        this.mixedList.insertItem(n, true);
        this.mixedList.setDepthOfItem(n, 11);
        int n2 = 0;
        switch (n) {
            case 1: {
                n2 = this.mixedListItemPositionsY[2];
                break;
            }
            case 2: {
                n2 = this.mixedListItemPositionsY[3];
                break;
            }
            case 3: {
                n2 = this.mixedListItemPositionsY[4];
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "MixedListControllerWidget#startInsertAnimation inserting of row %1 is not defined.", (long)n);
            }
        }
        this.mixedList.setY(n, n2);
        this.animation.startDynamicAnimation(0.0f, -106.0f, 10, false, this);
    }

    private void startRemoveAnimation(int n) {
        this.mixedList.insertItem(0, false);
        this.mixedList.setDepthOfItem(n, 11);
        this.mixedList.setY(0, this.mixedListItemPositionsY[0]);
        this.animation.startDynamicAnimation(0.0f, 106.0f, 10, false, this);
    }

    private void update(ModelUpdateEvent modelUpdateEvent) {
        if (this.model != null && this.model.getModelType() == 2) {
            int n = modelUpdateEvent.getClientData1();
            AbstractWidget.logChannel.log(10000000, "MixedListControllerWidget#update new command is: %1", (long)n);
            if (n == 0) {
                n = ((ChoiceModelGUI)this.model).getValue();
            }
            if (showDebugInfo) {
                String[] stringArray = new String[]{"model-command: " + n + " model-update: " + new Date(System.currentTimeMillis()).toString()};
                this.terminal.getStatistics().showStatistics(5, stringArray, true);
            }
            if (this.isActionNeeded(n)) {
                this.command = n;
                switch (this.command) {
                    case 2: {
                        this.startAnimation();
                        break;
                    }
                    case 1: {
                        this.startAnimation();
                        break;
                    }
                    case 7: {
                        this.startAnimation();
                        break;
                    }
                    case 8: {
                        this.startAnimation();
                        break;
                    }
                    case 9: {
                        this.startAnimation();
                        break;
                    }
                    case 10: {
                        this.startAnimation();
                        break;
                    }
                    case 11: {
                        this.startAnimation();
                        break;
                    }
                    case 12: {
                        this.startAnimation();
                        break;
                    }
                    case 3: {
                        this.updateMixedListItem(0);
                        break;
                    }
                    case 4: {
                        this.updateMixedListItem(1);
                        break;
                    }
                    case 5: {
                        this.updateMixedListItem(2);
                        break;
                    }
                    case 6: {
                        this.updateMixedListItems();
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000000, "MixedListController#update updateCommand: %1 is not supported yet", (long)this.command);
                    }
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "MixedListController#update model = %1 ", (Object)this.model);
        }
    }

    private boolean isActionNeeded(int i) {
        if (this.animation.isAnimating()) {
            return false;
        }
        if (i == 2 && !this.isShown || i == 1 && this.isShown) {
            return false;
        }
        return true;
    }

    private void updateMixedListItem(int n) {
        if (!this.animation.isAnimating()) {
            this.mixedList.update(n);
        }
    }

    private void updateMixedListItems() {
        if (!this.animation.isAnimating()) {
            for (int i = 0; i < 3; ++i) {
                this.updateMixedListItem(i);
            }
            if (showDebugInfo) {
                String[] stringArray = new String[]{"last finished command: " + this.command + " last widget update: " + new Date(System.currentTimeMillis()).toString()};
                this.terminal.getStatistics().showStatistics(5, stringArray, true);
            }
        }
    }

    public void setMode(int n) {
        this.mode = n;
    }
}

