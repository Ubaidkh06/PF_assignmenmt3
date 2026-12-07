#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// structs:
struct dot
{
	int type;
	float x;
	float y;
};

struct line
{
	int type;
	float x1, y1, x2, y2;
};

struct triangle
{
	int type;
	float x1, y1, x2, y2, x3, y3;
};

struct rectangle
{
	int type;
	float x, y, width, height;
};


// prototypes:

float calculateProperty(void *shapePtr, int propertyType);

int main(void)
{
	struct dot *dot = malloc(sizeof(struct dot));
	*dot = (struct dot){0, 3, 4};

	struct line *line = malloc(sizeof(struct line));
	*line = (struct line){1, 3, 4, 6, 8};
	
	struct triangle *triangle = malloc(sizeof(struct triangle));
	*triangle = (struct triangle){2, 0, 0, 4, 0, 2, 10};
	
	struct rectangle *rectangle = malloc(sizeof(struct rectangle));
	*rectangle = (struct rectangle){3, 4, 2, 10, 20};
	
	void *array[] = {dot, line, triangle, rectangle};
	
	int shape;
	printf("1) Dot\n");
	printf("2) Line\n");
	printf("3) Triangle\n");
	printf("4) Rectangle\n\n");
	printf("Choose a shape: ");
	scanf("%d", &shape);
	
	void *shapePtr;
	switch (shape)
	{
		case 1:
			shapePtr = array[0];
			break;
			
		case 2:
			shapePtr = array[1];
			break;
		
		case 3:
			shapePtr = array[2];
			break;
		
		case 4:
			shapePtr = array[3];
			break;
	
		default:
			printf("error: wrong shape choice selected.\n");
			return 1;
	}
	
	int property;
	printf("1) Area\n");
	printf("2) Perimeter/Length\n");
	printf("3) Distance from Origin (0,0)\n\n");
	printf("Choose a property: ");
	scanf("%d", &property);
	
	float result = calculateProperty(shapePtr , property);
	printf("\nResult: %f\n", result); 
	return 0;
}



float calculateProperty(void *shapePtr, int propertyType)
{
	struct dot *d = NULL;
	struct line *l = NULL;
	struct triangle *t = NULL;
	struct rectangle *r = NULL;
	
	switch(*(int*)shapePtr)
	{
		case 0: // dot
			d = (struct dot *)shapePtr;
			if (propertyType == 1 || propertyType == 2)
			{
				return 0;
			}
			else if (propertyType == 3)
			{
				return sqrt(pow(d->x, 2) + pow(d->y, 2));
			}
			else
			{
				return 0;
			}
		case 1: // line
			l = (struct line *)shapePtr;
			if (propertyType == 1)
			{
				return 0;
			}
			else if (propertyType == 2)
			{
				return sqrt(pow(l->x1 - l->x2, 2) + pow(l->y1 - l->y2, 2));
			}
			else if (propertyType == 3)
			{
				return sqrt(pow(l->x1, 2) + pow(l->y1, 2));
			}
			else
			{
				return 0;
			}
		case 2: // triangle
			t = (struct triangle *)shapePtr;
			if (propertyType == 1)
			{
				return 0.5 * fabs( (t->x1 * (t->y2 - t->y3)) + (t->x2 * (t->y3 - t->y1)) + (t->x3 * (t->y1 - t->y2)) );
			}
			else if (propertyType == 2)
			{
				return sqrt(pow((t->x2 - t->x1), 2) + pow((t->y2 - t->y1), 2)) + sqrt(pow((t->x3 - t->x2), 2) + pow((t->y3 - t->y2), 2)) + sqrt(pow((t->x1 - t->x3), 2) + pow((t->y1 - t->y3), 2));
			}
			else if (propertyType == 3)
			{
				return sqrt(pow(t->x1, 2) + pow(t->y1, 2));
			}
			else
			{
				return 0;
			}
		case 3: // rectangle
			r = (struct rectangle *)shapePtr;
			if (propertyType == 1)
			{
				return r->width * r->height;
			}
			else if (propertyType == 2)
			{
				return(2 * r->width) + (2 * r->height);
			}
			else if (propertyType == 3)
			{
				return sqrt(pow(r->x, 2) + pow(r->y, 2));
			}
			else
			{
				return 0;
			}
		
		default:
			printf("Error: wrong shape selected");
			return 0;
	}
}
