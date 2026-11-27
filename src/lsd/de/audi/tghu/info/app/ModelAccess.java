/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app;

import de.audi.tghu.info.app.InfoModelBank;

public class ModelAccess {
    private static final InfoModelBank models = new InfoModelBank();

    public static InfoModelBank getModels() {
        return models;
    }
}

