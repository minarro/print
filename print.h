#ifndef PRINT_H_
#define PRINT_H_

#include <float.h>
#include <stdio.h>

#define MACRO_NAME(X) #X
#define MACRO_VALUE(X) MACRO_NAME(X)

#ifndef S_BSZ
#define S_BSZ 64
#endif

int fprint_0(FILE *restrict fp, ... /* strings, nullptr */);
int snprint_0(char *restrict buf, size_t bufSize, ... /* strings, nullptr */);
char *toString(char buf[restrict], size_t bufSize, char const *restrict fmt, ...);

#define fprint(FP, ...) fprint_0((FP), __VA_ARGS__, nullptr)
#define snprint(BUF, BSZ, ...) snprint_0((BUF), (BSZ), __VA_ARGS__, nullptr)
#define print(...) fprint_0(stdout, __VA_ARGS__, nullptr)

#define S(X) toString((char[S_BSZ]){""}, S_BSZ, _Generic((X),\
	char: "%c",\
	signed char: "%hhi",\
	unsigned char: "%hhu",\
	short: "%hi",\
	unsigned short: "%hu",\
	int: "%i",\
	unsigned int: "%u",\
	long: "%li",\
	unsigned long: "%lu",\
	long long: "%lli",\
	unsigned long long: "%llu",\
	float: "%." MACRO_VALUE(FLT_DIG) "g",\
	double: "%." MACRO_VALUE(DBL_DIG) "lg",\
	long double: "%." MACRO_VALUE(LDBL_DIG) "Lg",\
	char *: "%s",\
	const char *: "%s"), (X))\

#define V(X) "", S(X), ""
#define W(X) "", (X), ""
#define SF(F, X) toString((char[S_BSZ]){""}, S_BSZ, (F), (X))
#define VF(F, X) "", SF((F), (X)), ""

#endif
