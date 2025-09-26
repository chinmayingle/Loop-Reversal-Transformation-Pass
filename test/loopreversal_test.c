#include <stdio.h>

int main() {
  int i,j;
  int n=32;

  n=n+3;
  n=n+90;
  
  int a[100],b[100][100];
  for(i = 0;i<100;i++)
{
  for(int j=0;j<100;j++)
 {
   b[i][j] -=3;
   printf("%d%d%d",i,j,b[i][j]);
//    std::cout<<i<<" "<<j<<" "<<b[i][j]<<"  \n";
   }
   }




return 0;
}