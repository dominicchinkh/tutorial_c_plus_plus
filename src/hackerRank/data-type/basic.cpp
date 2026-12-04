#include <iostream>

using namespace std;

int main(int argc, char *argv[]) 
{
    // Int ("%d"): 32 Bit integer
    // Long ("%ld"): 64 bit integer
    // Char ("%c"): Character type
    // Float ("%f"): 32 bit real value
    // Double ("%lf"): 64 bit real value

    int i;
    long l;
    char ch;
    float f;
    double d;

    scanf("%d %ld %c %f %lf", &i, &l, &ch, &f, &d);

    printf("%d\n",    i);
    printf("%ld\n",   l);
    printf("%c\n",   ch);
    printf("%.3f\n",  f);
    printf("%.9lf\n", d);

    return 0;
}