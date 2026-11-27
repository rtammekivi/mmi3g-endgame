/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.widget;

import de.audi.tghu.development.EngineeringException;
import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.manager.ResMan;
import de.audi.tghu.development.model.RunnerModel;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.renderer.ScriptOutputReader;
import de.audi.tghu.development.widget.Widget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.TextElement;

public class RunnerWidget
extends Widget {
    protected Bitmap bmpShape;
    protected Bitmap bmpBorder;
    protected TextElement statusLabel;
    private Path p;

    public RunnerWidget(ScreenElementModel screenElementModel, int n, RendererConfigIFC rendererConfigIFC, int n2) {
        super(screenElementModel, n, rendererConfigIFC, n2);
    }

    public boolean processKey(int n) throws EngineeringException {
        if (!this.model.isEditable()) {
            return false;
        }
        boolean bl = false;
        switch (n) {
            case 17: {
                this.model.performAction();
                bl = true;
            }
        }
        return bl;
    }

    public boolean processEncoder(int n, int n2) {
        return false;
    }

    public void render(Graphics graphics, Graphics2D graphics2D, Composite composite) {
        RunnerModel runnerModel;
        super.render(graphics, graphics2D, composite);
        if (!this.isVisible()) {
            return;
        }
        runnerModel = (RunnerModel)this.model;
        if (!this.isVisible()) {
            return;
        }
        Font font = this.rendererConfig.getFont();
        if (this.teLabel == null) {
            this.teLabel = ResMan.getInstance().newTextElement(this.screenId, font, runnerModel.getLabel(), false);
        } else {
            this.teLabel.setString(runnerModel.getLabel());
        }
        int n2 = this.teLabel.getWidth() + 2 * this.rendererConfig.getBUTTON_BOX_WADDER();
        int n3 = font.getAscent() + 1;
        int n;
        if (this.statusLabel == null) {
            this.statusLabel = ResMan.getInstance().newTextElement(this.screenId, font, runnerModel.getStatus(), false);
        } else {
            this.statusLabel.setString(runnerModel.getStatus());
        }
        if (this.bmpShape == null) {
            this.bmpShape = ResMan.getInstance().newBitmap(this.screenId, n2, this.rendererConfig.getLINE_HEIGHT(), false);
            graphics2D.bindTarget(this.bmpShape);
            graphics2D.clear(this.rendererConfig.getCOLOR_TRANSPARENT());
            if (ScriptOutputReader.getInstance() != null && ScriptOutputReader.getInstance().isScriptRunning()) {
                graphics2D.setFill(this.rendererConfig.getPntDarkGray());
            } else {
                graphics2D.setFill(this.rendererConfig.getPntMidGray());
            }
            n = this.rendererConfig.getBUTTON_BOX_ROUNDING();
            if (this.p == null) {
                this.p = ResMan.getInstance().newPath(this.screenId, 10, 26, false);
                this.p.appendRoundedRectangle(1.0f, this.rendererConfig.getBUTTON_BOX_HSUB(), n2 - 2, this.rendererConfig.getLINE_HEIGHT() - this.rendererConfig.getBUTTON_BOX_HSUB() - 1, n, n);
            }
            graphics2D.fillPath(this.p);
            graphics2D.releaseTarget();
        }
        if (this.bmpBorder == null) {
            this.bmpBorder = ResMan.getInstance().newBitmap(this.screenId, n2, this.rendererConfig.getLINE_HEIGHT(), false);
            graphics2D.bindTarget(this.bmpBorder);
            graphics2D.clear(this.rendererConfig.getCOLOR_TRANSPARENT());
            graphics2D.setStroke(this.rendererConfig.getPntWhite());
            graphics2D.setStrokeWidth(this.rendererConfig.getBUTTON_BOX_WSTROKE());
            n = this.rendererConfig.getBUTTON_BOX_ROUNDING();
            if (this.p == null) {
                this.p = ResMan.getInstance().newPath(this.screenId, 10, 26, false);
                this.p.appendRoundedRectangle(1.0f, this.rendererConfig.getBUTTON_BOX_HSUB(), n2 - 2, this.rendererConfig.getLINE_HEIGHT() - this.rendererConfig.getBUTTON_BOX_HSUB() - 1, n, n);
            }
            graphics2D.strokePath(this.p);
            graphics2D.releaseTarget();
        }
        this.bmpShape.setPosition(this.x, this.y);
        this.bmpShape.setModulateColor(this.rendererConfig.getCOLOR_LIGHT_GREEN());
        this.bmpBorder.setPosition(this.x, this.y);
        if (this.isSelected()) {
            this.bmpBorder.setModulateColor(this.rendererConfig.getCOLOR_WHITE());
        } else {
            this.bmpBorder.setModulateColor(this.rendererConfig.getCOLOR_LIGHT_GREEN());
        }
        if (this.isSelected()) {
            this.teLabel.setColor(this.rendererConfig.getCOLOR_WHITE());
        } else {
            this.teLabel.setColor(this.rendererConfig.getCOLOR_LIGHT_GREEN());
        }
        this.teLabel.setPosition(this.x + this.rendererConfig.getBUTTON_BOX_WADDER(), this.y + n3);
        if (this.isSelected()) {
            this.statusLabel.setColor(this.rendererConfig.getCOLOR_WHITE());
        } else {
            this.statusLabel.setColor(this.rendererConfig.getCOLOR_LIGHT_GREEN());
        }
        this.statusLabel.setPosition(this.x + this.rendererConfig.getCURSOR_X() * 280 + this.rendererConfig.getBUTTON_BOX_WADDER(), this.y + n3);
        composite.addDrawable(this.bmpShape, 2);
        composite.addDrawable(this.bmpBorder, 1);
        composite.addDrawable(this.teLabel, 0);
        composite.addDrawable(this.statusLabel, 0);
    }

    public void cleanup(HMITerminalImpl hMITerminalImpl) {
        super.cleanup(hMITerminalImpl);
    }
}

