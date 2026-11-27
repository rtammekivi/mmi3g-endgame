/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiTitle;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiController
extends AbstractWidget
implements CombiWidget,
TimerListener {
    private static final int MODE_TITLE = 0;
    private static final int MODE_TAPTY = 1;
    private static final int MODE_SDS = 2;
    public static final int PROCESSINGMODE_KEYTURNED = 1;
    public static final int PROCESSINGMODE_KEYPRESSED = 2;
    private CombiTitle[] titles = null;
    private CombiTitle taPty = null;
    private CombiTitle sds = null;
    private int statusTAPTY = 0;
    private int statusSDS = 0;
    private int mode = 0;
    private int autoExitEvent = 0;
    private int processingMode = 3;
    private long deferredAutoExitTime = -1L;
    private Timer deferredAutoExitTimer = null;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.taPty != null) {
            this.statusTAPTY = this.taPty.getStatus();
        } else {
            CombiUtil.getLogChannel().log(10000000, "CombiController#connected() - TA-PTY status widget not found");
        }
        if (this.sds != null) {
            this.statusSDS = this.sds.getStatus();
        } else {
            CombiUtil.getLogChannel().log(10000000, "CombiController#connected() - SDS status widget not found");
        }
        this.updateMode();
    }

    public void disconnecting() {
        if (this.deferredAutoExitTimer != null && !this.deferredAutoExitTimer.isCanceled()) {
            this.deferredAutoExitTimer.cancel();
        }
        super.disconnecting();
    }

    public void setTitles(CombiTitle[] combiTitleArray, CombiTitle combiTitle, CombiTitle combiTitle2) {
        this.titles = combiTitleArray;
        this.taPty = combiTitle;
        this.sds = combiTitle2;
        if (combiTitleArray != null) {
            for (int i = 0; i < combiTitleArray.length; ++i) {
                combiTitleArray[i].setCombiController(this);
            }
        }
        if (combiTitle != null) {
            combiTitle.setCombiController(this);
        }
        if (combiTitle2 != null) {
            combiTitle2.setCombiController(this);
        }
    }

    public void combiTitleStatusChanged(int n, int n2) {
        CombiUtil.getLogChannel().log(1000000, "CombiController#combiTitleStatusChanged - type: %1, status: %2", (long)n, (long)n2);
        switch (n) {
            case 2: {
                this.statusTAPTY = n2;
                break;
            }
            case 3: {
                this.statusSDS = n2;
                break;
            }
            default:
        }
        this.updateMode();
    }

    private void updateMode() {
        boolean bl = false;
        boolean bl2 = false;
        boolean bl3 = false;
        if (this.statusTAPTY != 0) {
            this.mode = 1;
            bl2 = true;
        } else if (this.statusSDS != 0) {
            this.mode = 2;
            bl3 = true;
        } else {
            this.mode = 0;
            bl = true;
        }
        if (this.titles != null) {
            for (int i = 0; i < this.titles.length; ++i) {
                this.titles[i].setActive(bl);
            }
        } else {
            CombiUtil.getLogChannel().log(100000, "CombiController#updateMode() - titles not found!");
        }
        if (this.taPty != null) {
            this.taPty.setActive(bl2);
        } else {
            CombiUtil.getLogChannel().log(100000, "CombiController#updateMode() - taPty not found!");
        }
        if (this.sds != null) {
            this.sds.setActive(bl3);
        } else {
            CombiUtil.getLogChannel().log(100000, "CombiController#updateMode() - sds not found!");
        }
        CombiUtil.getLogChannel().log(10000000, "CombiController#updateMode() - current mode: %1", (long)this.mode);
    }

    public void render(RedrawContext redrawContext) {
    }

    public void keyPressed(KeyEvent keyEvent) {
        CombiUtil.getLogChannel().log(10000000, "CombiController#keyPressed() - mode: %1, autoExitEvent: %2", (long)this.mode, (long)this.autoExitEvent);
        if (this.mode == 1 && keyEvent.getKeyCode() == 20) {
            if (this.taPty != null) {
                this.taPty.keyPressed(keyEvent);
            } else {
                CombiUtil.getLogChannel().log(10000, "CombiController#keyPressed() - MODE_TAPTY and INC_ROLLER_LEFT but no TA-PTY status widget found!");
            }
            keyEvent.consume();
        } else if (this.autoExitEvent != 0 && this.process(2)) {
            keyEvent.consume();
            this.triggerDeferredAutoExit();
        } else {
            super.keyPressed(keyEvent);
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        CombiUtil.getLogChannel().log(10000000, "CombiController#keyTurned() - autoExitEvent: %1", (long)this.autoExitEvent);
        if (this.autoExitEvent != 0 && this.process(1)) {
            wheelButtonEvent.consume();
            this.triggerDeferredAutoExit();
        } else {
            super.keyTurned(wheelButtonEvent);
        }
    }

    public void setAutoExitEvent(int n) {
        this.autoExitEvent = n;
    }

    public void setProcessingMode(int n) {
        this.processingMode = n;
    }

    private boolean process(int n) {
        return (this.processingMode & n) == n;
    }

    public void setDeferredAutoExitTime(long l) {
        this.deferredAutoExitTime = l;
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.children != null) {
            CombiWidget combiWidget = null;
            int n = this.children.size();
            for (int i = 0; i < n; ++i) {
                combiWidget = (CombiWidget)this.children.get(i);
                combiWidget.addDirtyCombiElements(combiElementBank, bl);
                combiWidget.setDirtyFlag(false);
            }
        }
    }

    public boolean isCell() {
        return false;
    }

    public boolean isFrame() {
        return false;
    }

    public void setDirtyFlag(boolean bl) {
    }

    public void setLogicalWidgetID(int n) {
    }

    private void triggerDeferredAutoExit() {
        CombiUtil.getLogChannel().log(10000000, "CombiController#triggerDeferredAutoExit() - deferredAutoExitTime: %1", this.deferredAutoExitTime);
        if (this.deferredAutoExitTime == -1L) {
            CombiUtil.getLogChannel().log(100000000, "CombiController#triggerDeferredAutoExit - fireSMEvent autoExitEvent: %1 into SM", (long)this.autoExitEvent);
            this.fireSMEvent(this.terminal.getTerminalID(), this.autoExitEvent);
        } else {
            if (this.deferredAutoExitTimer == null) {
                this.deferredAutoExitTimer = new Timer(this.deferredAutoExitTime, true, this);
            }
            if (this.deferredAutoExitTimer.isRunning()) {
                CombiUtil.getLogChannel().log(10000000, "CombiController#triggerDeferredAutoExit() - timer already running!");
            } else {
                this.deferredAutoExitTimer.restart();
            }
        }
    }

    public void cancelTimer(Timer timer) {
        CombiUtil.getLogChannel().log(100000000, "CombiController#cancelTimer timer: %1", (Object)timer);
    }

    public void fireTimer(Timer timer) {
        if (timer == this.deferredAutoExitTimer) {
            CombiUtil.getLogChannel().log(10000000, "CombiController#fireTimer - deferredAutoExitTimer expired. autoExitEvent: %1", (long)this.autoExitEvent);
            this.fireSMEvent(this.terminal.getTerminalID(), this.autoExitEvent);
        } else {
            CombiUtil.getLogChannel().log(100000, "CombiController#fireTimer unknown timer fired: %1", (Object)timer);
        }
    }
}

