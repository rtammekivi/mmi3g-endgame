// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.video;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.hmi.model.ButtonListener;

public class HardKeyListener implements ButtonListener, TimerListener
{
    private static final String LABEL = "[MC Video] HardKeyListener";
    private static final int LONG_PRESS_DELAY = 2000;
    private static final int PRESSED_NONE = 0;
    private static final int PRESSED_NEXT_SHORT = 1;
    private static final int PRESSED_PREV_SHORT = 2;
    private static final int PRESSED_NEXT_LONG = 3;
    private static final int PRESSED_PREV_LONG = 4;
    private final VideoContent vc;
    private final Timer longPressTimer;
    private int pressedState;
    
    HardKeyListener(final VideoContent vc) {
        this.longPressTimer = new Timer(2000L, true, this);
        this.pressedState = 0;
        this.vc = vc;
    }
    
    public void keyTyped(final int n) {
    }
    
    public void keyPressed(final int n) {
        if (!this.vc.seeking()) {
            if (n == 20107) {
                this.pressedState = 1;
            }
            else if (n == 20108) {
                this.pressedState = 2;
            }
            this.longPressTimer.restart();
        }
    }
    
    public void keyReleased(final int n) {
        this.longPressTimer.cancel();
        switch (this.pressedState) {
            case 1: {
                this.vc.logger.hmi.log(10000000, 132246, "[MC Video] HardKeyListener");
                this.vc.videoControl.next();
                this.longPressTimer.cancel();
                break;
            }
            case 2: {
                this.vc.logger.hmi.log(10000000, 132247, "[MC Video] HardKeyListener");
                this.vc.videoControl.previous();
                this.longPressTimer.cancel();
                break;
            }
            case 3:
            case 4: {
                this.vc.logger.hmi.log(10000000, 132248, "[MC Video] HardKeyListener");
                if (this.vc.seeking()) {
                    this.vc.play();
                    break;
                }
                break;
            }
            default:
        }
        this.pressedState = 0;
    }
    
    public void fireTimer(final Timer timer) {
        switch (this.pressedState) {
            case 1: {
                this.vc.logger.hmi.log(10000000, 132249, "[MC Video] HardKeyListener");
                this.pressedState = 3;
                this.vc.getAudioManager().demute();
                this.vc.fastFwd();
                break;
            }
            case 2: {
                this.vc.logger.hmi.log(10000000, 132250, "[MC Video] HardKeyListener");
                this.pressedState = 4;
                this.vc.getAudioManager().demute();
                this.vc.fastBwd();
                break;
            }
            default:
        }
    }
    
    public void cancelTimer(final Timer timer) {
    }
}
