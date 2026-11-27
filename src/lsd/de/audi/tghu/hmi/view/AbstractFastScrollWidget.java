/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.FastScrollingModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public abstract class AbstractFastScrollWidget
extends AbstractWidget {
    private static final int[][] FAST_SCROLL_TABLE = new int[][]{{51, 5}, {101, 20}, {301, 30}, {1001, 40}, {5001, 50}, {1000000, 100}};
    protected static final int minScrollerTicks = 2;
    protected static final int MAX_SCROLLER_TICKS = 48;
    protected static final int[] defaultScrollerTicks = new int[]{6, 4};
    protected static final int MIN_SCROLLER_PERIOD = 5;
    protected static final int MAX_SCROLLER_PERIOD = 3000;
    protected static final int DEFAULT_SCROLLER_PERIOD = 400;
    protected long[] ticks = new long[48];
    protected int scrollerTicks = 5;
    protected int scrollerPeriod = 400;
    protected static int[] timerID = new int[]{-1, -1};
    protected int lastTick = 0;
    private int tickCount = 0;
    protected int direction = 1;
    protected int currentValue = 0;
    protected int minValue = 0;
    protected int maxValue = 1;
    protected int tableMaxIndex = 0;
    public static final int TEXT_INDEX_CURRENT = 0;
    public static final int TEXT_INDEX_OVERALL = 1;
    protected int[] textIDs = null;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        if (this.model != null) {
            this.currentValue = ((FastScrollingModelGUI)this.model).getValue();
            this.limitsChanged();
        }
        this.ticks = new long[this.scrollerTicks];
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.resetIncrement();
        this.propagateDisconnecting();
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && this.hasState(36) && keyEvent.getKeyCode() == 17 && this.model != null) {
            if (this.model.getModelType() == 14) {
                keyEvent.consume();
                FastScrollingModelGUI fastScrollingModelGUI = (FastScrollingModelGUI)this.model;
                fastScrollingModelGUI.keyPressed();
                fastScrollingModelGUI.keyTyped();
            } else {
                AbstractWidget.logChannel.log(10000, "AbstractFastScrollWidget#keyPressed unknown modelType %1", (long)this.model.getModelType());
            }
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        AbstractWidget.logChannel.log(10000000, "AbstractFastScrollWidget#keyTurned called");
        if (!wheelButtonEvent.isConsumed() && this.hasState(36)) {
            wheelButtonEvent.consume();
            int n = wheelButtonEvent.getDirection();
            int n2 = wheelButtonEvent.getClickCount();
            int n3 = 0;
            switch (n) {
                default: {
                    AbstractWidget.logChannel.log(100000, "AbstractFastScrollWidget#keyTurned unknown direction in turn event - direction: %1", (long)this.direction);
                }
                case 1: {
                    AbstractWidget.logChannel.log(10000000, "AbstractFastScrollWidget#keyTurned direction: LEFT_TURN clickCount: %1", (long)n2);
                    if (this.direction != 1) {
                        this.resetIncrement();
                        this.direction = 1;
                    }
                    n3 = this.incListPosition(n2);
                    break;
                }
                case 0: {
                    AbstractWidget.logChannel.log(10000000, "AbstractFastScrollWidget#keyTurned direction: RIGHT_TURN clickCount: %1", (long)n2);
                    if (this.direction != 0) {
                        this.resetIncrement();
                        this.direction = 0;
                    }
                    n3 = this.decListPosition(n2);
                }
            }
            this.currentValue = this.keepPositionValid(n3);
            if (this.model != null && this.model.getModelType() == 14) {
                ((FastScrollingModelGUI)this.model).setValueHit(this.currentValue);
            }
        }
    }

    private void pushIncrement(long l) {
        this.lastTick = (this.lastTick + 1) % this.scrollerTicks;
        this.ticks[this.lastTick] = l;
        if (this.tickCount < this.scrollerTicks) {
            ++this.tickCount;
        }
    }

    private int incListPosition(int n) {
        long l = System.currentTimeMillis();
        int n2;
        for (n2 = 0; n2 < n; ++n2) {
            this.pushIncrement(l);
        }
        n2 = this.calculateSectionSize();
        int n3 = n * n2;
        int n4 = this.currentValue + n * n2;
        n4 = n4 / n3 * n3;
        AbstractWidget.logChannel.log(10000000, "AbstractFastScrollingWidget#incListPosition sectionSize: %1 targetValue: %2", (long)n2, (long)n4);
        return n4;
    }

    private int decListPosition(int n) {
        long l = System.currentTimeMillis();
        int n2;
        for (n2 = 0; n2 < n; ++n2) {
            this.pushIncrement(l);
        }
        n2 = this.calculateSectionSize();
        int n3 = n * n2;
        int n4 = this.currentValue - n * n2;
        n4 = n4 / n3 * n3;
        if (this.currentValue - n4 > n2) {
            n4 += n2;
        }
        AbstractWidget.logChannel.log(10000000, "AbstractFastScrollingWidget#decListPosition sectionSize: %1 targetValue: %2", (long)n2, (long)n4);
        return n4;
    }

    private int keepPositionValid(int n) {
        if (n > this.maxValue) {
            n = this.maxValue;
        } else if (n < this.minValue) {
            n = this.minValue;
        }
        return n;
    }

    private int calculateSectionSize() {
        int n = this.calculateCurrentTicks();
        float f = (float)n / (float)this.scrollerTicks;
        AbstractWidget.logChannel.log(10000000, "AbstractFastScrollWidget#calculateSectionSize currentTicks: %1 scrollerTicks: %2 tableIndexRatio: %3", (double)n, (double)this.scrollerTicks, (double)f);
        int n2 = 0;
        if (n > 1) {
            n2 = (int)((float)this.tableMaxIndex * f + 0.5f);
        }
        return FAST_SCROLL_TABLE[n2][1];
    }

    private int calculateCurrentTicks() {
        int n = this.lastTick;
        long l = 0L;
        int n2 = 1;
        int n3 = this.ticks.length - 1;
        n3 = this.tickCount < n3 ? this.tickCount : n3;
        for (int i = 0; i < n3; ++i) {
            long l4 = this.ticks[n--];
            if (n < 0) {
                n = this.ticks.length - 1;
            }
            long l2 = this.ticks[n];
            long l3 = l4 - l2;
            if (l + l3 < 400L) {
                ++n2;
                l = l + l3;
            } else {
                break;
            }
        }
        return n2;
    }

    private void resetIncrement() {
        this.direction = -1;
        this.lastTick = 0;
        this.tickCount = 0;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (this.model == null || modelUpdateEvent == null) {
            AbstractWidget.logChannel.log(10000, "AbstractFastScrollWidget#processModelUpdateEvent model or event is null - model is: %1 event is: %2", (Object)this.model, (Object)modelUpdateEvent);
            return;
        }
        block0 : switch (modelUpdateEvent.getModelType()) {
            case 14: {
                switch (modelUpdateEvent.getUpdateType()) {
                    case 1: {
                        AbstractWidget.logChannel.log(10000000, "AbstractFastScrollWidget#processModelUpdateEvent VALUE_UPDATED called - currentValue: %1 - ignoring event", (long)((FastScrollingModelGUI)this.model).getValue());
                        break block0;
                    }
                    case 4: {
                        this.limitsChanged();
                        AbstractWidget.logChannel.log(10000000, "AbstractFastScrollWidget#processModelUpdateEvent LIMITS_CHANGED called - minValue: %1 maxValue: %2", (long)this.minValue, (long)this.maxValue);
                        break block0;
                    }
                    case 2: {
                        AbstractWidget.logChannel.log(10000000, "AbstractFastScrollWidget#processModelUpdateEvent STATUS_CHANGED called - not implemented - no action");
                        break block0;
                    }
                }
                AbstractWidget.logChannel.log(10000, "AbstractFastScrollWidget#processModelUpdateEvent unknown event received");
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractFastScrollWidget#processModelUpdateEvent model type is not supported - model: %1", (long)this.model.getModelType());
            }
        }
    }

    private void limitsChanged() {
        FastScrollingModelGUI fastScrollingModelGUI = (FastScrollingModelGUI)this.model;
        this.minValue = fastScrollingModelGUI.getMinimum();
        this.maxValue = fastScrollingModelGUI.getMaximum();
        int n = this.maxValue - this.minValue;
        this.tableMaxIndex = FAST_SCROLL_TABLE.length - 1;
        for (int i = 0; i < FAST_SCROLL_TABLE.length; ++i) {
            if (!(FAST_SCROLL_TABLE[i][0] <= n)) {
                this.tableMaxIndex = i;
                break;
            }
        }
    }

    public void setTextIDs(int[] nArray) {
        this.textIDs = nArray;
    }
}

