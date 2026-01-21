#include "print.h"
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int fprint_0(FILE *restrict fp, ... /* strings, nullptr */)
{
	assert(fp);
	va_list ap;
	va_start(ap, fp);

	int count = 0;
	char *s;
	while((s = va_arg(ap, char *)))
	{
		if(fputs(s, fp) == EOF)
		{
			va_end(ap);
			return -1;
		}
		count += (int)strlen(s);
	}

	va_end(ap);
	return count;
}

int snprint_0(char *restrict buf, size_t bufSize, ... /* strings, nullptr */)
{
	va_list ap;
	va_start(ap, bufSize);
	size_t remainingLen = bufSize - 1;
	size_t requiredLen = 0;
	if(buf && bufSize) buf[0] = '\0';
	char *s;
	while((s = va_arg(ap, char *)))
	{
		size_t sLen = strlen(s);
		requiredLen += sLen;
		if(buf)
		{
			strncat(buf, s, remainingLen);
			remainingLen = remainingLen > sLen? remainingLen - sLen : 0;
		}
	}

	va_end(ap);
	return requiredLen;
}

/* Like snprintf but returns a pointer to the buffer */
char *toString(char *restrict buf, size_t bufSize, char const *restrict fmt, ...)
{
	assert(buf);
	assert(bufSize);
	assert(fmt);
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, bufSize, fmt, ap);
	va_end(ap);
	return buf;
}
