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

	while (true) {
		char barcode[64];
		if (fgets(barcode, sizeof barcode, file) == NULL) {
			break;
		}

		if (barcode[strlen(barcode) - 1] == '\n') {
			barcode[strlen(barcode) - 1] = '\0';
		}

		char matched_barcode[64];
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
	}
	if (ferror(file)) {
		fputs("(I/O error)\n", stderr);
		return EXIT_FAILURE;
	}

	printf("Total instructions: %zu\n", total_instructions);

	return EXIT_SUCCESS;
}
