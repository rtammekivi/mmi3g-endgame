/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractButtonWidget;

public interface IButtonManager {
    public void pressed(AbstractButtonWidget var1, boolean var2);

    public void enabledStateChanged(AbstractButtonWidget var1, boolean var2);
}

