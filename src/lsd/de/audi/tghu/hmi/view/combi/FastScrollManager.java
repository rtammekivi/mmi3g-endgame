/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.SlidingListModelGUI;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.WidgetConstants;

public class FastScrollManager
implements WidgetConstants {
    private final LogChannel logChannel;
    private final long[] ticks;
    private final int scrollerTicks;
    private final int scrollerPeriod;
    private final SlidingListModelGUI slidingListModel;
    private final ButtonModelGUI fastScrollTriggerModel;
    private int tickCount = 0;
    private int lastTickIndex = 0;
    private int direction = -1;

    public FastScrollManager(LogChannel logChannel, SlidingListModelGUI slidingListModelGUI, ButtonModelGUI buttonModelGUI, int n, int n2) {
        this.logChannel = logChannel;
        this.slidingListModel = slidingListModelGUI;
        this.fastScrollTriggerModel = buttonModelGUI;
        this.scrollerTicks = n;
        this.scrollerPeriod = n2;
        this.ticks = new long[n];
    }

    public boolean handleFastScroll(final int n, final int n2) {
        if (!this.slidingListModel.isFastScrollingEnabled()) {
            return false;
        }
        switch (n) {
            default: {
                this.logChannel.log(100000, "FastScrollManager#handleFastScroll unknown direction in turn event - direction: %1", this.direction);
            }
            case 1: {
                this.logChannel.log(10000000, "FastScrollManager#handleFastScroll direction: LEFT_TURN clickCount: %1", n2);
                if (this.direction != 1) {
                    this.resetIncrement();
                    this.direction = 1;
                    break;
                }
                break;
            }
            case 0: {
                this.logChannel.log(10000000, "FastScrollManager#handleFastScroll direction: RIGHT_TURN clickCount: %1", n2);
                if (this.direction != 0) {
                    this.resetIncrement();
                    this.direction = 0;
                    break;
                }
                break;
            }
        }
        if (n == 1 && this.slidingListModel.isEndOfList(1)) {
            return false;
        }
        if (n == 0 && this.slidingListModel.isEndOfList(-1)) {
            return false;
        }
        final long currentTimeMillis = System.currentTimeMillis();
        for (int i = 0; i < n2; ++i) {
            this.pushIncrement(currentTimeMillis);
        }
        final int calculateCurrentTicks = this.calculateCurrentTicks();
        if (this.fastScrollTriggerModel != null) {
            this.logChannel.log(10000000, "FastScrollManager#handleFastScroll currentTicks: %1, scrollerTicks: %2; currentTicks/scrollerTicks: %3 (==1 - fastScroll is triggered)", calculateCurrentTicks, this.scrollerTicks, calculateCurrentTicks / this.scrollerTicks);
            if (calculateCurrentTicks / this.scrollerTicks >= 1) {
                this.fastScrollTriggerModel.keyPressed();
                this.fastScrollTriggerModel.keyTyped();
                return true;
            }
        }
        else {
            this.logChannel.log(10000, "FastScrollManager#handleFastScroll configured model is null");
        }
        return false;
    }

    private void pushIncrement(long l) {
        this.lastTickIndex = (this.lastTickIndex + 1) % this.scrollerTicks;
        this.ticks[this.lastTickIndex] = l;
        if (this.tickCount < this.scrollerTicks) {
            ++this.tickCount;
        }
    }

    private int calculateCurrentTicks() {
        int n = this.lastTickIndex;
        long l = 0L;
        int n2 = 1;
        for (int i = 0; i < this.ticks.length - 1; ++i) {
            long l5 = this.ticks[n--];
            if (n < 0) {
                n = this.ticks.length - 1;
            }
            long l2 = this.ticks[n];
            long l3 = l5 - l2;
            long l4 = l + l3;
            if (0L <= l4 && l4 < (long)this.scrollerPeriod) {
                ++n2;
                l += l3;
            } else {
                break;
            }
        }
        return n2;
    }

    private void resetIncrement() {
        this.direction = -1;
        this.lastTickIndex = 0;
        this.tickCount = 0;
    }
}

