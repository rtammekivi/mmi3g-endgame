SHELL := bash
.SHELLFLAGS := -euo pipefail -c
.DELETE_ON_ERROR:
.SUFFIXES:
MAKEFLAGS += --no-builtin-rules --output-sync=target

O := out/build
FW_PKG ?= $(CURDIR)/fw

COMPONENTS :=
TREES :=
$(foreach f,$(sort $(wildcard src/*/build.mk)) $(sort $(wildcard sdcard/*/build.mk)),\
    $(eval include $f)\
    $(foreach c,$(COMPONENTS),$(if $($c.dir),,$(eval $c.dir := $(patsubst %/,%,$(dir $f))))))

QNX_PROGS := $(sort $(patsubst qnx/%/,%,$(dir $(wildcard qnx/*/*.c))))

files = $(subst $$,$$$$,$(shell find $1 -type f 2>/dev/null))
tools_of = $(sort $(wildcard $(shell grep -ho 'tools/[A-Za-z0-9_.-]*' $1 $(wildcard $(shell grep -o 'tools/[A-Za-z0-9_.-]*\.sh' $1)))))
VERIFIED = $(foreach c,$(COMPONENTS),$(if $($c.orig),$c))
TOOLCHAIN := flake.nix flake.lock $(wildcard nix/* qnx/libgcc/* qnx/crt/* qnx/slog/*)

.DEFAULT_GOAL := all
.PHONY: all trees firmware fw fw-j2c release verify fw-verify clean list $(COMPONENTS) $(VERIFIED:%=%-verify) $(TREES:%=%.ref) $(QNX_PROGS:%=qnx-%)

FIRMWARE := firmware/$(word 2,$(shell head -1 layout/firmware.sha256))
reads_fw = $(shell grep -lqs 'firmware/' $1 && echo $(FIRMWARE))

define component
$1: $O/$1/$($1.out)
$O/$1/$($1.out): $(call files,$($1.dir) $($1.deps)) $(wildcard layout/$1.* layout/so/*) $(call tools_of,$($1.dir)/build.sh) $(TOOLCHAIN) | $(call reads_fw,$($1.dir)/build.sh $(call tools_of,$($1.dir)/build.sh))
	$($1.dir)/build.sh $(CURDIR)/$O/$1
endef
$(foreach c,$(COMPONENTS),$(eval $(call component,$c)))

define verify
$1-verify: $O/$1/$($1.out)
	tools/verify.sh $$< $($1.orig) $(if $($1.differs),'$($1.differs)')
endef
$(foreach c,$(VERIFIED),$(eval $(call verify,$c)))

define tree
$1.ref: $O/$1.tree/$1.ref
$O/$1.tree/$1.ref: $(call files,src/$1) layout/$1.bodies $(call tools_of,tools/treebuild.sh) tools/treebuild.sh | $(FIRMWARE)
	tools/treebuild.sh $1 $(CURDIR)/$O/$1.tree
endef
$(foreach t,$(TREES),$(eval $(call tree,$t)))

define qnx
qnx-$1: $O/qnx-$1/$1
$O/qnx-$1/$1: $(wildcard qnx/$1/* qnx/*.S) qnx/build.sh
	qnx/build.sh $1 $(CURDIR)/$O/qnx-$1
endef
$(foreach p,$(QNX_PROGS),$(eval $(call qnx,$p)))

FW_IMAGE := 3gh-k0257/0257_6---5th_3_MU9308_
fw_of = $(patsubst $(FW_IMAGE)ifs-root_41/%,ifs:%,$(filter $(FW_IMAGE)ifs-root_41/%,$1))$(patsubst $(FW_IMAGE)efs-system_41/%,efs:%,$(filter $(FW_IMAGE)efs-system_41/%,$1))
FW_FILES := $(foreach c,$(VERIFIED),$(if $(call fw_of,$($c.orig)),$(call fw_of,$($c.orig))=$O/$c/$($c.out))) \
            $(foreach t,$(TREES),$(if $($t.tree.fw),$(word 1,$($t.tree.fw)):$(word 2,$($t.tree.fw))=$O/$t.tree/$t.ref)) \
            $(FW_EXTRA)

all: $(COMPONENTS)

trees: $(TREES:%=%.ref)

fw: $(foreach f,$(FW_FILES),$(lastword $(subst =, ,$f))) version.txt
	tools/pack_fw.sh "$(FW_PKG)" $(CURDIR)/$O/fw $(FW_FILES)

$O/j2c/lsd-j2c: $O/lsd/lsd.jxe tools/j2c.py tools/j2c_sh4.sh tools/j2c_hmi.sh $(wildcard src/j2c/rt/*) $(TOOLCHAIN)
	tools/j2c_hmi.sh $O/lsd/lsd.jar $(CURDIR)/$O/j2c

fw-j2c: $(foreach f,$(FW_FILES),$(lastword $(subst =, ,$f))) version.txt $O/j2c/lsd-j2c
	python3 -I tools/jxe_res.py $O/lsd/lsd.jxe $O/j2c/lsd.jxe
	tools/pack_fw.sh "$(FW_PKG)" $(CURDIR)/$O/fw-j2c $(filter-out ifs:mnt/ifs-root/lsd/lsd.jxe=%,$(FW_FILES)) \
	    ifs:mnt/ifs-root/lsd/lsd.jxe=$O/j2c/lsd.jxe ifs-:mnt/ifs-root/j9 ifs+:mnt/ifs-root/lsd/lsd-j2c=$O/j2c/lsd-j2c
	python3 -I tools/ifs_room.py $O/fw-j2c/card/MU9308/ifs-root/41/default/ifs-root.ifs

release: fw
	tools/release.sh "$(FW_PKG)" $O/fw/card $O/mmi3g-endgame-$(shell sed -n 's/^ifs-root=//p' version.txt).zip

firmware $(FIRMWARE):
	tools/unpack_fw.sh "$(FW_PKG)" $(CURDIR)/firmware

verify: $(VERIFIED:%=%-verify)

FW_IMAGES := ifs=MU9308/ifs-root/41/default/ifs-root.ifs efs=MU9308/efs-system/41/default/efs-system.efs
fw_image = $(patsubst $(firstword $(subst :, ,$1))=%,%,$(filter $(firstword $(subst :, ,$1))=%,$(FW_IMAGES)))
FW_DIFFERS = $(sort $(foreach c,$(VERIFIED),$(if $($c.differs),$(if $(call fw_of,$($c.orig)),$(call fw_image,$(call fw_of,$($c.orig)))=$c))))

fw-verify: fw verify
	tools/fw_verify.sh $O/fw/card $(FW_DIFFERS)

list:
	@echo "components: $(COMPONENTS)"
	@echo "verify:     $(VERIFIED:%=%-verify) fw-verify"
	@echo "trees:      $(TREES:%=%.ref)"
	@echo "qnx:        $(QNX_PROGS:%=qnx-%)"

clean:
	rm -rf $O

