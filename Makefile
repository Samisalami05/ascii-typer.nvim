CC := gcc
SRCDIR := src
BUILDDIR := lua/ascii_typer

SRCS := $(shell find $(SRCDIR) -name '*.c')

CFLAGS += -fPIC -shared
LDFLAGS += -lm

# Luajit
CFLAGS += $(shell pkg-config --cflags luajit) 
LDFLAGS += $(shell pkg-config --libs luajit)

# Freetype
CFLAGS += $(shell pkg-config --cflags freetype2)
LDFLAGS += $(shell pkg-config --libs freetype2)

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(BUILDDIR)/native.so $(LDFLAGS)
