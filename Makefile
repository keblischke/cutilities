NAME       := cutilities

CC         := gcc
AR         := gcc-ar
DOXYGEN    := doxygen
OPEN       := xdg-open
PACKAGES   :=

SRC_DIR    := src
INC_DIR    := include
MODE       ?= debug

BUILD_DIR  := build/$(MODE)
LIB_DIR    := lib/$(MODE)
STATIC_LIB := $(LIB_DIR)/lib$(NAME).a
SHARED_LIB := $(LIB_DIR)/lib$(NAME).so

SOURCES    := $(shell find $(SRC_DIR) -type f -name '*.c')
OBJECTS    := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))
DEPS       := $(OBJECTS:.o=.d)

PKG_CFLAGS := $(if $(PACKAGES),$(shell pkg-config --cflags $(PACKAGES)))
PKG_LIBS   := $(if $(PACKAGES),$(shell pkg-config --libs $(PACKAGES)))

CPPFLAGS   := -I$(INC_DIR) $(PKG_CFLAGS)
CFLAGS     := -std=c23 -fPIC -Wall -Wextra -Wpedantic -Werror \
              -Wshadow -Wconversion -Wsign-conversion \
              -Wmissing-prototypes -Wformat=2 -Wundef \
              -Wswitch-enum -Wdouble-promotion \
              -Wa,--noexecstack
LDFLAGS    := -Wl,-z,relro,-z,now
LDLIBS     := $(PKG_LIBS)

ifeq ($(MODE),debug)
    CPPFLAGS += -DDEBUG
    CFLAGS   += -O0 -g3 -fno-omit-frame-pointer -fsanitize=address,undefined
    LDFLAGS  += -g -fsanitize=address,undefined
else ifeq ($(MODE),release)
    CPPFLAGS += -DNDEBUG
    CFLAGS   += -O3 -fno-semantic-interposition -flto=auto -ffat-lto-objects \
                -ffunction-sections -fdata-sections
    LDFLAGS  += -fno-semantic-interposition -flto=auto -Wl,--gc-sections -Wl,--strip-all
else
    $(error Invalid MODE '$(MODE)'; expected 'debug' or 'release')
endif

.DEFAULT_GOAL := build

.PHONY: build static shared release docs run-docs clean

build: static shared

static: $(STATIC_LIB)

shared: $(SHARED_LIB)

release:
	@$(MAKE) build MODE=release

clean:
	rm -rf build/ lib/

$(STATIC_LIB): $(OBJECTS)
	@mkdir -p $(@D)
	$(AR) rcs $@ $^

$(SHARED_LIB): $(OBJECTS)
	@mkdir -p $(@D)
	$(CC) -shared $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)
