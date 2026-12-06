#include "calc.h"
#include <math.h>
double add(double a, double b) {
    return a + b;
}

double sub(double a, double b) {
    return a - b;
}

double mul(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}
double mod(double a, double b) {
    return fmod(a, b);
}

double power(double a, double b) {
    return pow(a, b);
}
double square_root(double a) {
    return sqrt(a);
}

double absolute(double a) {
    return fabs(a);
}