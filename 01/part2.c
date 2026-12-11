#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdbool.h>

#define MAX_ELEMENTS 2100
#define MAX_NUMBER   1000

void check( bool success, int exitval, char *format, ... );

int main( int argc, char **argv ) {
    check( argc >= 2, 1, "Usage: %s filename", argv[0] );

    FILE *f = fopen( argv[1], "r" );
    check( f != NULL, 1, "Error: Could not open %s.", argv[1] );

    int numbers[ MAX_ELEMENTS ];

    #define LEN 32
    char line[ LEN ];
    int idx = 0;
    while ( fgets( line, LEN, f ) ) {
        check( idx < MAX_ELEMENTS, 1, "Too many lines in the file. Lines must be <= %d", MAX_ELEMENTS );
        sscanf( line, "%d", &numbers[idx] );
        idx++;
    }
    fclose( f );
    int count = idx;

    int counts[ 1000 ] = {0};

    for ( int i = 0 ; i < count ; i++ ) {
        counts[ numbers[ i ] ]++;
    }

    // Find the first min.
    int minCount = MAX_NUMBER;
    int minVal = -1;
    for ( int i = 0 ; i < MAX_NUMBER ; i++ ) {
        if ( counts[ i ] > 0 && counts[ i ] < minCount ) {
            minCount = counts[ i ];
            minVal = i;
        }
    }
    int min1 = minVal;
    counts[ minVal ] = 0;

    // Find the second min.
    minCount = MAX_NUMBER;
    minVal = -1;
    for ( int i = 0 ; i < MAX_NUMBER ; i++ ) {
        if ( counts[ i ] > 0 && counts[ i ] < minCount ) {
            minCount = counts[ i ];
            minVal = i;
        }
    }
    int min2 = minVal;
    counts[ minVal ] = 0;

    // Find the third min.
    minCount = MAX_NUMBER;
    minVal = -1;
    for ( int i = 0 ; i < MAX_NUMBER ; i++ ) {
        if ( counts[ i ] > 0 && counts[ i ] < minCount ) {
            minCount = counts[ i ];
            minVal = i;
        }
    }
    int min3 = minVal;
    counts[ minVal ] = 0;

    int ans = min1 * min2 * min3;
    printf( "%d\n", ans );

    return 0;
}

void check( bool success, int exitval, char *format, ... ) {
    if ( success ) return;
    va_list args;
    va_start( args, format );
    vprintf( format, args );
    va_end( args ); 
    printf("\n");
    exit( exitval );
}