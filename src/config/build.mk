COMPONENTS += config
config.out := lsd.sh
FW_EXTRA += ifs:mnt/ifs-root/usr/bin/PSSBSSProcess.sh=$O/config/PSSBSSProcess.sh \
            efs:lsd/lsd.sh=$O/config/lsd.sh \
            efs:mme/db/mme_data.sql=$O/config/mme_data.sql \
            efs+:etc/pss.cfg=$O/config/pss.cfg \
            efs+:etc/pss_pcm.cfg=$O/config/pss_pcm.cfg \
            ifs:mnt/ifs-root/sbin/mcd.cfg=$O/config/mcd.cfg \
            ifs:mnt/ifs-root/etc/version/ifs-root-version.txt=$O/config/ifs-root-version.txt \
            efs:etc/version/efs-system-version.txt=$O/config/efs-system-version.txt \
            efs:etc/version/MainUnit-version.txt=$O/config/MainUnit-version.txt
config.deps := version.txt
$(addprefix $O/config/,PSSBSSProcess.sh mme_data.sql pss.cfg pss_pcm.cfg mcd.cfg ifs-root-version.txt efs-system-version.txt MainUnit-version.txt): $O/config/lsd.sh ;
