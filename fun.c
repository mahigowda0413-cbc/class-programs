#include <stdio.h>
int sum(void);
int main()
{
    int x;
x = sum();
printf("Result = %d", x);
return 0;
}
int sum(void)
{
int a, b, x;
printf("Enter two numbers\n");
scanf("%d%d", &a, &b);
x = a + b;
return x;
}
Output:
