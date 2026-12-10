#define _CRT_NO_SECURE_WARNINGS

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>

#define MAX_EVENTS 100

int addEvent(Event* buffer, int count, Event e);
int checkEvent(const char* line, Event* e);

typedef struct {
	int h, m, n, requests, errors;
}Event;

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
	if (sscanf(line, "%d:%d %d %d %d", &e->h, &e->m, &e->n, &e->requests, &e->errors) != 5)
		return 0;
	return &e->h >= 0 && &e->h <= 23 && &e->m >= 0 && &e->m <= 59 && &e->n >= 0 && &e->requests >= 0 && &e->errors >= 0;
}