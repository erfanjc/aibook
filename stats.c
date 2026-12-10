#include <ctype.h>
#include <stdio.h>
#include <stddef.h>

typedef struct {
	size_t bytes;
	size_t lines;
	size_t words;
} FileStats;

/* Count bytes, newline-terminated lines (including a final partial line), and words. */
int stats_file(const char *path, FileStats *stats)
{
	FILE *file;
	int ch;
	int in_word = 0;
	int has_data = 0;
	int last_was_newline = 1;

	if (path == NULL || stats == NULL)
		return -1;

	stats->bytes = 0;
	stats->lines = 0;
	stats->words = 0;

	file = fopen(path, "rb");
	if (file == NULL)
		return -1;

	while ((ch = fgetc(file)) != EOF) {
		unsigned char byte = (unsigned char)ch;
		has_data = 1;
		++stats->bytes;

		if (byte == '\n') {
			++stats->lines;
			last_was_newline = 1;
		} else {
			last_was_newline = 0;
		}

		if (isspace(byte)) {
			in_word = 0;
		} else if (!in_word) {
			++stats->words;
			in_word = 1;
		}
	}

	if (ferror(file)) {
		fclose(file);
		return -1;
	}
	fclose(file);

	if (has_data && !last_was_newline)
		++stats->lines;
	return 0;
}
