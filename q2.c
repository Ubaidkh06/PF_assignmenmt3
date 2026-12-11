#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		printf("error: file not provided.\n");
		return 1;
	}
	FILE *fptr = fopen(argv[1], "w");
	
	int N;
	printf("Enter N (grid dimensions): ");
	scanf("%d", &N);
	
	int G;
	printf("Enter G (number of generations to stimulate): ");
	scanf("%d", &G);
	
	fprintf(fptr, "%d\n%d\n", N, G);
	// current grid:
	int** curr_grid = malloc(sizeof(int*) * N);
	if (curr_grid == NULL)
	{
		printf("malloc fialed\n");
		return 1;
	}

	int i, j;
	for (i = 0; i < N; i++)
	{
		curr_grid[i] = malloc(sizeof(int) * N);
		if (curr_grid[i] == NULL)
		{
			printf("malloc failed\n");
			for (j = 0; j < i; j++)
			{
				free(curr_grid[j]);
			}
			free(curr_grid);
			return 1;
		}
	}

	// next grid
	int** next_grid = malloc(sizeof(int*) * N);
	if (next_grid == NULL)
	{
		printf("malloc fialed\n");
		return 1;
	}

	for (i = 0; i < N; i++)
	{
		next_grid[i] = malloc(sizeof(int) * N);
		if (next_grid[i] == NULL)
		{
			printf("malloc failed\n");
			for (j = 0; j < i; j++)
			{
				free(next_grid[j]);
			}
			free(next_grid);
			return 1;
		}
	}

	for (i = 0; i < N; i++)
	{
		printf("for line %d:\n", i + 1);
		for (j = 0; j < N; j++)
		{
			do
			{
				printf("\tnum %d (0 = dead, 1 = live): ", j + 1);
				scanf("%d", &curr_grid[i][j]);
			}
			while (curr_grid[i][j] != 1 && curr_grid[i][j] != 0);
			fprintf(fptr, "%d ", curr_grid[i][j]);
		}
		fprintf(fptr, "\n");
	}
	fclose(fptr);

	int generation;
	int count;
	int k, l;
	for (generation = 0; generation < G; generation++)
	{
		for (i = 0; i < N; i++) // current rows
		{
			for (j = 0; j < N; j++) // current columns
			{
				count = 0;
				for (k = i - 1; k < i + 2; k++) // from previous row to next row
				{
					for (l = j - 1; l < j + 2; l++) // from previous column to next column
					{
						if (k >= 0 && k < N && l >= 0 && l < N && !(k == i && l == j)) // check if inside boundary
						{
							count += curr_grid[k][l]; //count live neighbours
						}
					}
				}
				if (curr_grid[i][j] == 1) // if the current cell is live
				{
					if (count < 2) // live cell with less than 2 neighbours die
					{
						next_grid[i][j] = 0;
					}
					else if (count == 2 || count == 3) // 2-3 neighbours = live
					{
						next_grid[i][j] = 1;
					}
					else // greater than 3 neighbours = die
					{
						next_grid[i][j] = 0;
					}
				}
				else // if the current cell is dead
				{
					if (count == 3) // if 3 neighbours, dead becomes live
					{
						next_grid[i][j] = 1;
					}
					else
					{
						next_grid[i][j] = 0;
					}
				}
			}
		}

		for (i = 0; i < N; i++)
		{
			for (j = 0; j < N; j++)
			{
				curr_grid[i][j] = next_grid[i][j];
			}
		}
	}

	fptr = fopen("output.txt", "w");
	for (i = 0; i < N; i++)
	{
		for (j = 0; j < N; j++)
		{
			fprintf(fptr, "%d ", curr_grid[i][j]);
		}
		fprintf(fptr, "\n");
	}
	fclose(fptr);

	for (i = 0; i < N; i++)
	{

		free(curr_grid[i]);
		free(next_grid[i]);
	}
	free(curr_grid);
	free(next_grid);

}
