/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast.asia;

import de.audi.atip.hmi.model.JoystickListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.tghu.media.app.tvbroadcast.asia.TVAsia;

public class Databroadcast
implements JoystickListener,
RangeListener {
    private static final int KEY_JOYSTICK_IDLE = -1;
    private final TVAsia tv;
    private int keyJoystick = -1;
    private boolean isKeyPressed = false;

    Databroadcast(TVAsia tVAsia) {
        this.tv = tVAsia;
        this.tv.mmb.tvDatabroadcastChoice.setChoiceListener(this);
        this.tv.mmb.tvDatabroadcastRange.setRangeListener(this);
        this.tv.mmb.tvDatabroadcastRange.setLimits(-100, 100, 1);
    }

    public void entered() {
        this.tv.dsi.setDatabroadcastMode(true);
    }

    public void left() {
        this.tv.dsi.setDatabroadcastMode(false);
    }

    public void stickIdle(int n) {
        this.joystickEvent(-1);
    }

    public void stickE(int n) {
        this.joystickEvent(35);
    }

    public void stickN(int n) {
        this.joystickEvent(32);
    }

    public void stickNE(int n) {
        this.joystickEvent(36);
    }

    public void stickNW(int n) {
        this.joystickEvent(37);
    }

    public void stickS(int n) {
        this.joystickEvent(33);
    }

    public void stickSE(int n) {
        this.joystickEvent(38);
    }

    public void stickSW(int n) {
        this.joystickEvent(39);
    }

    public void stickW(int n) {
        this.joystickEvent(34);
    }

    public void itemSelected(int n, int n2, int n3) {
    }

    public void keyPressed(int n) {
        this.isKeyPressed = true;
        this.tv.dsi.keyPressed(64, 2);
    }

    public void keyReleased(int n) {
        if (this.isKeyPressed) {
            this.tv.dsi.keyPressed(64, 1);
        }
        this.isKeyPressed = false;
    }

    public void keyTyped(int n) {
    }

    public void decrement(int n, int n2) {
        this.tv.dsi.incMoved(-n2);
    }

    public void increment(int n, int n2) {
        this.tv.dsi.incMoved(n2);
    }

    private void joystickEvent(int n) {
        if (this.keyJoystick != -1) {
            this.tv.dsi.keyPressed(this.keyJoystick, 1);
        }
        if (n != -1) {
            this.tv.dsi.keyPressed(n, 2);
        }
        this.keyJoystick = n;
    }
}

