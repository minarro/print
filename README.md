#Print
A C library that provides printf-style functions which allow variables to be placed in situ rather than after the format string. A typical call looks like this:
  
```
int a = 1;
long double b = 8.1L;
print(V(a) " divided by " V(b) " equals " V(a/b) "\n");
```
  
-The `print` macro prints any number of string arguments, variable or literal.
- `S(X)` converts `X` to a string regardless of type, and `V(X)` expands to `"", S(X), ""` hiding the commas needed to separate the arguments to print.
-The `S` macro creates a 64-byte compound literal buffer to store each string.
-For variables that are already strings, use the `W(X)` macro which expands to `"", X, ""` thus bypassing the compound literal which would impose a length limit.
-You can change the buffer size by defining S_BSZ before including print.h.
-`fprint` and `snprint` variants are also provided.
