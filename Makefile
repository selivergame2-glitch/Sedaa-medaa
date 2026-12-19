# SGDK project makefile. Set GDK to your SGDK installation directory.
GDK ?= $(SGDK)
ifeq ($(strip $(GDK)),)
$(error Set GDK to your SGDK folder, e.g. export GDK=/opt/sgdk)
endif
include $(GDK)/makefile.gen
