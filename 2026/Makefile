.DELETE_ON_ERROR:

TARGET_DIR = target

all: $(TARGET_DIR)/day1 $(TARGET_DIR)/day1-part2 $(TARGET_DIR)/day2 $(TARGET_DIR)/day2-part2 $(TARGET_DIR)/day3 $(TARGET_DIR)/day3-part2 $(TARGET_DIR)/day4 $(TARGET_DIR)/day4-part2 $(TARGET_DIR)/day5 $(TARGET_DIR)/day5-part2 $(TARGET_DIR)/day6 $(TARGET_DIR)/day7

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

$(TARGET_DIR)/day3: day3.c
	mkdir -p $(TARGET_DIR)
	gcc -std=c99 -Wall -Wextra -pedantic-errors -g -Og -o$@ $^

$(TARGET_DIR)/day3-part2: day3-part2.c
	mkdir -p $(TARGET_DIR)
	gcc -std=c99 -Wall -Wextra -pedantic-errors -g -Og -o$@ $^

$(TARGET_DIR)/day4: day4.c
	mkdir -p $(TARGET_DIR)
	gcc -std=c99 -Wall -Wextra -pedantic-errors -g -Og -o$@ $^

$(TARGET_DIR)/day4-part2: day4-part2.c
	mkdir -p $(TARGET_DIR)
	gcc -std=c99 -Wall -Wextra -pedantic-errors -g -Og -o$@ $^

$(TARGET_DIR)/day5: day5.c
	mkdir -p $(TARGET_DIR)
	gcc -std=c99 -Wall -Wextra -pedantic-errors -g -Og -o$@ $^

$(TARGET_DIR)/day5-part2: day5-part2.c
	mkdir -p $(TARGET_DIR)
	gcc -std=c99 -Wall -Wextra -pedantic-errors -g -Og -o$@ $^

$(TARGET_DIR)/day6: day6.c
	mkdir -p $(TARGET_DIR)
	gcc -std=c99 -Wall -Wextra -pedantic-errors -g -Og -o$@ $^

$(TARGET_DIR)/day7: day7.c
	mkdir -p $(TARGET_DIR)
	gcc -std=c99 -Wall -Wextra -pedantic-errors -g -Og -o$@ $^

