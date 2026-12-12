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
int findMax(const Event* a, int length);
void sortEvents(Event* a, int length);
void writeArchive(const char* travel, const Event* a, int length);
int archiveBuffer(const Event* buffer, int length, const char* travel, int* removed, Event	eventMax, int haveMax);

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

int findMax(const Event* a, int length)
{
	if (length <= 0) return -1;
	int mx = 0;

	for (int i = 0; i < length; i++)
	{
		if (a[i].requests > a[mx].requests)
			mx = i;
	}
	return mx;
}

void sortEvents(Event* a, int length)
{
	for (int i = 0; i < length - 1; i++)
	{
		for (int j = 0; j < length - 1; j++)
		{
			if (a[j].requests > a[j + 1].requests)
			{
				Event tmp = a[j];
				a[j] = a[j + 1];
				a[j + 1] = tmp;
			}
		}
	}
}

void writeArchive(const char* travel, const Event* a, int length)
{
	FILE* f = fopen(travel, "a");
	if (!f) return;
	for (int i = 0; i < length; i++)
	{
		fpritf("%02d:%02d %02d %d %d\n", a[i].h, a[i].m, a[i].node, a[i].requests, a[i].errors);
	}
	fclsoe(f);
}

int archiveBuffer(const Event* buffer, int length, const char* travel, int* removed, Event	eventMax, int haveMax)
{
	Event tmp[10];
	int newLength = processDuplicate(buffer, length, tmp);
	*removed = length - newLength;

	int idMax = findMax(tmp, newLength);
	if (idMax != -1)
	{
		eventMax = tmp[idMax];
		haveMax = 1;
	}
	else
	{
		haveMax = 0;
	}

	sortEvents(tmp, newLength);
	writeArchive(travel, tmp, newLength);

	return newLength;
}
