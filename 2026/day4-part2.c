#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool match(const char *str, int width, char *out_buf) {
	memcpy(out_buf, str, width);
	out_buf[width] = '\0';

	for (size_t i = width; i < strlen(str); ++i) {
		if (str[i] == '?') {
			continue;
		}
		if (out_buf[i % width] == '?') {
			out_buf[i % width] = str[i];
		}
		if (str[i] != out_buf[i % width]) {
			return false;
		}
	}

	return true;
}

int main() {
	FILE *file = fopen("input/day4.txt", "r");
	if (file == NULL) {
		fputs("(Couldn't open input)\n", stderr);
		return EXIT_FAILURE;
	}

	size_t total_instructions = 0;
	
	fseek(file, 0, SEEK_END);
	long length = ftell(file);
	fseek(file, 0, SEEK_SET);

	char *barcode = calloc(length + 1, sizeof *barcode);
	barcode[length] = '\0';

	char buf[8 * 1024];
	size_t read;
	size_t buf_cursor = 0;
	while ((read = fread(buf, 1, sizeof buf, file)) > 0) {
		for (size_t i = 0; i < read; ++i) {
			if (buf[i] == '\n') {
				continue;
			}

			barcode[buf_cursor++] = buf[i];
		}
	}

	char *matched_barcode = calloc(length + 1, sizeof *matched_barcode);
	bool matched_any = false;
	for (size_t match_size = 1; match_size <= strlen(barcode); ++match_size) {
		if (match(barcode, match_size, matched_barcode)) {
			matched_any = true;
			break;
		}
	}

	assert(matched_any);

	printf("Barcode %s -> %s (%zu instructions)\n", barcode, matched_barcode, strlen(matched_barcode));
	total_instructions += strlen(matched_barcode);

	printf("Total instructions: %zu\n", total_instructions);

	return EXIT_SUCCESS;
}
