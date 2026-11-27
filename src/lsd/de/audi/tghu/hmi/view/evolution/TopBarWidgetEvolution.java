/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.DropShadowRenderer;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.a2dg.Paint;

public class TopBarWidgetEvolution
extends AbstractWidget
implements ISideBarMenuManager {
    private static final byte[] borderPathCmds = new byte[]{2, 8, 18, 6, 18, 8};
    private Bitmap backgroundTexture = null;
    private Path borderPath = null;
    private DropShadowRenderer dropShadow = null;

    public TopBarWidgetEvolution() {
        this.role |= 0x1000;
    }

    public TopBarWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePaths();
        this.setCompositesDirty(true);
    }

    private void initializePaths() {
        this.borderPath = new Path(6, 15);
        float[] fArray = new float[]{1.0f, 0.0f, (float)this.height - 6.5f, 5.5f, 5.5f, 0.0f, 6.5f, (float)this.height - 1.0f, (float)this.width - 6.5f, 5.5f, 5.5f, 0.0f, (float)this.width - 1.0f, (float)this.height - 6.5f, 0.0f};
        this.borderPath.append(borderPathCmds, fArray);
    }

    public void disconnecting() {
        this.freeComposites();
        if (this.backgroundTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.backgroundTexture);
            this.backgroundTexture = null;
        }
        if (this.borderPath != null) {
            this.borderPath.dispose();
            this.borderPath = null;
        }
        if (this.dropShadow != null) {
            DropShadowRenderer.releaseDropShadow(this.dropShadow);
            this.dropShadow = null;
        }
        this.propagateDisconnecting();
    }

    public void render(RedrawContext redrawContext) {
        this.compositeID = redrawContext.getCompositeID();
        if (this.compositeDirty[0]) {
            if (this.composites[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0] = hWGManager.getComposite(this.width, this.height);
                hWGManager.addDrawable(this.composites[0], 40, this.compositeID);
            }
            Composite composite = this.composites[0];
            composite.setOpacity(this.opacity);
            composite.setPosition(this.x, this.y);
            composite.clearDrawables();
            if (this.backgroundTexture == null) {
                this.backgroundTexture = this.terminal.getHWGManager().getBitmap(1, this.width, this.height);
                Graphics2D graphics2D = Graphics2D.getInstance();
                graphics2D.bindTarget(this.backgroundTexture);
                graphics2D.clear(0);
                graphics2D.setFill(RedrawContext.PAINT_SHADE);
                graphics2D.setStroke(redrawContext.getPaint(1));
                graphics2D.fillAndStrokePath(this.borderPath);
                graphics2D.releaseTarget();
            }
            composite.addDrawable(this.backgroundTexture, 10);
        }
        if (this.dropShadow == null) {
            this.dropShadow = DropShadowRenderer.getDropShadow(1, this.terminal, this.x, this.y, this.width, this.height, 45);
        } else {
            this.dropShadow.setParameters(1, this.terminal, this.x, this.y, this.width, this.height, 45);
        }
        if (!this.dropShadow.isShown()) {
            this.dropShadow.show(this.compositeID);
        }
    }

    public void setVisible(final boolean b) {
        super.setVisible(b);
        if (super.terminal != null) {
            final HWGManager hwgManager = super.terminal.getHWGManager();
            if (super.composites[0] != null && this.dropShadow != null) {
                if (b) {
                    hwgManager.addDrawable(super.composites[0], 40, super.compositeID);
                    this.dropShadow.show(super.compositeID);
                }
                else {
                    hwgManager.releaseDrawable(super.composites[0], super.compositeID);
                    this.dropShadow.hide();
                }
            }
            else {
                AbstractWidget.logChannel.log(1000000, "TopBarWidgetEvolution#setVisible composites[0]: %1 or dropShadow: %2 is null", super.composites[0], this.dropShadow);
            }
        }
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setVisible(b);
            }
        }
    }

    public void addSideBarItem(SideBarItem sideBarItem, int n) {
    }

    public void itemChanged(SideBarItem sideBarItem) {
    }

    public void setClosedKeyEventListener(SideBarItem sideBarItem) {
    }

    public void setItems(AbstractCursorBarWidget abstractCursorBarWidget, SideBarItem[] sideBarItemArray, SideBarItem[] sideBarItemArray2) {
    }

    public void setSeparatorPositions(int[] nArray, int[] nArray2) {
    }

    public void setOpenAnimationStyle(int n) {
    }

    public void setOpenCloseBehavior(int n) {
    }

    public void selectionChanged(SideBarItem sideBarItem) {
    }
}

