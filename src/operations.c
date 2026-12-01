#include "differentia.h"
#include <math.h>

int equal_dbl(double a, double b)
{
    return fabs(a - b) < 10e-6;
}

double add(double a, double b){ return a + b;}
double sub(double a, double b){ return a - b;}
double mul(double a, double b){ return a * b;}

double divid(double a, double b)
{ 
    START_FUNC

    if (equal_dbl(b, 0))
    {
        fprintf(stderr, RED"CALCULATION ERROR. DIVIDE BY ZERO\n"DEFUALT);
        return NAN;
    }

    END_FUNC
    return a / b;
}

double power(double a, double b)
{ 
    START_FUNC

    if (a < 0)
    {
        fprintf(stderr, RED"CALC ERROR. NEGATIVE NUMBER TO REAL POWER\n"DEFUALT);
        return NAN;
    }

    END_FUNC
    return pow(a, b);
}
