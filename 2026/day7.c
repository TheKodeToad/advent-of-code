#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
	const char *chars;
	int len;
} StringView;

typedef enum {
	INSTRUCTION_ABSOLUTE,
	INSTRUCTION_BETWEEN_REFS,
	INSTRUCTION_OFFSET_FROM_REF,
} InstructionType;

typedef struct {
	InstructionType type;

	StringView name;

	int x;
	int y;

	StringView ref_a;
	StringView ref_b;
} Instruction;

static bool string_view_equal(StringView left, StringView right) {
	if (left.len != right.len) {
		return false;
	}

	return memcmp(left.chars, right.chars, left.len) == 0;
}

static bool skip(const char **cursor, const char *str) {
	size_t len = strlen(str);

	if (strncmp(*cursor, str, len) != 0) {
		return false;
	}

	*cursor += len;
	return true;
}

static StringView read_word(const char **cursor) {
	const char *start = *cursor;
	while (!isspace(**cursor) && **cursor != '\0') {
		++*cursor;
	}

	return (StringView){start, *cursor - start};
}

static bool parse_instruction(const char **cursor, Instruction *instruction_out) {
	StringView name = read_word(cursor);

	if (!skip(cursor, " is ")) {
		return false;
	}

	if (skip(cursor, "at ")) {
		char *end;
		int x = strtol(*cursor, &end, 10);
		*cursor = end;

		if (!skip(cursor, ",")) {
			return false;
		}

		int y = strtol(*cursor, &end, 10);
		*cursor = end;

		*instruction_out = (Instruction){
			.type = INSTRUCTION_ABSOLUTE,
			.name = name,
			.x = x,
			.y = y,
		};
		return true;
	} else if (skip(cursor, "between ")) {
		StringView ref_a = read_word(cursor);

		if (!skip(cursor, " and ")) {
			return false;
		}

		StringView ref_b = read_word(cursor);

		*instruction_out = (Instruction){
			.type = INSTRUCTION_BETWEEN_REFS,
			.name = name,
			.ref_a = ref_a,
			.ref_b = ref_b,
		};
		return true;
	} else {
		char *end;
		int x_offset = strtol(*cursor, &end, 10);
		*cursor = end;

		if (!skip(cursor, ",")) {
			return false;
		}

		int y_offset = strtol(*cursor, &end, 10);
		*cursor = end;

		if (!skip(cursor, " from ")) {
			return false;
		}

		StringView ref = read_word(cursor);

		*instruction_out = (Instruction){
			.type = INSTRUCTION_OFFSET_FROM_REF,
			.name = name,
			.x = x_offset,
			.y = y_offset,
			.ref_a = ref,
		};
		return true;
	}
}

static void print_instruction(Instruction instruction) {
	printf("%.*s is ", instruction.name.len, instruction.name.chars);
	switch (instruction.type) {
	case INSTRUCTION_ABSOLUTE:
		printf("at %d,%d", instruction.x, instruction.y);
		break;
	case INSTRUCTION_BETWEEN_REFS:
		printf("between %.*s and %.*s", instruction.ref_a.len, instruction.ref_a.chars, instruction.ref_b.len, instruction.ref_b.chars);
		break;
	case INSTRUCTION_OFFSET_FROM_REF:
		printf("%d,%d from %.*s", instruction.x, instruction.y, instruction.ref_a.len, instruction.ref_a.chars);
		break;
	}
}

static Instruction *find_instruction(Instruction *instructions, int instruction_count, StringView name) {
	for (int i = 0; i < instruction_count; ++i) {
		if (string_view_equal(instructions[i].name, name)) {
			return &instructions[i];
		}
	}

	return NULL;
}

typedef struct {
	int x, y;
} Point;

