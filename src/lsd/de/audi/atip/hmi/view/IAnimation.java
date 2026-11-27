/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.view;

import de.audi.atip.hmi.view.AnimationListener;

public interface IAnimation {
    public static final float MIN_DIFFERENCE = 1.0E-7f;
    public static final int ANIMATION_LINEAR = 0;
    public static final int ANIMATION_DYNAMIC = 1;
    public static final int TYPE_MENU_PAGE_FLIP = 0;
    public static final int TYPE_CURSORBAR_ANIMATION = 1;
    public static final int TYPE_COMBOBOX_MORPHING = 2;
    public static final int TYPE_COMBOBOX_CURSOR_ANIMATION = 3;
    public static final int TYPE_SCREEN_CHANGE = 4;
    public static final int TYPE_SPELLER_CURSOR_ANIMATION = 5;
    public static final int TYPE_ROTARY_CURSOR_ANIMATION = 6;
    public static final int TYPE_SCREEN_FADING = 7;
    public static final int TYPE_WAIT_FADING = 8;
    public static final int TYPE_MIXED_LIST_SHOW = 9;
    public static final int TYPE_MIXED_LIST_UPDATE = 10;
    public static final int TYPE_MENU_PAGE_FLIP_INFINITE = 11;
    public static final int TYPE_SIDEBAR_MORPHING = 13;
    public static final int TYPE_SIDEBAR_CURSOR = 14;
    public static final int TYPE_IMPORT_PROGRESS = 15;
    public static final int TYPE_POPIN_KLIMA = 17;
    public static final int TYPE_FADE_STANDARD = 18;
    public static final int TYPE_HMI_OVERLAY_CROSS_FADING = 19;
    public static final int TYPE_SCREEN_CHANGE_FISHCAN_MOVE = 20;
    public static final int TYPE_SCREEN_CHANGE_FISHCAN_MOVE_CROSS_FADING = 21;
    public static final int TYPE_SCREEN_CHANGE_FISHCAN_MOVE_WITH_BACKGROUNDFADING = 22;
    public static final int TYPE_SCREEN_CHANGE_FISHCAN_MOVE_CROSS_FADING_WITH_BACKGROUNDFADING = 23;
    public static final int TYPE_SCREEN_CHANGE_FAKE_ANIMATION = 24;
    public static final int TYPE_NO_ANIMATION = 25;
    public static final int TYPE_SCROLLBAR_ANIMATION = 26;
    public static final int TYPE_WIZARD_PAGEFLIP = 27;
    public static final int TYPE_DIALOG_VERTICAL = 28;
    public static final int TYPE_DIALOG_HORIZONTAL = 29;
    public static final int TYPE_WIZARD_HIGHLIGHT_ANIMATION = 30;
    public static final int TYPE_DRAWER_OPEN_ANIMATION = 31;
    public static final int NUM_ANIMATION_TYPES = 32;
    public static final int POS_FACTOR = 0;
    public static final int POS_MIN_STEP = 1;
    public static final int POS_MAX_STEP_QUOTIENT = 2;
    public static final int POS_MIN_DURATION = 3;
    public static final int POS_MAX_DURATION = 4;
    public static final int POS_INITIAL_DELAY = 5;
    public static final int APPROX_MIN_TIME_FOR_STEP = 20;

    public void startScreenChangeAnimation(int var1, boolean var2);

    public void setScreenChangeType(int var1);

    public void addListener(AnimationListener var1);
}

