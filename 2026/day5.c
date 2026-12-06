#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef enum {
	BUTTON_APPEND,
	BUTTON_MUL,
	BUTTON_DIV,
	BUTTON_REPLACE,
	BUTTON_OCT,
	BUTTON_BKSP,
} ButtonType;

typedef struct {
	ButtonType type;
	int a, b;
} Button;

void button_sprint(Button button, char *buf, size_t len) {
	switch (button.type) {
	case BUTTON_APPEND:
		snprintf(buf, len, "[%d]", button.a);
		break;
	case BUTTON_MUL:
		snprintf(buf, len, "[*%d]", button.a);
		break;
	case BUTTON_DIV:
		snprintf(buf, len, "[/%d]", button.a);
		break;
	case BUTTON_REPLACE:
		snprintf(buf, len, "[%d->%d]", button.a, button.b);
		break;
	case BUTTON_OCT:
		snprintf(buf, len, "[oct]");
		break;
	case BUTTON_BKSP:
		snprintf(buf, len, "[bksp]");
		break;
	}
}

bool str_has_prefix(const char *str, const char *prefix) {
	return strncmp(str, prefix, strlen(prefix)) == 0;
}

void skip_whitespace(const char **next) {
	while (isspace(**next)) {
		++*next;
	}
}

bool parse_button(const char **next, Button *result_out) {
	if (**next != '[') {
		return false;
	}
	++*next;

	Button result = {BUTTON_APPEND};

	if ((*next)[0] == '*') {
		result.type = BUTTON_MUL;
		++*next;
	} else if ((*next)[0] == '/') {
		result.type = BUTTON_DIV;
		++*next;
	} else if (str_has_prefix(*next, "oct")) {
		result.type = BUTTON_OCT;
		*next += sizeof "oct" - 1;
	} else if (str_has_prefix(*next, "bksp")) {
		result.type = BUTTON_BKSP;
		*next += sizeof "bksp" - 1;
	}

	if (
		result.type == BUTTON_APPEND 
		|| result.type == BUTTON_MUL 
		|| result.type == BUTTON_DIV
	) {
		char *end;
		result.a = strtol(*next, &end, 10);
		*next = end;
	}

	if (str_has_prefix(*next, "->")) {
		result.type = BUTTON_REPLACE;
		*next += sizeof "->" - 1;

		char *end;
		result.b = strtol(*next, &end, 10);
		*next = end;
	}

	if (**next != ']') {
		return false;
	}

	++*next;

	*result_out = result;
	return true;
}

typedef struct {
	int *ints;
	size_t len;
} IntSet;

void int_set_add(IntSet *set, int val) {
	for (size_t i = 0; i < set->len; ++i) {
		if (set->ints[i] == val) {
			return;
		}
	}

	set->ints[set->len++] = val;
}

static int replace_digits(int input, int digit, int replacement) {
	for (int unit = 1; unit == 1 || unit <= input; unit *= 10) {
		if ((input / unit) % 10 == digit) {
			input -= digit * unit;
			input += replacement * unit;
		}
	}

	return input;
}

static int octify(int input) {
	int result = 0;

	for (int eights = 1, tens = 1; eights <= input; eights *= 8, tens *= 10) {
		result += ((input / eights) % 8) * tens;
	}

	return result;
}

static int evaluate_combination(Button *presses, size_t press_count) {
	int result = 0;
	for (size_t i = 0; i < press_count; ++i) {
		Button button = presses[i];

		switch (button.type) {
		case BUTTON_APPEND:
			result *= 10;
			result += button.a;
			break;
		case BUTTON_MUL:
			result *= button.a;
			break;
		case BUTTON_DIV:
			result /= button.a;
			break;
		case BUTTON_REPLACE:
			result = replace_digits(result, button.a, button.b);
			break;
		case BUTTON_OCT:
			result = octify(result);
			break;
		case BUTTON_BKSP:
			result /= 10;
			break;
		}

	}
	return result;
}

static void visit_combinations(Button *buttons, size_t button_count, Button *presses, size_t press_count, IntSet *output) {
	for (size_t i = 0; i < press_count; ++i) {
		char buf[64];
		button_sprint(presses[i], buf, sizeof buf);
		printf("%s", buf);
	}

	int result = evaluate_combination(presses, press_count);
	int_set_add(output, result);
	printf(" = %d", evaluate_combination(presses, press_count));
	printf("\n");

	if (press_count >= 3) {
		return;
	}

	for (size_t i = 0; i < button_count; ++i) {
		Button new_presses[press_count + 1];
		if (press_count != 0) {
			memcpy(new_presses, presses, sizeof *presses * press_count);
		}
		new_presses[press_count] = buttons[i];
		visit_combinations(buttons, button_count, new_presses, press_count + 1, output);
	}
}

int main(void) {
	FILE *file = fopen("input/day5.txt", "r");
	if (file == NULL) {
		fprintf(stderr, "Failed to open input");
		return EXIT_FAILURE;
	}

	fseek(file, 0, SEEK_END);
	long length = ftell(file);
	fseek(file, 0, SEEK_SET);

	char *buf = malloc(length);
	if (fread(buf, length, 1, file) != 1) {
		fputs("Failed to read input\n", stderr);
		return EXIT_FAILURE;
	}

	size_t open_bracket_count = 0;
	for (long i = 0; i < length; ++i) {
		if (buf[i] == '[') {
			++open_bracket_count;
		}
	}

	const char *cursor = buf;
	const char *end = buf + length;
	Button *buttons = calloc(open_bracket_count, sizeof *buttons);
	size_t button_count = 0;
	while (cursor < end) {
		skip_whitespace(&cursor);
		if (cursor >= end) {
			break;
		}

		Button button;
		if (!parse_button(&cursor, &button)) {
			fprintf(stderr, "Failed to parse button (cursor %td)\n", cursor - buf);
			return EXIT_FAILURE;
		}

		assert(button_count < open_bracket_count);
		buttons[button_count++] = button;
	}

	int *results = calloc(1000, sizeof *results);
	IntSet set = {results, 0};
	visit_combinations(buttons, button_count, NULL, 0, &set);


	int result = 0;
	printf("Unique combinations:\n");
	for (size_t i = 0; i < set.len; ++i) {
		printf("%d\n", set.ints[i]);
		result += set.ints[i];
	}

	printf("Result = %d\n", result);

	return EXIT_SUCCESS;
}