static bool locate_from_instruction(Instruction instruction, Instruction *instructions, int instruction_count, Point *result) {
	switch (instruction.type) {
	case INSTRUCTION_ABSOLUTE:
		*result = (Point){instruction.x, instruction.y};
		break;
	case INSTRUCTION_BETWEEN_REFS: {
		Instruction *referenced_a = find_instruction(instructions, instruction_count, instruction.ref_a);
		if (referenced_a == NULL) {
			return false;
		}

		Point ref_a_location;
		bool ok = locate_from_instruction(*referenced_a, instructions, instruction_count, &ref_a_location);
		if (!ok) {
			return false;
		}

		Instruction *referenced_b = find_instruction(instructions, instruction_count, instruction.ref_b);
		if (referenced_b == NULL) {
			return false;
		}

		Point ref_b_location;
		ok = locate_from_instruction(*referenced_b, instructions, instruction_count, &ref_b_location);
		if (!ok) {
			return false;
		}

		int min_x = ref_a_location.x < ref_b_location.x ? ref_a_location.x : ref_b_location.x;
		int max_x = ref_a_location.x > ref_b_location.x ? ref_a_location.x : ref_b_location.x;
		int min_y = ref_a_location.y < ref_b_location.y ? ref_a_location.y : ref_b_location.y;
		int max_y = ref_a_location.y > ref_b_location.y ? ref_a_location.y : ref_b_location.y;
		
		*result = (Point){min_x + (max_x - min_x) / 2, min_y + (max_y - min_y) / 2};
		break;
	}
	case INSTRUCTION_OFFSET_FROM_REF: {
		Instruction *referenced = find_instruction(instructions, instruction_count, instruction.ref_a);
		if (referenced == NULL) {
			return false;
		}

		Point ref_location;
		bool ok = locate_from_instruction(*referenced, instructions, instruction_count, &ref_location);
		if (!ok) {
			return false;
		}
		
		*result = (Point){ref_location.x + instruction.x, ref_location.y + instruction.y};
		break;
	}
	}

	printf("%.*s = %d, %d\n", instruction.name.len, instruction.name.chars, result->x, result->y);
	return true;
}

int main(int argc, char **argv) {
	--argc;
	++argv;
	if (argc != 1) {
		fprintf(stderr, "Usage: day7 [target to find]\n");
		return EXIT_FAILURE;
	}

	const char *target = argv[0];

	const char input_path[] = "input/day7.txt";
	FILE *input_file = fopen(input_path, "r");
	if (input_file == NULL) {
		fprintf(stderr, "Failed to open %s for reading\n", input_path);
		return EXIT_FAILURE;
	}

	fseek(input_file, 0, SEEK_END);
	int input_length = ftell(input_file);
	fseek(input_file, 0, SEEK_SET);

	char *input = malloc(input_length);

	if (fread(input, input_length, 1, input_file) != 1) {
		fprintf(stderr, "Failed to read input from %s\n", input_path);
		return EXIT_FAILURE;
	}

	const char *cursor = input;

	Instruction instructions[1000];
	int instruction_count = 0;
	while (*cursor != '\0') {
		Instruction instruction;
		if (!parse_instruction(&cursor, &instruction)) {
			fprintf(stderr, "Failed to parse instruction (cursor %td)\n", cursor - input);
			return EXIT_FAILURE;
		}

		instructions[instruction_count++] = instruction;
		if (*cursor == '\n') {
			++cursor;
		}
	}

	Instruction *shovel = find_instruction(instructions, instruction_count, (StringView){target, strlen(target)});
	if (shovel == NULL) {
		fprintf(stderr, "No instruction for finding %s\n", target);
		return EXIT_FAILURE;
	}
	Point target_location;
	bool ok = locate_from_instruction(*shovel, instructions, instruction_count, &target_location);
	if (!ok) {
		fprintf(stderr, "Failed to locate %s\n", target);
		return EXIT_FAILURE;
	}

	printf("Found %s at %d,%d\n", target, target_location.x, target_location.y);

	return EXIT_SUCCESS;
}
