#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define MAX 9
const char *candidates[MAX];

typedef struct
{
  int winner;
  int loser;
} pair;

bool vote(int rank, char *name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);
bool creates_cycle(int winner, int loser);

int preferences[MAX][MAX];
bool locked[MAX][MAX];
int ranks[MAX];
pair pairs[MAX * (MAX - 1) / 2];
int pair_count;
int candidate_count;

int main(int argc, char *argv[])
{
  if (argc < 2)
  {
    printf("Usage: tideman [candidate ...]\n");
    return 1;
  }
  else
  {
    candidate_count = argc - 1;
    for (int i = 0; i < candidate_count; i++)
    {
      for (int j = i + 1; j < candidate_count; j++)
      {
        if (strcasecmp(argv[i + 1], argv[j + 1]) == 0)
        {
          printf("Candidates must be unique.\n");
          return 1;
        }
      }
    }
    if (candidate_count > MAX)
    {
      printf("Maximum number of candidates is %i\n", MAX);
      return 1;
    }
    else
    {
      for (int i = 0; i < candidate_count; i++)
      {
        candidates[i] = argv[i + 1];
      }
      for (int i = 0; i < candidate_count; i++)
      {
        for (int j = 0; j < candidate_count; j++)
        {
          locked[i][j] = false;
        }
      }
      int n;
      printf("Number of voters: ");
      scanf("%d", &n);
      printf("\n");
      for (int i = 0; i < n; i++)
      {
        printf("Voter %d:\n", i + 1);
        for (int j = 0; j < candidate_count; j++)
        {
          char name[100];
          printf("    Rank %d: ", j + 1);
          scanf("%s", name);
          if (!vote(j, name, ranks))
          {
            printf("Invalid vote.\n");
            return 1;
          }
        }
        record_preferences(ranks);
        printf("\n");
      }
      add_pairs();
      sort_pairs();
      lock_pairs();
      print_winner();
    }
  }
}

bool vote(int rank, char *name, int ranks[])
{
  for (int i = 0; i < candidate_count; i++)
  {
    if (strcasecmp(name, candidates[i]) == 0)
    {
      ranks[rank] = i;
      return true;
    }
  }
  return false;
}

void record_preferences(int ranks[])
{
  for (int i = 0; i < candidate_count; i++)
  {
    for (int j = i + 1; j < candidate_count; j++)
    {
      preferences[ranks[i]][ranks[j]]++;
    }
  }
}

void add_pairs(void)
{
  for (int i = 0; i < candidate_count; i++)
  {
    for (int j = i + 1; j < candidate_count; j++)
    {
      if (preferences[i][j] > preferences[j][i])
      {
        pairs[pair_count].winner = i;
        pairs[pair_count].loser = j;
        pair_count++;
      }
      else if (preferences[i][j] < preferences[j][i])
      {
        pairs[pair_count].winner = j;
        pairs[pair_count].loser = i;
        pair_count++;
      }
    }
  }
}

void sort_pairs(void)
{
  for (int i = 0; i < pair_count - 1; i++)
  {
    for (int j = 0; j < pair_count - i - 1; j++)
    {
      int strength1 = preferences[pairs[j].winner][pairs[j].loser];
      int strength2 = preferences[pairs[j + 1].winner][pairs[j + 1].loser];
      if (strength1 < strength2)
      {
        pair temp = pairs[j];
        pairs[j] = pairs[j + 1];
        pairs[j + 1] = temp;
      }
    }
  }
}

void lock_pairs(void)
{
  for (int i = 0; i < pair_count; i++)
  {
    if (creates_cycle(pairs[i].winner, pairs[i].loser) == false)
    {
      locked[pairs[i].winner][pairs[i].loser] = true;
    }
  }
}

bool creates_cycle(int winner, int loser)
{
  if (loser == winner)
  {
    return true;
  }
  for (int i = 0; i < candidate_count; i++)
  {
    if (locked[loser][i])
    {
      if (creates_cycle(winner, i))
      {
        return true;
      }
    }
  }
  return false;
}

void print_winner(void)
{
  for (int i = 0; i < candidate_count; i++)
  {
    int winner = 0;
    for (int j = 0; j < candidate_count; j++)
    {
      if (locked[j][i])
      {
        winner++;
        if (winner != 0)
        {
          break;
        }
      }
    }
    if (winner == 0)
    {
      printf("The winner for this election is : %s\n", candidates[i]);
    }
  }
}
