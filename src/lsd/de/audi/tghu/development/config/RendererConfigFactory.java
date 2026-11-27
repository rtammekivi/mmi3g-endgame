/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.config;

import de.audi.tghu.development.config.RendererConfigBasic;
import de.audi.tghu.development.config.RendererConfigHigh;
import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public class RendererConfigFactory {
    private static RendererConfigIFC rendererConfig = null;

    public static RendererConfigIFC getRendererConfig(HMITerminalImpl hMITerminalImpl) {
        if (rendererConfig == null) {
            int n = hMITerminalImpl.getLayout().getDistance(1);
            int n2 = hMITerminalImpl.getLayout().getDistance(2);
            if (n == 800 && n2 == 480) {
                rendererConfig = RendererConfigHigh.getInstance();
            } else if (n == 400 && n2 == 240) {
                rendererConfig = RendererConfigBasic.getInstance();
            }
        }
        return rendererConfig;
    }
}

