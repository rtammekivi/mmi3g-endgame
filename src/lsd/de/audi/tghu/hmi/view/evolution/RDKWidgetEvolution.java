/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.metrics.Pressure;
import de.audi.atip.metrics.Temperature;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;

public class RDKWidgetEvolution
extends AbstractWidget {
    private static final int PRESSURE_UNIT_INDEX_15 = 15;
    private static final int TEMPERATURE_UNIT_INDEX_15 = 16;
    private static final int TIRE_NUMBER_INDEX_15 = 17;
    private boolean basicSkin;
    private static final int INDEX_WHEEL_GREEN = 0;
    private static final int INDEX_WHEEL_YELLOW = 1;
    private static final int INDEX_WHEEL_RED = 2;
    private static final int INDEX_SPARE_WHEEL_GREEN = 3;
    private static final int INDEX_SPARE_WHEEL_YELLOW = 4;
    private static final int INDEX_SPARE_WHEEL_RED = 5;
    private static final int STATE_GREEN = 0;
    private static final int STATE_YELLOW = 1;
    private static final int STATE_RED = 2;
    private static final int STATE_NONE = 3;
    private static final int LINE_TEXTURE_WIDTH_EVOLUTION = 181;
    private static final int LINE_TEXTURE_HEIGHT_EVOLUTION = 2;
    private static final int LINE_TEXTURE_WIDTH_BASIC = 71;
    private static final int LINE_TEXTURE_HEIGHT_BASIC = 1;
    private static int lineTextureWidth = 181;
    private static int lineTextureHeight = 2;
    private static final int LINE_TEXTURE_WIDTH_5_EVOLUTION = 120;
    private static final int LINE_TEXTURE_HEIGHT_5_EVOLUTION = 40;
    private static final int LINE_TEXTURE_WIDTH_5_BASIC = 60;
    private static final int LINE_TEXTURE_HEIGHT_5_BASIC = 20;
    private static int lineTextureWidth5 = 120;
    private static int lineTextureHeight5 = 40;
    private static Bitmap lineTextureFR;
    private static Bitmap tireTextureFR;
    private static Bitmap lineTextureFL;
    private static Bitmap tireTextureFL;
    private static Bitmap lineTextureRR;
    private static Bitmap tireTextureRR;
    private static Bitmap lineTextureRL;
    private static Bitmap tireTextureRL;
    private static Bitmap lineTexture5;
    private static byte[] line5PathCmds;
    private static final float[] LINE_5_PATH_POLY_EVOLUTION;
    private static final float[] LINE_5_PATH_POLY_BASIC;
    private static float[] line5PathPoly;
    private static Path line5Path;
    private static Bitmap wheelGreen;
    private static Bitmap wheelYellow;
    private static Bitmap wheelRed;
    private static Bitmap wheel5Green;
    private static Bitmap wheel5Yellow;
    private static Bitmap wheel5Red;
    private static Composite wheelFR;
    private static Composite wheelFL;
    private static Composite wheelRR;
    private static Composite wheelRL;
    private static Composite wheel5;
    private static final int[] TEXT_X_POS_EVOLUTION;
    private static final int[] TEXT_X_POS_BASIC;
    private static final int[] TEXT_Y_POS_4_EVOLUTION;
    private static final int[] TEXT_Y_POS_4_BASIC;
    private static final int[] TEXT_Y_POS_5_EVOLUTION;
    private static final int[] TEXT_Y_POS_5_BASIC;
    private static int[] textxPos;
    private static int[] textyPos4;
    private static int[] textyPos5;
    private int[] textyPos = TEXT_Y_POS_5_EVOLUTION;
    private static final int[] LINE_X_POS_EVOLUTION;
    private static final int[] LINE_X_POS_BASIC;
    private static int[] linexPos;
    private static final int[] LINE_Y_POS4_EVOLUTION;
    private static final int[] LINE_Y_POS4_BASIC;
    private static final int[] LINE_Y_POS5_EVOLUTION;
    private static final int[] LINE_Y_POS5_BASIC;
    private static int[] lineyPos4;
    private static int[] lineyPos5;
    private int[] lineyPos = LINE_Y_POS5_EVOLUTION;
    private static final int[] WHEEL_X_POS_EVOLUTION;
    private static final int[] WHEEL_X_POS_BASIC;
    private static final int[] WHEEL_Y_POS4_EVOLUTION;
    private static final int[] WHEEL_Y_POS4_BASIC;
    private static final int[] WHEEL_Y_POS5_EVOLUTION;
    private static final int[] WHEEL_Y_POS5_BASIC;
    private static int[] wheelxPos;
    private static int[] wheelyPos4;
    private static int[] wheelyPos5;
    private int[] wheelyPos = WHEEL_Y_POS5_EVOLUTION;
    private TextElement pressureFRTextElement = null;
    private TextElement pressureFLTextElement = null;
    private TextElement pressureRRTextElement = null;
    private TextElement pressureRLTextElement = null;
    private TextElement pressure5TextElement = null;
    private TextElement temperatureFRTextElement = null;
    private TextElement temperatureFLTextElement = null;
    private TextElement temperatureRRTextElement = null;
    private TextElement temperatureRLTextElement = null;
    private TextElement temperature5TextElement = null;
    private Pressure pressureFR = new Pressure(3.1f, 1);
    private Pressure pressureFL = new Pressure(3.1f, 1);
    private Pressure pressureRR = new Pressure(3.1f, 1);
    private Pressure pressureRL = new Pressure(2.1f, 1);
    private Pressure pressure5 = new Pressure(3.1f, 1);
    private Temperature temperatureFR = new Temperature(30.0f, 1);
    private Temperature temperatureFL = new Temperature(30.0f, 1);
    private Temperature temperatureRR = new Temperature(30.0f, 1);
    private Temperature temperatureRL = new Temperature(30.0f, 1);
    private Temperature temperature5 = new Temperature(30.0f, 1);
    private int stateFR;
    private int stateFL;
    private int stateRR;
    private int stateRL;
    private int state5;
    private int temperatureUnit = 1;
    private int pressureUnit = 1;
    private boolean fiveWheels;

    public RDKWidgetEvolution() {
        if (Framework.getSysApp().getCurrentSkinChoice().getValue() == 1) {
            this.basicSkin = true;
        }
        if (this.basicSkin) {
            linexPos = LINE_X_POS_BASIC;
            lineyPos4 = LINE_Y_POS4_BASIC;
            lineyPos5 = LINE_Y_POS5_BASIC;
            this.lineyPos = lineyPos5;
            wheelxPos = WHEEL_X_POS_BASIC;
            wheelyPos4 = WHEEL_Y_POS4_BASIC;
            wheelyPos5 = WHEEL_Y_POS5_BASIC;
            this.wheelyPos = wheelyPos5;
            lineTextureWidth = 71;
            lineTextureHeight = 1;
            lineTextureWidth5 = 60;
            lineTextureHeight5 = 20;
            textxPos = TEXT_X_POS_BASIC;
            textyPos4 = TEXT_Y_POS_4_BASIC;
            textyPos5 = TEXT_Y_POS_5_BASIC;
            this.textyPos = textyPos5;
            line5PathPoly = LINE_5_PATH_POLY_BASIC;
        }
    }

    public RDKWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        if (this.basicSkin) {
            n = n / 2 + 30;
            n2 = n2 / 2 + 45;
        }
        this.setBounds(n, n2, n3, n4);
        if (this.bitmapIndices == null) {
            this.bitmapIndices = new int[]{-1, -1, -1, -1, -1, -1};
        }
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePaths();
        this.setCompositesDirty(true);
        this.updateValue();
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (lineTextureFR != null) {
            hWGManager.destroyDrawable(lineTextureFR);
            lineTextureFR = null;
        }
        if (lineTextureFL != null) {
            hWGManager.destroyDrawable(lineTextureFL);
            lineTextureFL = null;
        }
        if (lineTextureRR != null) {
            hWGManager.destroyDrawable(lineTextureRR);
            lineTextureRR = null;
        }
        if (lineTextureRL != null) {
            hWGManager.destroyDrawable(lineTextureRL);
            lineTextureRL = null;
        }
        if (lineTexture5 != null) {
            hWGManager.destroyDrawable(lineTexture5);
            lineTexture5 = null;
        }
        if (tireTextureFR != null) {
            hWGManager.destroyDrawable(tireTextureFR);
            tireTextureFR = null;
        }
        if (tireTextureFL != null) {
            hWGManager.destroyDrawable(tireTextureFL);
            tireTextureFL = null;
        }
        if (tireTextureRR != null) {
            hWGManager.destroyDrawable(tireTextureRR);
            tireTextureRR = null;
        }
        if (tireTextureRL != null) {
            hWGManager.destroyDrawable(tireTextureRL);
            tireTextureRL = null;
        }
        if (this.pressureFRTextElement != null) {
            hWGManager.destroyDrawable(this.pressureFRTextElement);
            this.pressureFRTextElement = null;
        }
        if (this.pressureFLTextElement != null) {
            hWGManager.destroyDrawable(this.pressureFLTextElement);
            this.pressureFLTextElement = null;
        }
        if (this.pressureRRTextElement != null) {
            hWGManager.destroyDrawable(this.pressureRRTextElement);
            this.pressureRRTextElement = null;
        }
        if (this.pressureRLTextElement != null) {
            hWGManager.destroyDrawable(this.pressureRLTextElement);
            this.pressureRLTextElement = null;
        }
        if (this.pressure5TextElement != null) {
            hWGManager.destroyDrawable(this.pressure5TextElement);
            this.pressure5TextElement = null;
        }
        if (this.temperatureFRTextElement != null) {
            hWGManager.destroyDrawable(this.temperatureFRTextElement);
            this.temperatureFRTextElement = null;
        }
        if (this.temperatureFLTextElement != null) {
            hWGManager.destroyDrawable(this.temperatureFLTextElement);
            this.temperatureFLTextElement = null;
        }
        if (this.temperatureRRTextElement != null) {
            hWGManager.destroyDrawable(this.temperatureRRTextElement);
            this.temperatureRRTextElement = null;
        }
        if (this.temperatureRLTextElement != null) {
            hWGManager.destroyDrawable(this.temperatureRLTextElement);
            this.temperatureRLTextElement = null;
        }
        if (this.temperature5TextElement != null) {
            hWGManager.destroyDrawable(this.temperature5TextElement);
            this.temperature5TextElement = null;
        }
        this.propagateDisconnecting();
    }

    private void initializePaths() {
        if (line5Path == null) {
            line5Path = new Path(4, 9);
            line5Path.append(line5PathCmds, line5PathPoly);
        }
    }

    private Bitmap state2SpareWheelBitmap(int n) {
        switch (n & Integer.MAX_VALUE) {
            case 0: {
                return wheel5Green;
            }
            case 1: {
                return wheel5Yellow;
            }
            case 2: {
                return wheel5Red;
            }
        }
        return wheel5Green;
    }

    private Bitmap state2WheelBitmap(int n) {
        switch (n & Integer.MAX_VALUE) {
            case 0: {
                return wheelGreen;
            }
            case 1: {
                return wheelYellow;
            }
            case 2: {
                return wheelRed;
            }
        }
        return wheelGreen;
    }

    private int state2Color(int n) {
        switch (n & Integer.MAX_VALUE) {
            case 0: {
                return Theme.graphics(-9962982);
            }
            case 1: {
                return Theme.graphics(-1638619);
            }
            case 2: {
                return Theme.graphics(-65536);
            }
        }
        return Theme.graphics(-1);
    }

    private Paint state2Paint(int n) {
        switch (n & Integer.MAX_VALUE) {
            case 0: {
                return Theme.graphics(RedrawContext.greenPaint);
            }
            case 1: {
                return Theme.graphics(RedrawContext.yellowPaint);
            }
            case 2: {
                return Theme.graphics(RedrawContext.redPaint);
            }
        }
        return RedrawContext.whitePaint;
    }

    private TextElement getPressureText(HWGManager hWGManager, Font font, Pressure pressure, int n) {
        return hWGManager.getTextElement(font, (n & Integer.MIN_VALUE) != 0 && (n & Integer.MAX_VALUE) != 3 ? pressure.format(this.pressureUnit) : "---", this.state2Color(n));
    }

    private TextElement getTemperatureText(HWGManager hWGManager, Font font, Temperature temperature, int n) {
        return hWGManager.getTextElement(font, (n & Integer.MIN_VALUE) != 0 && (n & Integer.MAX_VALUE) != 3 ? temperature.format(this.temperatureUnit, 2) : "---", RedrawContext.whitePaint.getColor());
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty != null && this.compositeDirty[0]) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (lineTextureFR == null) {
                lineTextureFR = hWGManager.getBitmap(1, lineTextureWidth, lineTextureHeight);
            }
            if (lineTextureFL == null) {
                lineTextureFL = hWGManager.getBitmap(1, lineTextureWidth, lineTextureHeight);
            }
            if (lineTextureRR == null) {
                lineTextureRR = hWGManager.getBitmap(1, lineTextureWidth, lineTextureHeight);
            }
            if (lineTextureRL == null) {
                lineTextureRL = hWGManager.getBitmap(1, lineTextureWidth, lineTextureHeight);
            }
            if (lineTexture5 == null) {
                lineTexture5 = hWGManager.getBitmap(1, lineTextureWidth5, lineTextureHeight5);
            }
            if (tireTextureFR == null) {
                tireTextureFR = hWGManager.getBitmap(1, 12, 32);
            }
            if (tireTextureFL == null) {
                tireTextureFL = hWGManager.getBitmap(1, 12, 32);
            }
            if (tireTextureRR == null) {
                tireTextureRR = hWGManager.getBitmap(1, 12, 32);
            }
            if (tireTextureRL == null) {
                tireTextureRL = hWGManager.getBitmap(1, 12, 32);
            }
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(lineTextureFR);
            graphics2D.clear(this.state2Color(this.stateFR));
            graphics2D.releaseTarget();
            lineTextureFR.setPosition(linexPos[1], this.lineyPos[0]);
            graphics2D.bindTarget(lineTextureFL);
            graphics2D.clear(this.state2Color(this.stateFL));
            graphics2D.releaseTarget();
            lineTextureFL.setPosition(linexPos[0], this.lineyPos[1]);
            graphics2D.bindTarget(lineTextureRR);
            graphics2D.clear(this.state2Color(this.stateRR));
            graphics2D.releaseTarget();
            lineTextureRR.setPosition(linexPos[3], this.lineyPos[2]);
            graphics2D.bindTarget(lineTextureRL);
            graphics2D.clear(this.state2Color(this.stateRL));
            graphics2D.releaseTarget();
            lineTextureRL.setPosition(linexPos[2], this.lineyPos[3]);
            if (this.fiveWheels) {
                graphics2D.bindTarget(lineTexture5);
                graphics2D.clear(0);
                graphics2D.setStroke(this.state2Paint(this.state5));
                if (this.basicSkin) {
                    graphics2D.setStrokeWidth(1.0f);
                } else {
                    graphics2D.setStrokeWidth(2.0f);
                }
                graphics2D.strokePath(line5Path);
                graphics2D.releaseTarget();
                lineTexture5.setPosition(linexPos[4], this.lineyPos[4]);
            }
            graphics2D.bindTarget(tireTextureFR);
            graphics2D.clear(0);
            graphics2D.clear(Theme.graphics(RedrawContext.greenPaint).getColor());
            graphics2D.releaseTarget();
            tireTextureFR.setPosition(216, 65);
            graphics2D.bindTarget(tireTextureFL);
            graphics2D.clear(Theme.graphics(RedrawContext.greenPaint).getColor());
            graphics2D.releaseTarget();
            tireTextureFL.setPosition(290, 65);
            graphics2D.bindTarget(tireTextureRR);
            graphics2D.clear(Theme.graphics(RedrawContext.greenPaint).getColor());
            graphics2D.releaseTarget();
            tireTextureRR.setPosition(216, 200);
            graphics2D.bindTarget(tireTextureRL);
            graphics2D.clear(Theme.graphics(RedrawContext.greenPaint).getColor());
            graphics2D.releaseTarget();
            tireTextureRL.setPosition(290, 200);
            if (wheelGreen == null) {
                wheelGreen = hWGManager.getBitmap(this.bitmapIndices[0], 1);
            }
            if (wheelYellow == null) {
                wheelYellow = hWGManager.getBitmap(this.bitmapIndices[1], 1);
            }
            if (wheelRed == null) {
                wheelRed = hWGManager.getBitmap(this.bitmapIndices[2], 1);
            }
            if (this.fiveWheels) {
                if (wheel5Green == null) {
                    wheel5Green = hWGManager.getBitmap(this.bitmapIndices[3], 1);
                }
                if (wheel5Yellow == null) {
                    wheel5Yellow = hWGManager.getBitmap(this.bitmapIndices[4], 1);
                }
                if (wheel5Red == null) {
                    wheel5Red = hWGManager.getBitmap(this.bitmapIndices[5], 1);
                }
            }
            if (wheelFR == null) {
                wheelFR = hWGManager.getComposite(wheelGreen.getWidth(), wheelGreen.getHeight());
            }
            wheelFR.clearDrawables();
            wheelFR.addDrawable(this.state2WheelBitmap(this.stateFR), 0);
            wheelFR.setPosition(wheelxPos[1], this.wheelyPos[0]);
            if (wheelFL == null) {
                wheelFL = hWGManager.getComposite(wheelGreen.getWidth(), wheelGreen.getHeight());
            }
            wheelFL.clearDrawables();
            wheelFL.addDrawable(this.state2WheelBitmap(this.stateFL), 0);
            wheelFL.setPosition(wheelxPos[0], this.wheelyPos[1]);
            if (wheelRR == null) {
                wheelRR = hWGManager.getComposite(wheelGreen.getWidth(), wheelGreen.getHeight());
            }
            wheelRR.clearDrawables();
            wheelRR.addDrawable(this.state2WheelBitmap(this.stateRR), 0);
            wheelRR.setPosition(wheelxPos[3], this.wheelyPos[2]);
            if (wheelRL == null) {
                wheelRL = hWGManager.getComposite(wheelGreen.getWidth(), wheelGreen.getHeight());
            }
            wheelRL.clearDrawables();
            wheelRL.addDrawable(this.state2WheelBitmap(this.stateRL), 0);
            wheelRL.setPosition(wheelxPos[2], this.wheelyPos[3]);
            if (this.fiveWheels) {
                if (wheel5 == null) {
                    wheel5 = hWGManager.getComposite(wheel5Green.getWidth(), wheel5Green.getHeight());
                }
                wheel5.clearDrawables();
                wheel5.addDrawable(this.state2SpareWheelBitmap(this.state5), 0);
                wheel5.setPosition(wheelxPos[4], this.wheelyPos[4]);
            }
            Font font = redrawContext.getCurrentFont();
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(this.width, this.height);
                this.composites[0].setPosition(this.x, this.y);
                hWGManager.addDrawable(this.composites[0], 17);
            }
            Composite composite = this.composites[0];
            composite.clearDrawables();
            if (this.pressureFRTextElement != null) {
                hWGManager.destroyDrawable(this.pressureFRTextElement);
            }
            this.pressureFRTextElement = this.getPressureText(hWGManager, font, this.pressureFR, this.stateFR);
            if (this.pressureFLTextElement != null) {
                hWGManager.destroyDrawable(this.pressureFLTextElement);
            }
            this.pressureFLTextElement = this.getPressureText(hWGManager, font, this.pressureFL, this.stateFL);
            if (this.pressureRRTextElement != null) {
                hWGManager.destroyDrawable(this.pressureRRTextElement);
            }
            this.pressureRRTextElement = this.getPressureText(hWGManager, font, this.pressureRR, this.stateRR);
            if (this.pressureRLTextElement != null) {
                hWGManager.destroyDrawable(this.pressureRLTextElement);
            }
            this.pressureRLTextElement = this.getPressureText(hWGManager, font, this.pressureRL, this.stateRL);
            if (this.fiveWheels) {
                if (this.pressure5TextElement != null) {
                    hWGManager.destroyDrawable(this.pressure5TextElement);
                }
                this.pressure5TextElement = this.getPressureText(hWGManager, font, this.pressure5, this.state5);
            }
            if (this.temperatureFRTextElement != null) {
                hWGManager.destroyDrawable(this.temperatureFRTextElement);
            }
            this.temperatureFRTextElement = this.getTemperatureText(hWGManager, font, this.temperatureFR, this.stateFR);
            if (this.temperatureFLTextElement != null) {
                hWGManager.destroyDrawable(this.temperatureFLTextElement);
            }
            this.temperatureFLTextElement = this.getTemperatureText(hWGManager, font, this.temperatureFL, this.stateFL);
            if (this.temperatureRRTextElement != null) {
                hWGManager.destroyDrawable(this.temperatureRRTextElement);
            }
            this.temperatureRRTextElement = this.getTemperatureText(hWGManager, font, this.temperatureRR, this.stateRR);
            if (this.temperatureRLTextElement != null) {
                hWGManager.destroyDrawable(this.temperatureRLTextElement);
            }
            this.temperatureRLTextElement = this.getTemperatureText(hWGManager, font, this.temperatureRL, this.stateRL);
            if (this.fiveWheels) {
                if (this.temperature5TextElement != null) {
                    hWGManager.destroyDrawable(this.temperature5TextElement);
                }
                this.temperature5TextElement = this.getTemperatureText(hWGManager, font, this.temperature5, this.state5);
            }
            composite.addDrawable(lineTextureFR, 0);
            composite.addDrawable(lineTextureFL, 0);
            composite.addDrawable(lineTextureRR, 0);
            composite.addDrawable(lineTextureRL, 0);
            if (this.fiveWheels) {
                composite.addDrawable(lineTexture5, 0);
            }
            if ((this.stateFR & Integer.MAX_VALUE) != 3) {
                composite.addDrawable(wheelFR, 0);
            }
            if ((this.stateFL & Integer.MAX_VALUE) != 3) {
                composite.addDrawable(wheelFL, 0);
            }
            if ((this.stateRR & Integer.MAX_VALUE) != 3) {
                composite.addDrawable(wheelRR, 0);
            }
            if ((this.stateRL & Integer.MAX_VALUE) != 3) {
                composite.addDrawable(wheelRL, 0);
            }
            if (this.fiveWheels && (this.state5 & Integer.MAX_VALUE) != 3) {
                composite.addDrawable(wheel5, 0);
            }
            composite.addDrawable(this.pressureFRTextElement, 0);
            composite.addDrawable(this.pressureFLTextElement, 0);
            composite.addDrawable(this.pressureRRTextElement, 0);
            composite.addDrawable(this.pressureRLTextElement, 0);
            if (this.fiveWheels) {
                composite.addDrawable(this.pressure5TextElement, 0);
            }
            composite.addDrawable(this.temperatureFRTextElement, 0);
            composite.addDrawable(this.temperatureFLTextElement, 0);
            composite.addDrawable(this.temperatureRRTextElement, 0);
            composite.addDrawable(this.temperatureRLTextElement, 0);
            if (this.fiveWheels) {
                composite.addDrawable(this.temperature5TextElement, 0);
            }
            this.composites[0].setOpacity(this.opacity);
            this.pressureFLTextElement.setPosition(textxPos[0], this.textyPos[0]);
            this.pressureFRTextElement.setPosition(textxPos[1] - this.pressureFRTextElement.getWidth(), this.textyPos[1]);
            this.pressureRLTextElement.setPosition(textxPos[2], this.textyPos[2]);
            this.pressureRRTextElement.setPosition(textxPos[3] - this.pressureRRTextElement.getWidth(), this.textyPos[3]);
            if (this.fiveWheels) {
                this.pressure5TextElement.setPosition(textxPos[4] - this.pressure5TextElement.getWidth(), this.textyPos[4]);
            }
            this.temperatureFLTextElement.setPosition(textxPos[5], this.textyPos[5]);
            this.temperatureFRTextElement.setPosition(textxPos[6] - this.temperatureFRTextElement.getWidth(), this.textyPos[6]);
            this.temperatureRLTextElement.setPosition(textxPos[7], this.textyPos[7]);
            this.temperatureRRTextElement.setPosition(textxPos[8] - this.temperatureRRTextElement.getWidth(), this.textyPos[8]);
            if (this.fiveWheels) {
                this.temperature5TextElement.setPosition(textxPos[9], this.textyPos[9]);
            }
        }
    }

    private void checkPressureUnit() {
        if (this.pressureUnit != this.pressureFR.getUnit()) {
            this.pressureFR = new Pressure(3.1f, this.pressureUnit);
            this.pressureFL = new Pressure(3.1f, this.pressureUnit);
            this.pressureRR = new Pressure(3.1f, this.pressureUnit);
            this.pressureRL = new Pressure(2.1f, this.pressureUnit);
            this.pressure5 = new Pressure(3.1f, this.pressureUnit);
        }
    }

    private void checkTemperatureUnit() {
        if (this.temperatureUnit != this.temperatureFR.getUnit()) {
            this.temperatureFR = new Temperature(30.0f, this.temperatureUnit);
            this.temperatureFL = new Temperature(30.0f, this.temperatureUnit);
            this.temperatureRR = new Temperature(30.0f, this.temperatureUnit);
            this.temperatureRL = new Temperature(30.0f, this.temperatureUnit);
            this.temperature5 = new Temperature(30.0f, this.temperatureUnit);
        }
    }

    protected void updateValue() {
        if (this.model != null) {
            ListModelGUI listModelGUI = (ListModelGUI)((Object)this.model);
            this.fiveWheels = ((IntegerListCell)listModelGUI.getCell(17, 0)).getValue() == 5;
            this.textyPos = textyPos5;
            this.lineyPos = lineyPos5;
            this.wheelyPos = wheelyPos5;
            this.pressureUnit = ((IntegerListCell)listModelGUI.getCell(15, 0)).getValue();
            this.temperatureUnit = ((IntegerListCell)listModelGUI.getCell(16, 0)).getValue();
            this.checkPressureUnit();
            this.pressureFR.setValue((float)((IntegerListCell)listModelGUI.getCell(0, 0)).getValue() / 10.0f);
            this.pressureFL.setValue((float)((IntegerListCell)listModelGUI.getCell(1, 0)).getValue() / 10.0f);
            this.pressureRR.setValue((float)((IntegerListCell)listModelGUI.getCell(2, 0)).getValue() / 10.0f);
            this.pressureRL.setValue((float)((IntegerListCell)listModelGUI.getCell(3, 0)).getValue() / 10.0f);
            this.pressure5.setValue((float)((IntegerListCell)listModelGUI.getCell(4, 0)).getValue() / 10.0f);
            this.checkTemperatureUnit();
            this.temperatureFR.setValue(((IntegerListCell)listModelGUI.getCell(5, 0)).getValue());
            this.temperatureFL.setValue(((IntegerListCell)listModelGUI.getCell(6, 0)).getValue());
            this.temperatureRR.setValue(((IntegerListCell)listModelGUI.getCell(7, 0)).getValue());
            this.temperatureRL.setValue(((IntegerListCell)listModelGUI.getCell(8, 0)).getValue());
            this.temperature5.setValue(((IntegerListCell)listModelGUI.getCell(9, 0)).getValue());
            this.stateFR = ((IntegerListCell)listModelGUI.getCell(10, 0)).getValue();
            this.stateFL = ((IntegerListCell)listModelGUI.getCell(11, 0)).getValue();
            this.stateRR = ((IntegerListCell)listModelGUI.getCell(12, 0)).getValue();
            this.stateRL = ((IntegerListCell)listModelGUI.getCell(13, 0)).getValue();
            this.state5 = ((IntegerListCell)listModelGUI.getCell(14, 0)).getValue();
            if (this.fiveWheels) {
                this.textyPos = textyPos5;
                this.lineyPos = lineyPos5;
                this.wheelyPos = wheelyPos5;
            } else {
                this.textyPos = textyPos4;
                this.lineyPos = lineyPos4;
                this.wheelyPos = wheelyPos4;
            }
        } else {
            AbstractWidget.logChannel.log(10000, "RDKWidgetEvolution.updateValue: no model configured.");
        }
        this.setCompositeDirty(0);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelId() == this.model.getID()) {
            this.updateValue();
        }
    }

    static {
        line5PathCmds = new byte[]{2, 6, 18, 8};
        LINE_5_PATH_POLY_EVOLUTION = new float[]{0.0f, 33.0f, 108.5f, 8.5f, 8.5f, 0.0f, 117.0f, 24.0f, 0.0f};
        LINE_5_PATH_POLY_BASIC = new float[]{0.0f, 16.0f, 54.5f, 4.5f, 4.5f, 0.0f, 58.0f, 12.0f, 0.0f};
        line5PathPoly = LINE_5_PATH_POLY_EVOLUTION;
        TEXT_X_POS_EVOLUTION = new int[]{28, 489, 28, 489, 246, 28, 489, 28, 489, 268};
        TEXT_X_POS_BASIC = new int[]{34, 225, 34, 225, 123, 34, 225, 34, 225, 134};
        TEXT_Y_POS_4_EVOLUTION = new int[]{67, 67, 202, 202, 270, 112, 112, 252, 252, 270};
        TEXT_Y_POS_4_BASIC = new int[]{30, 30, 100, 100, 135, 53, 53, 122, 122, 135};
        TEXT_Y_POS_5_EVOLUTION = new int[]{42, 42, 177, 177, 270, 87, 87, 227, 227, 270};
        TEXT_Y_POS_5_BASIC = new int[]{29, 29, 92, 92, 135, 52, 52, 114, 114, 135};
        textxPos = TEXT_X_POS_EVOLUTION;
        textyPos4 = TEXT_Y_POS_4_EVOLUTION;
        textyPos5 = TEXT_Y_POS_5_EVOLUTION;
        LINE_X_POS_EVOLUTION = new int[]{30, 308, 30, 308, 140};
        LINE_X_POS_BASIC = new int[]{33, 156, 33, 156, 70};
        linexPos = LINE_X_POS_EVOLUTION;
        LINE_Y_POS4_EVOLUTION = new int[]{80, 80, 215, 215, 0};
        LINE_Y_POS4_BASIC = new int[]{35, 35, 104, 104, 125};
        LINE_Y_POS5_EVOLUTION = new int[]{55, 55, 190, 190, 250};
        LINE_Y_POS5_BASIC = new int[]{35, 35, 97, 97, 125};
        lineyPos4 = LINE_Y_POS4_EVOLUTION;
        lineyPos5 = LINE_Y_POS5_EVOLUTION;
        WHEEL_X_POS_EVOLUTION = new int[]{216, 290, 216, 290, 240};
        WHEEL_X_POS_BASIC = new int[]{108, 146, 108, 146, 121};
        WHEEL_Y_POS4_EVOLUTION = new int[]{64, 64, 199, 199, 0};
        WHEEL_Y_POS4_BASIC = new int[]{28, 28, 97, 97, 99};
        WHEEL_Y_POS5_EVOLUTION = new int[]{39, 39, 174, 174, 200};
        WHEEL_Y_POS5_BASIC = new int[]{28, 28, 89, 89, 99};
        wheelxPos = WHEEL_X_POS_EVOLUTION;
        wheelyPos4 = WHEEL_Y_POS4_EVOLUTION;
        wheelyPos5 = WHEEL_Y_POS5_EVOLUTION;
    }
}

