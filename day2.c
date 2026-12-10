#include <stdio.h>
#include <stdlib.h>

#define pattern "roygbv"

void read_input(char *file_name, char **str, int *len) {
  FILE *fptr;
  int ch;

  fptr = fopen(file_name, "r");
  if (fptr == NULL) {
    perror("File not opening\n");
    return;
  }

  while ((ch = fgetc(fptr)) != EOF) {
    if (ch == '\n') {
      continue;
    }
    char *temp = realloc(*str, (*len + 1) * sizeof(char));
    if (temp == NULL) {
      perror("Mem allocation issue\n");
      return;
    }

    *str = temp;
    (*str)[*len] = ch;
    (*len)++;
  }
}

int get_current_position(char ch) {
  for (int i = 0; i < 6; i++) {
    if (pattern[i] == ch) {
      return i;
    }
  }
  return -1;
}

void part1(char *str, int len) {
  int prev_position = 0;
  int total_distance = 0;
  int current_position;
  int distance;
  for (int i = 0; i < len; i++) {
    current_position = get_current_position(str[i]);
    distance = (current_position - prev_position + 6) % 6;

    if (distance == 0) {
      distance = 6;
    }

    total_distance += distance;
    prev_position = current_position;
  }

  printf("Total distance covered: %d\n", total_distance);
}

int main() {
  char *str = NULL;
  int len = 0;

  read_input("day2_input.txt", &str, &len);
  // printf("%s\n", str);
  part1(str, len);

  return 0;
}
