#include "differentia.h"
#include <math.h>

int add(int a, int b){ return a + b;}
int sub(int a, int b){ return a - b;}
int mul(int a, int b){ return a * b;}

int divid(int a, int b)
{ 
    START_FUNC

    if (b == 0)
    {
        fprintf(stderr, RED"CALCULATION ERROR. DIVIDE BY ZERO\n"DEFUALT);
        return PZ;
    }

    END_FUNC
    return a / b;
}

int power(int a, int b)
{ 
    START_FUNC

    if (a < 0)
    {
        fprintf(stderr, RED"CALC ERROR. NEGATIVE NUMBER TO REAL POWER\n"DEFUALT);
        return PZ;
    }

    END_FUNC
    return (int) pow((double) a, (double) b);
}
