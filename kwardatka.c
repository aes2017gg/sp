#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

char* get_string() {
  const int STRMAXSIZE = 1023;
  int input;
  while ((input = getchar()) != EOF) {
    if (input != ' ' && input != '\n' && input != '\t') {
      break;
    }
  }
  static char line[STRMAXSIZE];
  line[0] = input;
  int sz = 1;
  while ((input = getchar()) != EOF) {
    if (input == ' ' || input == '\n' || input == '\t') {
      break;
    }
    line[sz] = input;
    sz++;
    if (sz > STRMAXSIZE) {
      return nullptr;
    }
  }
  char* small_line = (char*)malloc(sz + 1);
  memcpy(small_line, line, sz);
  small_line[sz] = '\0';
  return small_line;
}

bool is_correct_float(char* string) {
  // this function should be modified to apply exponents
  bool was_point = false;
  int i = 0;
  for (; string[i] != '\0'; i++) {
    if (string[i] > '9' || string[i] < '0') {
      if (string[i] == '-' && i == 0) { 
        continue;
      }
      if (string[i] == '.' && !was_point) {
        was_point = true;
        continue;
      }
      return false;
    }
  }
  if (i == 0) {
    return false;
  }
  if ((string[0] == '-' || string[0] == '.') && i == 1) {
    return false;
  }
  return true;
}


double* solve_linear(double coeff_a, double coeff_b) {
  double* result = (double*)malloc(2 * sizeof(coeff_a));
  if (coeff_a == 0) {
    if (coeff_b == 0) {
      result[0] = -100; // any big negative
    } else {
      result[0] = 0;
    }
    return result;
  }
  result[0] = 1;
  result[1] = -coeff_b / coeff_a;
  return result;
}

double* solve_kwadratka(double coeff_a, double coeff_b, double coeff_c) {
  const double epsilon = 0.0001;
  double* result = (double*)malloc(3 * sizeof(coeff_a));
  if (coeff_a == 0) {
    return solve_linear(coeff_b, coeff_c);
  }
  coeff_b /= coeff_a;
  coeff_c /= coeff_a;
  double square_discriminant = coeff_b * coeff_b - 4 * coeff_c;
  if (square_discriminant < 0) {
    result[0] = 0;
    return result;
  }
  if (square_discriminant < epsilon) {
    result[0] = 1;
    result[1] = -coeff_b / 2;
    return result;
  }
  double discriminant = sqrt(square_discriminant);
  result[0] = 2;
  result[1] = (-coeff_b - discriminant) / 2;
  result[2] = (-coeff_b + discriminant) / 2;
  return result;
}

int main() {
  printf("Enter coefficents a, b, c of equation ax^2 + bx + c = 0\n");
  char* str_a = get_string();
  if (str_a == nullptr) {
    printf("YOUR TAKING TOO LONG ENTER\n");
    return 0;
  }
  // I do not think, that there is a possibility not to copypaste this
  char* str_b = get_string();
  if (str_a == nullptr) {
    printf("YOUR TAKING TOO LONG ENTER\n");
    return 0;
  }
  char* str_c = get_string();
  if (str_a == nullptr) {
    printf("YOUR TAKING TOO LONG ENTER\n");
    return 0;
  }
  if (!(is_correct_float(str_a) && is_correct_float(str_b) 
        && is_correct_float(str_c))) {
    printf("Incorrect enter\n");
    return 0;
  }
  // Okay, that copypaste may be removed by using get_float() function
  double coeff_a = strtod(str_a, nullptr);
  double coeff_b = strtod(str_b, nullptr);
  double coeff_c = strtod(str_c, nullptr);
  free(str_a);
  free(str_b);
  free(str_c);
  double* answers = solve_kwadratka(coeff_a, coeff_b, coeff_c);
  const double convertion_coeff = 0.2;
  int results = (int)(answers[0] + convertion_coeff);
  if (results < 0) {
    printf("Too much answers\n");
  } else if (results == 0) {
    printf("No answers\n");
  } else {
    printf("%d answers\n", results);
    for (int i = 1; i <= results; i++) {
      printf("%f ", answers[i]);
    }
    printf("\n");
  }
  free(answers);
  return 0;
}