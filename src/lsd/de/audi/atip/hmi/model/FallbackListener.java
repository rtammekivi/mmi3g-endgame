/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.BrowserListener;
import de.audi.atip.hmi.model.DynamicListModelListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.model.MetricsListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.model.SlidingListModelListener;
import de.audi.atip.hmi.model.SpellerListenerAsia;
import de.audi.atip.hmi.model.TooltipListener;

public class FallbackListener
implements SpellerListenerAsia,
RangeListener,
SlidingListModelListener,
DynamicListModelListener,
BrowserListener,
ListListener,
MatchSpellerListener,
MetricsListener,
TooltipListener {
    public void tooltipDataRequested(int n, int n2, int n3, boolean bl) {
    }

    public void tooltipDataRequested(int n, int n2, ListRow listRow, boolean bl) {
    }

    public void tooltipHidden(int n, int n2) {
    }

    public void tooltipVisible(int n, int n2) {
    }

    public void metricsUpdated(int n) {
    }

    public void textChanged(int n, String string, char c) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
    }

    public void keyPressed(int n, int n2) {
    }

    public void keyReleased(int n, int n2) {
    }

    public void keyTyped(int n, int n2) {
    }

    public void moveE(int n, int n2) {
    }

    public void moveMiddle(int n) {
    }

    public void moveN(int n, int n2) {
    }

    public void moveNE(int n, int n2) {
    }

    public void moveNW(int n, int n2) {
    }

    public void moveS(int n, int n2) {
    }

    public void moveSE(int n, int n2) {
    }

    public void moveSW(int n, int n2) {
    }

    public void moveW(int n, int n2) {
    }

    public void requestRowsAfter(int n, ListRow listRow, int n2) {
    }

    public void requestRowsBefore(int n, ListRow listRow, int n2) {
    }

    public void itemReleased(int n, ListRow listRow, int n2) {
    }

    public void runningOutOfData(int n, ListRow listRow, int n2) {
    }

    public void fastScrolling(int n, byte by, ListRow listRow) {
    }

    public void itemFocused(int n, ListRow listRow, int n2, int n3) {
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
    }

    public void rebuildListFromEnd(int n) {
    }

    public void rebuildListFromStart(int n) {
    }

    public void scrollingActive(int n, boolean bl) {
    }

    public void decrement(int n, int n2) {
    }

    public void increment(int n, int n2) {
    }

    public void textChanged(int n, String string, String string2) {
    }

    public void textChanged(int n, String string, String string2, char c) {
    }

    public void commandPressed(int n, int n2) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
    }

    public void textChanged(int n, String string) {
    }
}

