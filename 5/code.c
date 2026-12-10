#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "../helpers.c"

typedef enum OpType {
  APPEND,
  MULTIPLY,
  DIVIDE,
  REPLACE,
  OCT,
  BKSP,
} OpType;
typedef struct Instruction {
  OpType op;
  int left;
  int right;
} Instruction;


const int MAX_SIZE = 1000;
int cache[10000];
unsigned long sum = 0;

void printInstruction(Instruction *ins) {
  char *operation;
  switch (ins->op) {
    case APPEND:
      operation = "append";
      break;
    case MULTIPLY:
      operation = "multiply";
      break;
    case DIVIDE:
      operation = "divide";
      break;
    case REPLACE:
      operation = "replace";
      break;
    case OCT:
      operation = "octal";
      break;
    case BKSP:
      operation = "backspace";
      break;
  }
 printf("%s %d %d\n", operation, ins->left, ins->right);
}

void parseInput(FILE *stream, Instruction *buttons) {
  int size = 0;
  char buffer[MAX_SIZE];
  char input[MAX_SIZE];

  if (fgets(buffer, MAX_SIZE, stream) != NULL) {
    const char *p = buffer;
    int consumed;
    while (sscanf(p, " [%99[^]]]%n", input, &consumed) == 1) {
      printf("parsed str: %s\n", input);

      if (*input == '*') {
        int number = atoi(input+1);
        *buttons = (Instruction){ .op = MULTIPLY, .right = number };
      } else if (*input == '/') {
        int number = atoi(input+1);;
        *buttons = (Instruction){ .op = DIVIDE, .right = number };
      } else if (strcmp(input, "oct") == 0) {
        *buttons = (Instruction){ .op = OCT };
      } else if (strcmp(input, "bksp") == 0) {
        *buttons = (Instruction){ .op = BKSP };
      } else if (strncmp(input+1, "->", 2) == 0) {
        char substr[2];
        mempcpy(substr, input, 1);
        substr[1] = '\0';
        int left = atoi(substr);

        mempcpy(substr, input+3, 1);
        substr[1] = '\0';
        int right = atoi(substr);

        *buttons = (Instruction){ .op = REPLACE,  left, right };
      } else {
        int number = atoi(input);
        *buttons = (Instruction){ .op = APPEND, .right = number };
      }

      printInstruction(buttons);
      println();
      buttons += 1;

      p += consumed;
    }

  }

}

int execute(int value, Instruction ins) {
  char valueStr[10];

  int read = sprintf(valueStr, "%d", value);
  switch (ins.op) {
    case APPEND:
      if (value == 0) return ins.right;
      printf("chars: %c %c\n", valueStr[0], valueStr[read-1]);
      valueStr[read] = ins.right+48;
      valueStr[read+1] = '\0';
      printf("chars: %c %c\n", valueStr[0], valueStr[read]);
      printf("read: %d value: %s\n", read, valueStr);


      return atoi(valueStr);
      break;
    case MULTIPLY:
      return value * ins.right;
      break;
    case DIVIDE:
      return value / ins.right;
      break;
    case REPLACE:
      for (int i = 0; valueStr[i] != '\0'; i++) {
        if (valueStr[i] == ins.left+48) {
          valueStr[i] = ins.right+48;
        }
      }
      return atoi(valueStr);
      break;
    case OCT:
      if (value == 0) return 0;
      int written = sprintf(valueStr, "%o", value);
      valueStr[written] = '\0';
      return atoi(valueStr);

      break;
    case BKSP:
      printf("BKSP %d %s\n", read, valueStr);
      if (value == 0) return 0;
      valueStr[read-1] = '\0';
      return atoi(valueStr);
      break;
  }
  return 0;
}
void solve(Instruction *buttons, int count, int acc) {
  if (count == 3) return;

  for (int j = 0; j < 9; j++) {
    Instruction ins = buttons[j];
    int result = execute(acc, ins);
    printf("%d\n", result);
    if (!cache[result]) {
      sum += result;
    }
    cache[result] = 1;

    solve(buttons, count+1, result);
  }
}

void solveB(Instruction *buttons, int count, int acc) {
  printf("%d\n", count);
  if (cache[acc]) return;

  if (!cache[acc]) {
    cache[acc] = 1;
    sum += acc;
  }

  for (int j = 0; j < 9; j++) {
    Instruction ins = buttons[j];
    int result = execute(acc, ins);
    printf("%d\n", result);

    if (result <= 9999) {
      solveB(buttons, count+1, result);
    }
  }
}
void partA(FILE *stream) {
  Instruction buttons[9];
  parseInput(stream, buttons);

  solveB(buttons, 0, 0);

  // solve(buttons, 2, 99);
  // int r = execute(9, buttons[2]);
  // for (int i = 1; i<10000; i++) {
  //   if (cache[i]) printf("%d\n", i);
  // }
  printf("%lu\n", sum);
}

int main(int argc, char* argv[]) {
  char* filename = argc < 2 ? "test.txt" : argv[1];
  FILE *stream = fopen(filename, "r");

  if (stream == NULL) {
    perror("File not found");
    return 1;
  }
  partA(stream);

  // printf("equal %d\n", isBarcodeEqual("?r", "v", 1));
  fclose(stream);
  return 0;
}
