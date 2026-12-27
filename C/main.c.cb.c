#include<stdio.h>
int main(){
long a;
scanf("%ld", &a);
long hex = a%16;
if(hex==10){
    printf("A");
}
  else if (hex==11)
    printf("B");
  else if (hex==12)
    printf("C");
    else if (hex==13)
    printf("D");
    else if (hex==14)
    printf("E");
    else if (hex==15)
    printf("F");


return 0;
}
