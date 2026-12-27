#include<stdio.h>
int main(){
    int x, div, i = 0, left;
    scanf("%d", &x);
    div = x /5;
    i = i + div;
    left = x%5;
    if (left ==0){
        printf("%d\n", i);
    }
    else {
    div= left /4;
    left = left%4;
     if (left ==0){
            i = i + div;
        printf("%d\n", i);}
     else{div= left /3;
    left = left%3;
     if (left ==0){
            i = i + div;
        printf("%d\n", i);}

    else {div= left /2;
    left = left%2;
     if (left ==0){
            i = i + div;
        printf("%d\n", i);}
        else {div= left /1;
    left = x%1;
     if (left ==0){
            i = i + div;
        printf("%d\n", i);
     }
    }

     }
    }
    }
return 0;
}
