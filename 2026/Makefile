.DELETE_ON_ERROR:

TARGET_DIR = target

all: $(TARGET_DIR)/day1 $(TARGET_DIR)/day1-part2 $(TARGET_DIR)/day2 $(TARGET_DIR)/day2-part2

$(TARGET_DIR)/day1: day1.pas
	mkdir -p $(TARGET_DIR)
	fpc -o$@ $^

$(TARGET_DIR)/day1-part2: day1-part2.pas
	mkdir -p $(TARGET_DIR)
	fpc -o$@ $^

$(TARGET_DIR)/day2: day2.pas
	mkdir -p $(TARGET_DIR)
	fpc -o$@ $^

$(TARGET_DIR)/day2-part2: day2-part2.pas
	mkdir -p $(TARGET_DIR)
	fpc -o$@ $^
