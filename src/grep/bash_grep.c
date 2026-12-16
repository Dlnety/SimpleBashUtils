#define _POSIX_C_SOURCE 200809L

#include <getopt.h>
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool flag_e;
  bool flag_i;
  bool flag_v;
  bool flag_c;
  bool flag_l;
  bool flag_n;

  char **patterns;
  int pattern_count;
  int compiled_count;

  char **files;
  int file_count;
} Options;

int init_options(Options *options, int argc);
int parse_flags(int argc, char *argv[], Options *options);
int add_pattern(Options *options, char *pattern);
int add_file(Options *options, char *file);
int compile_patterns(Options *options, regex_t *regexes);
int process_files(const Options *options, regex_t *regexes);
int process_file(const Options *options, regex_t *regexes,
                 const char *filename);
bool check_match(const Options *options, regex_t *regexes, const char *line);
void print_line(const Options *options, const char *filename, const char *line,
                int line_number);
void free_all(Options *options, regex_t *regexes);

int main(int argc, char *argv[]) {
  Options options;
  regex_t *regexes = NULL;
  int result = 0;

  result = init_options(&options, argc);

  if (result == 0) {
    result = parse_flags(argc, argv, &options);
  }

  if (result == 0) {
    regexes = calloc(options.pattern_count, sizeof(regex_t));
    if (regexes == NULL) {
      result = 1;
    }
  }

  if (result == 0) {
    result = compile_patterns(&options, regexes);
  }

  if (result == 0) {
    result = process_files(&options, regexes);
  }

  if (result != 0) {
    fprintf(stderr, "n/a\n");
  }

  free_all(&options, regexes);

  return result;
}

int init_options(Options *options, int argc) {
  int result = 0;

  options->flag_e = false;
  options->flag_i = false;
  options->flag_v = false;
  options->flag_c = false;
  options->flag_l = false;
  options->flag_n = false;

  options->patterns = calloc(argc, sizeof(char *));
  options->files = calloc(argc, sizeof(char *));

  options->pattern_count = 0;
  options->compiled_count = 0;
  options->file_count = 0;

  if (options->patterns == NULL || options->files == NULL) {
    result = 1;
  }

  return result;
}

int parse_flags(int argc, char *argv[], Options *options) {
  int option = 0;
  int result = 0;

  opterr = 0;

  while (result == 0 && (option = getopt(argc, argv, "e:ivcln")) != -1) {
    if (option == 'e') {
      options->flag_e = true;
      result = add_pattern(options, optarg);
    } else if (option == 'i') {
      options->flag_i = true;
    } else if (option == 'v') {
      options->flag_v = true;
    } else if (option == 'c') {
      options->flag_c = true;
    } else if (option == 'l') {
      options->flag_l = true;
    } else if (option == 'n') {
      options->flag_n = true;
    } else {
      result = 1;
    }
  }

  if (result == 0 && !options->flag_e) {
    if (optind < argc) {
      result = add_pattern(options, argv[optind]);
      optind++;
    } else {
      result = 1;
    }
  }

  while (result == 0 && optind < argc) {
    result = add_file(options, argv[optind]);
    optind++;
  }

  if (result == 0 && options->file_count == 0) {
    result = 1;
  }

  return result;
}

int add_pattern(Options *options, char *pattern) {
  options->patterns[options->pattern_count] = pattern;
  options->pattern_count++;

  return 0;
}

int add_file(Options *options, char *file) {
  options->files[options->file_count] = file;
  options->file_count++;

  return 0;
}

int compile_patterns(Options *options, regex_t *regexes) {
  int result = 0;
  int flags = REG_NEWLINE;

  if (options->flag_i) {
    flags |= REG_ICASE;
  }

  for (int i = 0; result == 0 && i < options->pattern_count; i++) {
    if (regcomp(&regexes[i], options->patterns[i], flags) != 0) {
      result = 1;
    } else {
      options->compiled_count++;
    }
  }

  return result;
}

int process_files(const Options *options, regex_t *regexes) {
  int result = 0;

  for (int i = 0; i < options->file_count; i++) {
    if (process_file(options, regexes, options->files[i]) != 0) {
      result = 1;
    }
  }

  return result;
}

int process_file(const Options *options, regex_t *regexes,
                 const char *filename) {
  FILE *file = fopen(filename, "r");
  char *line = NULL;
  size_t line_size = 0;
  int line_number = 0;
  int match_count = 0;
  bool has_match = false;
  int result = 0;

  if (file == NULL) {
    result = 1;
  }

  while (result == 0 && getline(&line, &line_size, file) != -1) {
    bool matched = check_match(options, regexes, line);

    line_number++;

    if (options->flag_v) {
      matched = !matched;
    }

    if (matched) {
      match_count++;
      has_match = true;

      if (!options->flag_c && !options->flag_l) {
        print_line(options, filename, line, line_number);
      }
    }
  }

  if (result == 0 && options->flag_l && has_match) {
    printf("%s\n", filename);
  } else if (result == 0 && options->flag_c && !options->flag_l) {
    if (options->file_count > 1) {
      printf("%s:", filename);
    }
    printf("%d\n", match_count);
  }

  free(line);

  if (file != NULL) {
    fclose(file);
  }

  return result;
}

bool check_match(const Options *options, regex_t *regexes, const char *line) {
  bool matched = false;

  for (int i = 0; !matched && i < options->pattern_count; i++) {
    if (regexec(&regexes[i], line, 0, NULL, 0) == 0) {
      matched = true;
    }
  }

  return matched;
}

void print_line(const Options *options, const char *filename, const char *line,
                int line_number) {
  int length = strlen(line);

  if (options->file_count > 1) {
    printf("%s:", filename);
  }

  if (options->flag_n) {
    printf("%d:", line_number);
  }

  printf("%s", line);

  if (length == 0 || line[length - 1] != '\n') {
    printf("\n");
  }
}

void free_all(Options *options, regex_t *regexes) {
  if (regexes != NULL) {
    for (int i = 0; i < options->compiled_count; i++) {
      regfree(&regexes[i]);
    }
  }

  free(regexes);
  free(options->patterns);
  free(options->files);
}