// Arquivo: ces10_string.h
//
// [CES -10] T30: Lab07.II
// Igor Braga Weyne da Cunha
// 9430

#ifndef CES10_STRING_H
#define CES10_STRING_H
#include <stddef.h>

typedef enum {ASCENDING, DESCENDING, INVALID} Order ; 

void sort(char *str, Order order);
char* strchr(const char *str, char ch);
char* bstrchr(const char *str, char ch);
char* strstr(const char *str, const char *substr);
char * strcpy ( char * dest , const char * src );
char * strcat ( char * dest , const char * src );     
char * strdup ( const char * str );              
size_t strlen ( const char * str );
int strcmp ( const char * lhs , const char * rhs ); 

#endif