/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.intercommunication.RouteSelectionConstants;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractSideBarMenuWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarDistanceWidget;
import de.audi.tghu.hmi.view.SideBarItem;
import java.util.Date;

public class SideBarRouteSelectWidget
extends AbstractWidget
implements SideBarItem,
RouteSelectionConstants {
    private static final int[] prioCellPosMapping = new int[6];
    private static final int[] prioBitmapPosMapping = new int[6];
    private int selectionNumber = 1;
    private ChoiceImageCellWidget[] routeImages;
    private SideBarDistanceWidget distance;
    private int parentCompositeID = 0;
    private boolean isFocusable = false;

    public int getItemID() {
        return 0;
    }

    public int getRightEdge() {
        return 0;
    }

    public int getVisibility() {
        return 0;
    }

    public boolean isClosedConsumer() {
        return false;
    }

    public boolean isFocusable() {
        return this.isFocusable;
    }

    public boolean isSelected() {
        return false;
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (this.model != null && this.isFocusable && this.hasState(36) && keyEvent.getKeyCode() == 17) {
            ((ListModelGUI)((Object)this.model)).itemSelected(this.selectionNumber - 1, this.terminal.getTerminalID());
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (((AbstractSideBarMenuWidget)this.parent).getOpenCloseBehavior() == 5) {
            this.keyPressed(keyEvent);
        }
    }

    public void itemFocused(int n) {
        if (this.isFocusable && this.model != null && n != -1) {
            ((ListModelGUI)((Object)this.model)).itemFocused(this.selectionNumber - 1, this.terminal.getTerminalID());
        }
    }

    public void setClosedConsumer(boolean bl) {
    }

    public void setClosedConsumerActive(boolean bl) {
    }

    public void setItemID(int n) {
    }

    public void setVisibility(int n) {
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            if (this.composites[0] == null) {
                this.composites[0] = this.terminal.getHWGManager().getComposite(this.width, this.height);
                this.parentCompositeID = redrawContext.getCompositeID();
                this.compositeID = this.terminal.getHWGManager().registerContainerComposite(this.parentCompositeID, this.composites[0], 40);
            }
            this.composites[0].setPosition(this.x, this.y);
            this.composites[0].setOpacity(this.opacity);
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.routeImages == null) {
            this.routeImages = new ChoiceImageCellWidget[3];
            for (int i = 0; i < this.routeImages.length; ++i) {
                this.routeImages[i] = hMITerminalImpl.getCellFactory().getChoiceImageCell();
                this.routeImages[i].setBitmaps(this.bitmapIndices);
                this.routeImages[i].setStandardComposite(this.composites, this.compositeDirty, 0);
                this.routeImages[i].setBounds(110, i * 40, 40, 42);
                this.routeImages[i].setValue(0);
                this.add(this.routeImages[i]);
            }
        }
        this.updateValue();
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    private void setElementsDirty(boolean bl) {
        if (this.distance != null) {
            this.distance.setInvalid(bl);
        }
        for (int i = 0; i < this.routeImages.length; ++i) {
            this.routeImages[i].setInvalid(bl);
        }
        this.setCompositesDirty(bl);
    }

    public void disconnecting() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[0] != null) {
            hWGManager.deRegisterContainerComposite(this.parentCompositeID, this.compositeID);
            this.composites[0].clearDrawables();
            hWGManager.destroyDrawable(this.composites[0]);
            this.composites[0] = null;
        }
        if (this.routeImages != null) {
            AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
            for (int i = 0; i < this.routeImages.length; ++i) {
                if (this.routeImages[i] != null) {
                    abstractCellFactory.releaseCell(this.routeImages[i]);
                    this.remove(this.routeImages[i]);
                    this.routeImages[i] = null;
                }
            }
            this.routeImages = null;
        }
        super.disconnecting();
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 4) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: 
                case 14: 
                case 16: {
                    if (this.model != null) {
                        this.updateValue();
                        ((ISideBarMenuManager)((Object)this.parent)).itemChanged(this);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "SideBarRouteSelectWidget#processModelUpdateEvent no model connected but updateEvent received");
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "SideBarRouteSelectWidget#processModelUpdateEvent nothing to do for updateType: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    private void updateValue() {
        if (this.model != null) {
            ListCell[] listCellArray = new ListCell[((ListModelGUI)((Object)this.model)).getMaxColumns()];
            if (((ListModelGUI)((Object)this.model)).getRow(this.selectionNumber - 1, listCellArray)) {
                this.computeSelectedImages(listCellArray);
                long l = ((LongListCell)listCellArray[1]).getValue();
                int n = ((IntegerListCell)listCellArray[0]).getValue();
                if (n <= 0) {
                    this.isFocusable = false;
                } else {
                    this.isFocusable = true;
                }
                if (this.distance != null) {
                    if (this.isFocusable) {
                        float f = (float)((IntegerListCell)listCellArray[0]).getValue() / 1000.0f;
                        Distance distance = new Distance(f, 1);
                        this.distance.setDistance(distance);
                        DateMetric dateMetric = new DateMetric(new Date(l), 1);
                        this.distance.setTime(dateMetric);
                    } else {
                        this.distance.setDistance(null);
                        this.distance.setTime(null);
                    }
                    this.distance.setVisible(true);
                }
                this.setElementsDirty(true);
            } else {
                AbstractWidget.logChannel.log(10000000, "SideBarRouteSelectWidget#updateValue couldn't get row: %1", (long)(this.selectionNumber - 1));
                if (this.composites[0] != null) {
                    this.composites[0].clearDrawables();
                }
                if (this.distance != null) {
                    this.distance.setVisible(false);
                }
                this.setElementsDirty(false);
            }
        }
    }

    private void computeSelectedImages(ListCell[] listCellArray) {
        int n2 = 0;
        int n;
        for (n = 0; n < prioCellPosMapping.length; ++n) {
            if (((IntegerListCell)listCellArray[prioCellPosMapping[n]]).getValue() == 1) {
                this.routeImages[n2].setValue(prioBitmapPosMapping[n] + 1);
                if (++n2 >= 3) break;
            }
        }
        if (n2 < 3) {
            for (n = 0; n < prioCellPosMapping.length; ++n) {
                if (((IntegerListCell)listCellArray[prioCellPosMapping[n]]).getValue() == 0) {
                    this.routeImages[n2].setValue(prioBitmapPosMapping[n]);
                    if (++n2 >= 3) break;
                }
            }
        }
    }

    public void setSelectionNumber(int n) {
        this.selectionNumber = n;
    }

    public void add(AbstractWidget abstractWidget) {
        super.add(abstractWidget);
        if (abstractWidget instanceof SideBarDistanceWidget) {
            this.distance = (SideBarDistanceWidget)abstractWidget;
        }
    }

    static {
        SideBarRouteSelectWidget.prioCellPosMapping[1] = 2;
        SideBarRouteSelectWidget.prioCellPosMapping[0] = 9;
        SideBarRouteSelectWidget.prioCellPosMapping[3] = 4;
        SideBarRouteSelectWidget.prioCellPosMapping[4] = 5;
        SideBarRouteSelectWidget.prioCellPosMapping[5] = 8;
        SideBarRouteSelectWidget.prioCellPosMapping[2] = 7;
        SideBarRouteSelectWidget.prioBitmapPosMapping[1] = 0;
        SideBarRouteSelectWidget.prioBitmapPosMapping[0] = 14;
        SideBarRouteSelectWidget.prioBitmapPosMapping[3] = 4;
        SideBarRouteSelectWidget.prioBitmapPosMapping[4] = 6;
        SideBarRouteSelectWidget.prioBitmapPosMapping[5] = 12;
        SideBarRouteSelectWidget.prioBitmapPosMapping[2] = 10;
    }
}

