PREFIX ?= /usr/local
INCDIR = $(PREFIX)/include/nostd

.PHONY: install uninstall

install:
	install -d $(INCDIR)
	install -m 644 src/*.h $(INCDIR)/

uninstall:
	rm -rf $(INCDIR)
