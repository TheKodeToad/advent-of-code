#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

typedef struct {
	int x[4], y[4];
} Quad;

static Quad make_quad(int x0, int y0, int x1, int y1) {
	int dx = x1 - x0;
	int dy = y1 - y0;

	int x2 = x1 - dy;
	int y2 = y1 + dx;

	int x3 = x2 - dx;
	int y3 = y2 - dy;

	return (Quad){
		.x = {x0, x1, x2, x3},
		.y = {y0, y1, y2, y3},
	};
}

static void quad_print(Quad q) {
	for (int i = 0; i < 4; ++i) {
		if (i != 0) {
			printf(" ");
		}
		printf("(%d %d)", q.x[i], q.y[i]);
	}
}

static Quad quad_sorted(Quad q) {
	Quad result = {0};
	for (int sorted_count = 0; sorted_count < 4; ++sorted_count) {
		int min_idx = 0;
		for (int i = 1; i < 4 - sorted_count; ++i) {
			if (q.y[i] < q.y[min_idx] || (q.y[i] == q.y[min_idx] && q.x[i] < q.x[min_idx])) {
				min_idx = i;
			}
		}

		result.x[sorted_count] = q.x[min_idx];
		result.y[sorted_count] = q.y[min_idx];

		for (int splice_point = min_idx; splice_point < 4 - sorted_count; ++splice_point) {
			q.x[splice_point] = q.x[splice_point + 1];
			q.y[splice_point] = q.y[splice_point + 1];
		}
	}

	return result;
}

static bool quad_equal(Quad q1, Quad q2) {
	return memcmp(q1.x, q2.x, sizeof q1.x) == 0 && memcmp(q1.y, q2.y, sizeof q2.x) == 0;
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
	Quad squares[10000];

	for (int i = 0; i < matrix.w * matrix.h; ++i) {
		int x0 = i % matrix.w;
		int y0 = i / matrix.h;
		if (matrix_at(matrix, x0, y0) != '#') {
			continue;
		}

		//printf("%d, %d\n", x, y);
		
		for (int i1 = i + 1; i1 < matrix.w * matrix.h; ++i1) {
			int x1 = i1 % matrix.w;
			int y1 = i1 / matrix.h;

			if (matrix_at(matrix, x1, y1) != '#') {
				continue;
			}

			Quad quad = make_quad(x0, y0, x1, y1);

			if (quad.x[2] < 0 || quad.y[2] < 0) {
				continue;
			}
			if (quad.x[3] < 0 || quad.y[3] < 0) {
				continue;
			}

			if (matrix_at(matrix, quad.x[2], quad.y[2]) != '#') {
				continue;
			}
			if (matrix_at(matrix, quad.x[3], quad.y[3]) != '#') {
				continue;
			}

			quad = quad_sorted(quad);

			bool already_counted = false;
			for (size_t i = 0; i < square_count; ++i) {
				if (quad_equal(squares[i], quad)) {
					already_counted = true;
					break;
				}
			}
			if (!already_counted) {
				squares[square_count++] = quad;
			}
		}
	}

	for (size_t i = 0; i < square_count; ++i) {
		quad_print(squares[i]);
		puts("");
	}

	printf("Total count: %zu\n", square_count);

	return 0;
}
