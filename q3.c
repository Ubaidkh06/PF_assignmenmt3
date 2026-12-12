#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Book
{
	int ID;
	char title[40];
	float price;
	int copies;
};

// prototypes:
struct Book *allocateBooks(int n);
void inputBooks(struct Book *array, int N);
float calculateTotalValue(struct Book *books, int n); //
int findMostExpensive(struct Book *books, int n); // index of most expensive
float calculateMedianPrice(struct Book *books, int n); // make a temp array for median
float calculateReorderCost(struct Book *books, int n, int *reorderCount);

int main(void)
{
	int n;
	do
	{
		printf("Number of books: ");
		scanf("%d", &n);	
	} while (n <= 0);
	
	struct Book *books = allocateBooks(n);
	if (books == NULL)
	{
		printf("malloc failed");
		return 1;
	}

	inputBooks(books, n);
	
	displayBooks(books, n);
	
	float totalValue = calculateTotalValue(books, n);
	printf("Total inventory value: Rs. %0.2f\n", totalValue);
	
	int high_index = findMostExpensive(books, n);
	printf("Most expensive book: %s (Rs. %0.2f)\n", books[high_index].title, books[high_index].price);
	
	float median = calculateMedianPrice(books, n);
	if (median == -1)
	{
		printf("malloc failed\n");
		return 1;
	}
	printf("Median price: Rs. %0.2f\n\n", median);

	int reorderCount = 0;
	float reorderCost = calculateReorderCost(books, n, &reorderCount);
	printf("Books to reorder: %d\n", reorderCount);
	printf("Total reorder cost: Rs. %0.2f\n", reorderCost);

}

struct Book *allocateBooks(int n)
{
	return malloc(sizeof(struct Book) * n);	
}

void inputBooks(struct Book *array, int n)
{
	int i, j;
	for (i = 0; i < n; i++)
	{
		char title[40];
		printf("Book %d\n", i + 1);
		
		printf("\tID: ");
		scanf("%d", &array[i].ID);
		fflush(stdin);		
		printf("\ttitle: ");
		fgets(title, sizeof(title), stdin);
		
		for (j = 0; j < strlen(title) - 1; j++)
		{
			array[i].title[j] = title[j];
		}
		array[i].title[j] = '\0';

		printf("\tprice: ");
		scanf("%f", &array[i].price);
		
		printf("\tcopies: ");
		scanf("%d", &array[i].copies);
		
	}
}

void displayBooks(struct Book *array, int n)
{
	printf("%-5s | %-40s | %-10s | %5s\n", "ID", "Title" , "Price", "Qty");
	printf("----------------------------------------------------------------------\n");
	int i;
	for (i = 0; i < n; i++)
	{
		printf("%-5d | %-40s | %-10.2f | %-5d\n", array[i].ID, array[i].title, array[i].price, array[i].copies);
	}
	printf("\n----------------------------------------------------------------------\n\n");
}

float calculateTotalValue(struct Book *books, int n)
{
	int i;
	int total = 0;
	for (i = 0; i < n; i++)
	{
		total += books[i].price * books[i].copies;
	}
	
	return total;
}

int findMostExpensive(struct Book *books, int n)
{
	int high_index = 0;
	int i;
	for (i = 0; i < n; i++)
	{
		if (books[i].price > books[high_index].price)
		{
			high_index = i;
		}
	}
	
	return high_index;
}

float calculateMedianPrice(struct Book *books, int n)
{
	int i, j;
	struct Book *temp = malloc(sizeof(struct Book) * n);
	struct Book trav;
	if (temp == NULL)
	{
		return -1;
	}
	
	for (i = 0; i < n; i++)
	{
		temp[i] = books[i];
	}
	
	// sorting highest to lowest
	for (i = 0; i < n - 1; i++)
	{
		for (j = 0; j < n - 1 - i; j++)
		{
			if (temp[j + 1].price > temp[j].price)
			{
				trav = temp[j];
				temp[j] = temp[j + 1];
				temp[j + 1] = trav;
			}
		}
	}
	
	float median;
	if (n % 2 == 1) // odd
	{
		median = temp[n / 2].price;
	}
	else // even
	{
		median = (temp[n / 2].price + temp[(n / 2) - 1].price) / 2;
	}
	
	free(temp);	
	return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount)
{
	printf("Reorder report (stock below 5, restock to 10 copies):\n");
	int i;
	int copiesCount;
	float orderPrice;
	float sum = 0;
	for (i = 0; i < n; i++)
	{
		if (books[i].copies < 5)
		{
			copiesCount = 10 - books[i].copies;
			orderPrice = copiesCount * 0.8 * books[i].price;
			printf("%s - order %d copies - Rs. %0.2f\n", books[i].title, copiesCount, orderPrice);
			*reorderCount = *reorderCount + 1;
			sum += orderPrice;
			
		}
	}
	
	return sum;
}
