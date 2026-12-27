#include<stdio.h>
int main(){
    int n;
    scanf("%d", &n);
    int arr[n], visit[n];
    int count = 0;
    for(int i = 0; i<n ; i++)
    {
        scanf("%d", &arr[i]);
        visit[i]=0;

    }
    count =0;
    int i = 0;
    while ( i>=0 && i<n)
        {

        if (visit[i]==0)
            {
           visit[i] = 1;
            count++;

            }
        if (arr[i]%2==1)
         {
             if(arr[i]>0)
             {
                 arr[i]--;
             }

            i++;
        }
        else
        {
          if(arr[i]>0)
          {
              arr[i]--;
          }
          i--;
        }
    }
    long long sum = 0;
    for(int j = 0; j<n; j++){
        sum = sum + arr[j] ;
    }
    printf("%d %lld", count ,sum);

return 0;
}

