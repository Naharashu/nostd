PREFIX ?= /usr/local
INCDIR = $(PREFIX)/include/nostd

.PHONY: install uninstall

install:
	install -d $(INCDIR)
	install -m 644 src/* $(INCDIR)/

uninstall:
	rm -rf $(INCDIR)
