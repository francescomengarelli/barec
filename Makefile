TARGET_NAME := barec

SRC_DIR := src
INCLUDE_DIR := include
BASE_BUILD_DIR := build

CONFIG ?= release

BUILD_DIR := $(BASE_BUILD_DIR)/$(CONFIG)
OBJ_DIR := ${BUILD_DIR}/obj
TARGET_PATH := $(BUILD_DIR)/$(TARGET_NAME)

SRC_FILES := $(wildcard $(SRC_DIR)/*.c)
OBJ_FILES := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC_FILES))

CC ?= gcc
CFLAGS := -Wall -Wextra -std=c11 -pedantic-errors -Werror -I$(INCLUDE_DIR)

ifeq ($(CONFIG), debug)
	CFLAGS += -g -O0 -DDEBUG
else
	CFLAGS += -DNDEBUG
endif

.PHONY: release debug clean
.DEFAULT_GOAL := release

all: $(TARGET_PATH)

release:
	$(MAKE) CONFIG=release all

debug:
	$(MAKE) CONFIG=debug all

$(TARGET_PATH): $(OBJ_FILES)
	$(CC) $(CFLAGS) $^ -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BASE_BUILD_DIR)
