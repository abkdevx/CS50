#include <stdio.h>

int main(void)
{
  int height;
  int result;
  do
  {
    printf("Enter the height of the pyramid : ");
    result = scanf("%d", &height);
    if (result != 1)
    {
      while (getchar() != '\n');
    }
  }
  while (result != 1 || height < 1 || height > 8);

  for(int i = 1; i <= height; i++)
  {

    for (int j = 1; j <= height - i; j++)
    {
      printf(" ");
    }

    for (int k = 1; k <= i; k++)
    {
      printf("#");
    }
    printf("  ");
    for (int k = 1; k <= i; k++)
    {
      printf("#");
    }
    printf("\n");
  }
}


