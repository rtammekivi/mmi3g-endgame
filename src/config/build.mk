COMPONENTS += config
config.out := lsd.sh
config.fw := hnav
ifneq ($(filter $(FW),$(config.fw)),)
FW_EXTRA += ifs:mnt/ifs-root/usr/bin/PSSBSSProcess.sh=$O/config/PSSBSSProcess.sh \
            efs:lsd/lsd.sh=$O/config/lsd.sh \
            efs:mme/db/mme_data.sql=$O/config/mme_data.sql \
            ifs:mnt/ifs-root/etc/version/ifs-root-version.txt=$O/config/ifs-root-version.txt \
            efs:etc/version/efs-system-version.txt=$O/config/efs-system-version.txt \
            efs:etc/version/MainUnit-version.txt=$O/config/MainUnit-version.txt
endif
config.deps := version.txt
$(addprefix $O/config/,PSSBSSProcess.sh mme_data.sql pss.cfg ifs-root-version.txt efs-system-version.txt MainUnit-version.txt): $O/config/lsd.sh ;
