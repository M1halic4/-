#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>

#define MAX_EVENTS 100
#define MIN_RECORDS 30

typedef struct {
	int h, m, node, requests, errors;
}Event;

int addEvent(Event* buffer, int count, Event e);
int checkEvent(const char* line, Event* e);
int timeDifference(const Event* a, const Event* b);
int checkArchive(const Event* buffer, int count);
int isDuplicate(const Event* a, const Event* b);
int processDuplicate(const Event* source, int length, Event* result);


int main()
{
	setlocale(LC_ALL, "RUS");

	return 0;
}

int addEvent(Event* buffer, int count, Event e)
{
	if (count >= MAX_EVENTS) return 0;
	buffer[count] = e;
	return count++;
}

int checkEvent(const char* line, Event* e)
{
	if (sscanf(line, "%d:%d %d %d %d", &e->h, &e->m, &e->node, &e->requests, &e->errors) != 5)
		return 0;
	return &e->h >= 0 && &e->h <= 23 && &e->m >= 0 && &e->m <= 59 && &e->node >= 0 && &e->requests >= 0 && &e->errors >= 0;
}

int timeDifference(const Event* a, const Event* b)
{
	int d = (b->h * 60 + b->m) - (a->h * 60 + a->m);
	return d < 0 ? d + 1440 : d;
}

int checkArchive(const Event* buffer, int count)
{
	if (count < MIN_RECORDS) return 0;
	return timeDifference(&buffer[0], &buffer[count - 1]) >= 60;
}

int isDuplicate(const Event* a, const Event* b)
{
	return a->node == b->node && a->requests == b->requests;
}

int processDuplicate(const Event* source, int length, Event* result)
{
	int count = 0;

	for (int i = 0; i < length; i++)
	{
		int duplicate = 0;
		for (int j = 0; j < count && !duplicate; j++)
		{
			duplicate = isDuplicate(&source[i], &result[j]);
		}
		if (!duplicate) result[count++] = source[i];
	}
	return count;
}