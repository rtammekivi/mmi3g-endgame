/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.fwhmi.EventQueue;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import java.util.ArrayList;

public class Statistics {
    public static final int STATISTIC_MEMORY_USAGE = 0;
    public static final int STATISTIC_EVENT_QUEUE = 1;
    public static final int STATISTIC_ANIMATION = 2;
    public static final int STATISTIC_SCREEN_INFO = 3;
    public static final int STATISTIC_MIXED_LIST_ITEMS = 4;
    public static final int STATISTIC_MIXED_LIST_CONTROLLER = 5;
    public static final int STATISTIC_APPLICATION_1 = 6;
    public static final int MAX_STATISTIC_TYPES = 7;
    private static final int START_Y = 10;
    private static final int START_X = 2;
    private static final String statisticMemoryUsageString = "Used video-ram";
    private int[][] offsets = new int[7][];
    private TextElement[][] statisticTexts = new TextElement[7][];
    private int[] nextOffsets = new int[]{2, 10};
    private int[] lastMaxWidth = new int[7];
    private int[] lastMaxRows = new int[7];
    private String[][] currentInfos = new String[7][];
    private ArrayList layoutOrder = new ArrayList();
    HWGManager hwgManager;
    HMITerminalImpl terminal;
    private Composite compositeRootStatistic;
    private int compositeRootStatisticID = -1;
    private Font statisticFont = null;
    private static final int statisticRowHeight = 15;
    private static final int statisticColumnSpace = 15;
    private boolean initialized = false;
    private int currentMaxRows = 0;
    private boolean relayoutNeeded = false;

    public Statistics(HWGManager hWGManager, HMITerminalImpl hMITerminalImpl) {
        this.hwgManager = hWGManager;
        this.terminal = hMITerminalImpl;
    }

    private void initialize() {
        this.statisticFont = this.getStatisticFont();
        int n = this.terminal.getLayout().getDistance((int)1);
        int n2 = this.terminal.getLayout().getDistance((int)2);
        this.compositeRootStatistic = this.hwgManager.getComposite((int)n, (int)n2);
        this.compositeRootStatisticID = this.hwgManager.registerContainerComposite((int)-1, (Composite)this.compositeRootStatistic, (int)-100);
        this.initialized = true;
    }

    public Font getStatisticFont() {
        if (this.statisticFont == null) {
            this.statisticFont = this.terminal.getFontLoader().getATIPFont((String)FontLoader.STANDARD_FONT_PLAIN, (int)0, (int)10).getFont();
        }
        return this.statisticFont;
    }

    public void showStatistics(int n, String[] stringArray, boolean bl) {
        if (!this.initialized) {
            this.initialize();
        }
        if (stringArray != null) {
            if (this.currentInfos[n] == null) {
                this.layoutOrder.add((Object)new Integer((int)n));
            }
            this.showInfoText((int)n, stringArray);
            if (this.relayoutNeeded) {
                int n2;
                this.compositeRootStatistic.clearDrawables();
                this.destroyTextElements();
                for (n2 = 0; n2 < 7; ++n2) {
                    this.offsets[n2] = null;
                    this.statisticTexts[n2] = null;
                    this.nextOffsets[0] = 2;
                    this.nextOffsets[1] = 10;
                    this.lastMaxRows[n2] = 0;
                    this.lastMaxWidth[n2] = 0;
                }
                n2 = this.layoutOrder.size();
                int n3;
                for (int i = 0; i < n2; ++i) {
                    n3 = ((Integer)this.layoutOrder.get((int)i)).intValue();
                    this.showInfoText((int)n3, this.currentInfos[n3]);
                }
                this.relayoutNeeded = false;
            }
            if (bl) {
                this.hwgManager.draw();
                this.hwgManager.swapBuffers();
            }
        }
    }

