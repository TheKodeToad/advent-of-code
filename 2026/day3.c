#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	char *data;
	int w, h;
} Matrix;

static bool read_matrix(FILE *file, Matrix *matrix) {
	if (fseek(file, 0, SEEK_END) != 0) {
		return false;
	}
	long length = ftell(file);
	if (fseek(file, 0, SEEK_SET) != 0) {
		return false;
	}

	Matrix result = {0};
	result.data = calloc(length, sizeof *result.data);

	char buf[8192];
	size_t read_count = 0;
	int current_idx = 0;
	while ((read_count = fread(buf, 1, sizeof buf, file)) > 0) {
		for (size_t i = 0; i < read_count; ++i) {
			if (buf[i] == '\n') {
				if (result.w == 0) {
					result.w = i;
				}
				++result.h;
				continue;
			}

			result.data[current_idx++] = buf[i];
		}
	}
	if (ferror(file)) {
		return false;
	}

	if (current_idx != result.w * result.h) {
		printf("Expected length of %d for %dx%d but got %d\n", result.w * result.h, result.w, result.h, current_idx);
		return false;
	}

	*matrix = result;
	return true;
}

static char matrix_at(Matrix matrix, int x, int y) {
	return matrix.data[y * matrix.w + x];
}

static size_t count_squares_with_origin(Matrix matrix, int left, int top) {
	size_t result = 0;

	for (int size = 1; size < matrix.w - left; ++size) {
		int right = left + size;
		int bottom = top + size;

		if (matrix_at(matrix, right, top) != '#') {
			continue;
		}
		if (matrix_at(matrix, left, bottom) != '#') {
			continue;
		}
		if (matrix_at(matrix, right, bottom) != '#') {
			continue;
		}
		++result;
	}

	return result;
}

int main(void) {
	FILE *input = fopen("input/day3.txt", "r");
	if (input == NULL) {
		fputs("Failed to open input :(\n", stderr);
		return EXIT_FAILURE;
	}

	Matrix matrix;
	if (!read_matrix(input, &matrix)) {
		fputs("Failed to load input matrix\n", stderr);
		return EXIT_FAILURE;
	}

	printf("Loaded matrix (%dx%d)\n", matrix.w, matrix.h);

	size_t square_count = 0;
	for (int y = 0; y < matrix.h; ++y) {
		for (int x = 0; x < matrix.w; ++x) {
			char cell = matrix_at(matrix, x, y);
			if (cell != '#') {
				continue;
			}

			square_count += count_squares_with_origin(matrix, x, y);
		}
	}

	printf("Total count: %zu\n", square_count);

	return 0;
}
