#include<stdio.h>
struct movies
{
    int ID;
    char name;
    int duration;
    char language;
};
int main()
{ struct movies s[5];
for(int i = 0 ; i<5; i++)
{
    scanf("%d", &s[i].ID);
    scanf("%s", s[i].name);
    scanf("%d", &s[i].duration);
    scanf("%s", s[i].language);
}
    int min = s[0].duration;
 for(int i = 1; i<5; i++)
 {
     if(s[i].duration < min)
     {
         min = s[i].duration;
     }
 }
 for(int i = 0; i<5; i++)
 {
     if(s[i].duration == min)
     {
         printf("%s\n",s[i].name);
     }
 }
    return 0;
}

