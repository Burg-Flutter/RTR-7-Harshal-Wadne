

#include <stdio.h>
#include <limits.h>

int main(int a)
{
    // char x = '1';
    // printf("Size of char : %zu bytes \n",sizeof(x));
    // printf("Value : %d\n",x);

    // int max = INT_MAX;
    // int overflowed = max+2;
    // printf("max : %d\n",max);
    // printf("max + 1 : %d\n",overflowed);

    // int result = add(3,5);
    // printf( "sum : %d\n",result);
    // int x = 12;
    // int result = tryToModify(x);
    // printf(" ans : %d\n", result);

    int num [5] = {1,2,3,4,5};
    printf(" array : %d\n",num[0]);
    for(int i = 0; i< 5;i++){
        printf(" array : %d\t",num[i]);
    }

    return 0;
}

int add(int a , int b){
    int sum = a+b ;
    return sum;
}

int tryToModify(int y){
   int x = 100;
    x += y;
    printf("x : %d\n", x);
}