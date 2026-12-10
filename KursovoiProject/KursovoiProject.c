#define _CRT_NO_SECURE_WARNINGS

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>

#define MAX_EVENTS 100

int addEvent(Event* buffer, int count, Event e);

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