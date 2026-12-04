#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

#include "../helpers.c"


int compareIntDesc(const void *a, const void *b) {
  const int *point_a = (const int*)a;
  const int *point_b = (const int*)b;

  return *point_a - *point_b;
}


int parseInput(FILE *stream, char input[200][200]) {
  int size = 0;
  char buffer[200];
  while(fgets(buffer, 200, stream)) {
    sscanf(buffer, "%s", input[size]);
    size++;
  }
  return size;
}

int isInBounds(int x, int y) {
  return x >= 0 && x < 200 && y >= 0 && y < 200;
}

void partA(FILE *stream) {
  char input[200][200];
  int size = parseInput(stream, input);
  int totalA = 0;
  int totalB = 0;

  printf("size: %d\n", size);
  for (int i = 0; i < size-1; i++) {
    for (int j = 0; j < size-1; j++) {
      char a = input[i][j];
      // printf("%c", input[i][j]);
      // printf("%c %d %d\n", cell, i, j);
      if (a == '#') {
        // part A
        int max = j > i ? j : i;
        for (int k = 1; k < size - max; k++) {
          int b = input[i+k][j];
          int c = input[i][j+k];
          int d = input[i+k][j+k];

          if (b == '#' && c == '#' && d == '#') {
            totalA += 1;
          }
        }
        for (int m = 1; m < size - i; m++) {
          for (int n = 0; n < size - j; n++) {
            // m = 2, n = 1
            int ib = i+m;
            int jb = j+n;
            if (!isInBounds(ib, jb)) break;
            char b = input[ib][jb];

            int ic = ib-n;
            int jc = jb+m;
            if (!isInBounds(ic, jc)) break;
            char c = input[ic][jc];

            int id = ic-m;
            int jd = jc-n;
            if (!isInBounds(id, jd)) break;
            char d = input[id][jd];

            // printf("%d %d\n", i, j);
            // printf("%d %d\n", i+k, j);
            // printf("%d %d\n", i, j+k);
            // printf("%d %d\n", i+k, j+k);

            if (b == '#' && c == '#' && d == '#') {
              totalB += 1;
            }
          }
        }
      }
    }
  }
  printf("Part A: %d\n", totalA);
  printf("Part B: %d\n", totalB);
}

int main(int argc, char* argv[]) {
  char* filename = argc < 2 ? "test.txt" : argv[1];
  FILE *stream = fopen(filename, "r");

  if (stream == NULL) {
    perror("File not found");
    return 1;
  }
  partA(stream);

  fclose(stream);
  return 0;
}
