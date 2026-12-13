#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdbool.h>
#include <assert.h>

void check( bool success, int exitval, char *format, ... );
int getIdx( char c );
int compare( const void *pa, const void *pb );

int main( int argc, char **argv ) {
    check( argc >= 2, 1, "Usage: %s filename", argv[0] );

    FILE *f = fopen( argv[1], "r" );
    check( f != NULL, 1, "Error: Could not open %s.", argv[1] );

    #define LEN 1500
    char moves[ LEN ];
    check( fgets( moves, LEN, f ), 1, "Failed to read string from file" );
    fclose( f );
    size_t M = strlen( moves ); // Number of moves
    #define C 6

    qsort( moves, M, sizeof(char), compare );

    int pos = 0;
    int  idx0 = 0; // start at 'r'
    int  idx1;
    for ( int i = 0 ; i < M ; i++ ) {
        idx1 = getIdx( moves[ i ] );
        if ( idx1 > idx0 ) pos += idx1 - idx0;
        else               pos += idx1 - idx0 + C;
        idx0 = idx1;
    }
    printf( "%d\n", pos );

    return 0;
}

int getIdx( char c ) {
    switch( c ) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
    assert( false );
    return -1;
}

int compare( const void *pa, const void *pb ) {
    char a = *(char*)pa;
    char b = *(char*)pb;
    int idxa = getIdx( a );
    int idxb = getIdx( b );
    if ( a == 'r' ) return -1;
    if ( b == 'r' ) return +1;
    return idxb - idxa;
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