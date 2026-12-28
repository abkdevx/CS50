#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[])
{
  char plaintext[100];
  if (argc == 2)
  {
    if (strlen(argv[1]) != 26)
    {
      printf("Key must contain 26 characters.\n");
      return 1;
    }
    else
    {
      for (int i = 0; i < 26; i++)
      {
        if (!isalpha(argv[1][i]))
        {
          printf("Key must only contain alphabetic characters.\n");
          return 1;
        }
        for (int k = i + 1; k < 26; k++)
        {
          if (tolower(argv[1][i]) == tolower(argv[1][k]))
          {
            printf("Key must not contain repeated characters.\n");
            return 1;
          }
        }
      }

      printf("plaintext:  ");
      if (fgets(plaintext, sizeof(plaintext), stdin) == NULL)
      {
        return 1;
      }
      plaintext[strcspn(plaintext, "\n")] = '\0';

      for (int i = 0; plaintext[i] != '\0'; i++)
{
    unsigned char c = (unsigned char) plaintext[i];

    if (isupper(c))
    {
        plaintext[i] = toupper((unsigned char) argv[1][c - 'A']);
    }
    else if (islower(c))
    {
        plaintext[i] = tolower((unsigned char) argv[1][c - 'a']);
    }
}
      printf("ciphertext: %s\n", plaintext);
    }
  }

  else
  {
    printf("Usage: ./substitution key\n");
    return 1;
  }
}
