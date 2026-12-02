#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "../helpers.c"


enum Colors {
  RED,
  ORANGE,
  YELLOW,
  GREEN,
  BLUE,
  VIOLET,
};

enum SortColors {
  SORT_RED,
  SORT_VIOLET,
  SORT_BLUE,
  SORT_GREEN,
  SORT_YELLOW,
  SORT_ORANGE,
};

int getColor(int color) {
  switch(color) {
    case(SORT_RED):
      return RED;
    case(SORT_VIOLET):
      return VIOLET;
    case(SORT_BLUE):
      return BLUE;
    case(SORT_GREEN):
      return GREEN;
    case(SORT_YELLOW):
      return YELLOW;
    case(SORT_ORANGE):
      return ORANGE;
  }
  return -1;
}
int compareIntDesc(const void *a, const void *b) {
  const int *point_a = (const int*)a;
  const int *point_b = (const int*)b;

  return *point_a - *point_b;
}


int parseInput(FILE *stream, int *input) {
  char buffer[1000];

  fgets(buffer, sizeof(buffer), stream);
  int i;
  for (i = 0; i < strlen(buffer); i++) {
    // part a uses regular color enum
    switch(buffer[i]) {
      case 'r':
        input[i] = SORT_RED;
        break;
      case 'o':
        input[i] = SORT_ORANGE;
        break;
      case 'y':
        input[i] = SORT_YELLOW;
        break;
      case 'g':
        input[i] = SORT_GREEN;
        break;
      case 'b':
        input[i] = SORT_BLUE;
        break;
      case 'v':
        input[i] = SORT_VIOLET;
        break;
    }
  }
  return i-1;
}

void partA(FILE *stream) {
  int input[1000];

  int colors = parseInput(stream, input);
  int total = 0;
  int current = RED;


  qsort(input, colors, sizeof(int), compareIntDesc);
  for (int i = 0; i < colors; i++) {
    printf("%d ", input[i]);
  }
  println();
  for (int i = 0; i < colors; i++) {
    int nextColor = getColor(input[i]);
    int steps = nextColor - current;

    if (steps < 1) {
      steps += 6;
    }

    printf("%d\n", steps);
    current = nextColor;
    total += steps;
  }
  printf("Total: %d\n", total);
}

int main(void) {
  // FILE *stream = fopen("test.txt", "r");
  FILE *stream = fopen("input.txt", "r");
  // FILE *stream = fopen("input_alex.txt", "r");

  partA(stream);

  fclose(stream);
  return 0;
}
