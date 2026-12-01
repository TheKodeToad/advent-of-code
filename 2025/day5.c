#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COUNT_OF(a) (sizeof (a) / sizeof (*a))

typedef enum bool { false, true } bool;

FILE *file;
int line_no = 1;

int ranges_count;
struct { long min, max; } ranges[512];

void read_ranges(void) {
	long min, max;

	while (fscanf(file, "%ld-%ld\n", &min, &max) == 2) {
		if (ranges_count > (int)COUNT_OF(ranges)) {
			fprintf(stderr, "Too many ranges specified - maximum %lu\n", COUNT_OF(ranges));
			exit(EXIT_FAILURE);
		}

		ranges[ranges_count].min = min;
		ranges[ranges_count].max = max;
		++ranges_count;
		++line_no;
	}

	if (fgetc(file) != '\n') {
		if (ferror(file)) {
			perror("Error reading ranges");
			exit(EXIT_FAILURE);
		}

		fprintf(stderr, "%d: Invalid range", line_no);
		exit(EXIT_FAILURE);
	}
}

void read_ids(void) {
	int i;
	int total = 0;
	long id;

	while (fscanf(file, "%ld\n", &id) == 1) {
			printf("Checking %ld\n", id);
		for (i = 0; i < ranges_count; ++i) {
			if (id < ranges[i].min || id > ranges[i].max)
				continue;


			printf("Found\n");
			++total;
			break;
		}
	}

	printf("Total: %d\n", total);
}

int main(void) {
	file = fopen("input/day5.txt", "r");

	if (file == NULL) {
		perror("Could not open puzzle input");
		return EXIT_FAILURE;
	}

	read_ranges();
	read_ids();

	return EXIT_SUCCESS;
}