    private void showInfoText(int n, String[] stringArray) {
        this.currentInfos[n] = stringArray;
        boolean bl = false;
        if (this.offsets[n] == null) {
            this.offsets[n] = new int[]{this.nextOffsets[0], this.nextOffsets[1]};
            bl = true;
        }
        this.initializeTextElements((int)n, stringArray);
        int n3 = this.lastMaxWidth[n];
        int n4 = 0;
        int n2;
        for (n2 = 0; n2 < this.statisticTexts[n].length; ++n2) {
            n4 = this.statisticTexts[n][n2].getWidth();
            if (!(n4 <= n3)) {
                n3 = n4;
            }
        }
        if (bl) {
            n2 = this.terminal.getLayout().getDistance((int)1);
            if (this.nextOffsets[0] + n3 > n2) {
                this.nextOffsets[0] = 2;
                this.nextOffsets[1] += (this.currentMaxRows + 1) * 15;
                this.offsets[n] = new int[]{this.nextOffsets[0], this.nextOffsets[1]};
                this.currentMaxRows = 0;
                this.initializeTextElements((int)n, stringArray);
            }
            this.nextOffsets[0] += n3 + 15;
        } else if (this.lastMaxWidth[n] < n3) {
            this.relayoutNeeded = true;
        }
        this.lastMaxWidth[n] = n3;
    }

    private void initializeTextElements(int n, String[] stringArray) {
        int n2;
        if (this.statisticTexts[n] == null) {
            this.statisticTexts[n] = new TextElement[stringArray.length];
            if (this.currentMaxRows < stringArray.length) {
                this.currentMaxRows = stringArray.length;
            }
        }
        if (this.statisticTexts[n].length < stringArray.length) {
            this.relayoutNeeded = true;
            return;
        }
        for (n2 = 0; n2 < stringArray.length; ++n2) {
            if (this.statisticTexts[n][n2] == null) {
                this.statisticTexts[n][n2] = this.hwgManager.getTextElement((Font)this.statisticFont, (String)stringArray[n2], (int)-1);
                this.hwgManager.addDrawable((Drawable)this.statisticTexts[n][n2], (int)0, (int)this.compositeRootStatisticID);
            } else {
                this.statisticTexts[n][n2].setString((String)stringArray[n2]);
            }
            this.statisticTexts[n][n2].setPosition((int)this.offsets[n][0], (int)(this.offsets[n][1] + n2 * 15));
        }
        for (n2 = stringArray.length; n2 < this.statisticTexts[n].length; ++n2) {
            this.statisticTexts[n][n2].setString((String)"");
        }
    }

    public void showStatistics(int n, boolean bl) {
        String[] stringArray;
        switch (n) {
            case 0: {
                stringArray = this.getInfoMemoryUsage();
                break;
            }
            case 1: {
                stringArray = this.getInfoEventQueue();
                break;
            }
            default: {
                stringArray = new String[]{"No statistics for type: " + n};
            }
        }
        this.showStatistics((int)n, stringArray, (boolean)bl);
    }

    private String[] getInfoMemoryUsage() {
        String[] stringArray = new String[2];
        stringArray[0] = statisticMemoryUsageString;
        stringArray[1] = String.valueOf((int)this.hwgManager.getAllocatedVidMem()) + " kbyte";
        return stringArray;
    }

    private String[] getInfoEventQueue() {
        String[] stringArray = new String[3];
        EventQueue eventQueue = EventQueue.getInstance();
        stringArray[0] = "EventQueue length: " + eventQueue.getQueueLength();
        stringArray[1] = "Events per second: " + eventQueue.getEventRate();
        stringArray[2] = "EventQueue load: " + eventQueue.getEventLoad();
        return stringArray;
    }

    public void destroyStatisticElements() {
        if (this.compositeRootStatistic != null) {
            this.compositeRootStatistic.clearDrawables();
            this.hwgManager.deRegisterContainerComposite((int)-1, (int)this.compositeRootStatisticID);
            this.hwgManager.destroyDrawable((Drawable)this.compositeRootStatistic);
            this.compositeRootStatistic = null;
        }
        this.destroyTextElements();
        this.statisticFont = null;
    }

    private void destroyTextElements() {
        TextElement[] textElementArray;
        for (int i = 0; i < this.statisticTexts.length; ++i) {
            textElementArray = this.statisticTexts[i];
            if (textElementArray != null) {
                for (int j = 0; j < textElementArray.length; ++j) {
                    if (textElementArray[j] != null) {
                        this.hwgManager.destroyDrawable((Drawable)textElementArray[j]);
                        textElementArray[j] = null;
                    }
                }
            }
        }
    }
}

