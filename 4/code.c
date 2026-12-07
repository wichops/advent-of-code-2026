#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

#include "../helpers.c"

enum Colors {
  RED = 'r',
  ORANGE = 'o',
  YELLOW = 'y',
  GREEN = 'g',
  BLUE = 'b',
  VIOLET = 'v',
  EMPTY = '?'
};


static const enum Colors colors[] = {
  RED,
  ORANGE,
  YELLOW,
  GREEN,
  BLUE,
  VIOLET
};
const int MAX_SIZE = 28000;
int sum = 0;

int isBarcodeEqual(char* a, char* b, size_t n) {
  for (int i = 0; i < n; i++) {
    // printf("%c == %c\n", a[i], b[i]);
    if (a[i] != '?' && b[i] != '?' && a[i] != b[i]) return 0;
  }
  return 1;
}

void mergeBarcode(char* a, char* b, size_t n) {
  for (int i = 0; i < n; i++) {
    a[i] = b[i];
  }
}

int solve(char* barcode) {
  int maxLength = strlen(barcode);
  int result = maxLength;
  char solution[maxLength];
  memset(solution, '?', maxLength);

  int minLength = 1;
  int i = -1, j = 0;
  char lastChar;

  printf("max %d\n", maxLength);
  while (minLength < maxLength && i < maxLength-1) {
    i++;
    int c = barcode[i];
    printf("minLength: %d\n", minLength);

    if (c == '?') continue;
    int index = i % minLength;
    if (solution[index] == '?') {
      solution[index] = c;
      continue;
    }
    if (solution[index] != c) {
      i =-1;
      minLength++;
      memset(solution, '?', maxLength);
    }
  }

  return minLength;
}

void parseInputB(FILE *stream) {
  char buffer[100];
  char input[MAX_SIZE];

  while(fgets(buffer, 100, stream)) {
    size_t len = strlen(buffer);
    // printf("%s", buffer);
    if (len > 0 && buffer[len-1] == '\n') {
      buffer[--len] = '\0';
    }
    strncat(input, buffer, strlen(input)-1);
    // // solve(input);
    // printf("min %d\n", min);
    // sum += min;
    // min = 999999;
  }
  printf("%s\n", input);
  solve(input);
}
void parseInput(FILE *stream) {
  int size = 0;
  char buffer[MAX_SIZE];
  char input[MAX_SIZE];

  while(fgets(buffer, MAX_SIZE, stream)) {
    sscanf(buffer, "%s", input);
    printf("%s\n", input);
    int min = solve(input);
    sum += min;

  }
}

void partB(FILE *stream) {
  parseInputB(stream);

  printf("Answer: %d\n", sum);
}
void partA(FILE *stream) {
  parseInput(stream);

  printf("Answer: %d\n", sum);
}

int main(int argc, char* argv[]) {
  char* filename = argc < 2 ? "test.txt" : argv[1];
  FILE *stream = fopen(filename, "r");

  if (stream == NULL) {
    perror("File not found");
    return 1;
  }
  // partA(stream);
  partB(stream);

  // printf("equal %d\n", isBarcodeEqual("?r", "v", 1));
  fclose(stream);
  return 0;
}
