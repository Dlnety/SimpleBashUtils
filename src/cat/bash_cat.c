#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct {  // флаги
  // объявление бул значений
  bool flag_b;  // нумеровать непустые строки
  bool flag_e;  // показывать $ в конце строки, ^M$  \r\n
  bool flag_n;  // нумеровать все строки
  bool flag_s;  // сжимать пустые строки
  bool flag_t;  // показывать tab как ^I
  bool flag_v;
} Flags;

typedef struct {  // структура с состоянием чтения file ;3
  int line_number;       // номер строки
  bool at_line_start;    // начало строки?
  int empty_line_count;  // счет пустых строчек подряд
} Reading_status;

int flag_analysis(int argc, char *argv[], Flags *flags);
int files_analysis(int argc, char **const argv, Flags flags);
int process_file(FILE *file, Flags flags, Reading_status *status);
void process_symbol(int symbol, Flags flags, Reading_status *status);
void print_line_number(int symbol, Flags flags, Reading_status *status);
void print_symbol(int symbol, Flags flags);

int main(int argc, char *argv[]) {
  int result = 0;
  Flags flags = {0};

  result = flag_analysis(argc, argv, &flags);

  if (result == 0) {
    result = files_analysis(argc, argv, flags);
  }

  if (result == 1) {
    printf("n/a\n");
  }

  return result;
}

int flag_analysis(int argc, char *argv[], Flags *flags) {
  int option;      // for long flags
  int result = 0;  // флаг для завершения цикла при условии, что введено
                   // некорректное значение

  opterr = 0;  // getopt_long не выводит ошибку

  struct option long_options[] = {{"number-nonblank", no_argument, NULL, 'b'},
                                  {"number", no_argument, NULL, 'n'},
                                  {"squeeze-blank", no_argument, NULL, 's'},
                                  {NULL, 0, NULL, 0}};

  while ((result == 0 && (option = getopt_long(argc, argv, "beEnstTv",
                                               long_options, NULL)) != -1)) {
    if (option == 'b') {
      flags->flag_b = true;
    } else if (option == 'e') {
      flags->flag_e = true;
      flags->flag_v = true;
    } else if (option == 'E') {
      flags->flag_e = true;
    } else if (option == 'n') {
      flags->flag_n = true;
    } else if (option == 's') {
      flags->flag_s = true;
    } else if (option == 't') {
      flags->flag_t = true;
      flags->flag_v = true;
    } else if (option == 'T') {
      flags->flag_t = true;
    } else if (option == 'v') {
      flags->flag_v = true;
    } else {
      result = 1;
    }
  }

  if (flags->flag_b) {  // преимущество флага би над благом нн
    flags->flag_n = false;
  }

  return result;  // если резулт единица то н/а
}

int files_analysis(int argc, char **const argv, Flags flags) {
  int result = 0;
  int i = optind;  // i принимает значение индекса первого файла

  Reading_status status = {// 1) создание состояния чтения
                           .line_number = 1,
                           .at_line_start = true,
                           .empty_line_count = 0};

  if (i >= argc) {
    result = 1;  // 2) проверка передали ли файлы
  } else {
    while (i < argc) {
      FILE *file = fopen(argv[i], "r");
      if (file == NULL) {
        result = 1;
      } else {
        result = process_file(file, flags, &status);
        fclose(file);
      }
      i++;
    }
  }
  return result;
}

int process_file(FILE *file, Flags flags, Reading_status *status) {
  int result = 0;
  int symbol;

  while ((symbol = fgetc(file)) !=
         EOF) {  // fgetc читает один символ из файла и последний символ это EOF
    process_symbol(symbol, flags, status);
  }

  if (ferror(file)) {  // проверка на ошибку чтения файла
    result = 1;
  }

  return result;
}

void process_symbol(int symbol, Flags flags, Reading_status *status) {
  bool skip_symbol = false;

  if (symbol == '\n' && status->at_line_start) {
    status->empty_line_count++;
  } else if (symbol != '\n') {
    status->empty_line_count = 0;
  }

  skip_symbol = flags.flag_s && symbol == '\n' && status->empty_line_count > 1;

  if (!skip_symbol) {
    print_line_number(symbol, flags, status);
    print_symbol(symbol, flags);
  }

  status->at_line_start = symbol == '\n';  // если текущий символ перенос строки
                                           // значит следующий начало строки
}

void print_line_number(int symbol, Flags flags, Reading_status *status) {
  if (status->at_line_start) {
    if (flags.flag_n || (flags.flag_b && symbol != '\n')) {
      printf("%6d\t", status->line_number);
      status->line_number++;
    }
  }
}

void print_symbol(int symbol, Flags flags) {  // вывод символа
  unsigned char ch = (unsigned char)symbol;

  if (ch == '\n') {
    if (flags.flag_e) {
      printf("%c", '$');
    }
    printf("%c", '\n');

  } else if (ch == '\t') {
    if (flags.flag_t) {
      printf("^I");
    } else {
      printf("%c", '\t');
    }

  } else if (ch == '\r') {
    if (flags.flag_v || flags.flag_e) {
      printf("^M");
    } else {
      printf("%c", '\r');
    }

  } else {
    printf("%c", ch);
  }
}