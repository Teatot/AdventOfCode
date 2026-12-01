#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>  
#include <fcntl.h>   

#define BUF_SIZE 1024


typedef struct {
    int size_values;
    int size_ops;  
    long values[BUF_SIZE][BUF_SIZE];
    unsigned char ops[BUF_SIZE]; 
} data_t; 

int main( int argc, char** argv ); 
int getElement( data_t* data, int ind_col, const char* row_seq );

int main( int argc, char** argv ) {

    const char* fname = "./inputs/day6.txt";

    FILE* fp = fopen(fname, "r"); 
    if ( fp == NULL ) {
        perror("File DNE."); 
        return 1; 
    }

    /* Buffer Creation */
    char* buf = malloc(BUF_SIZE); 
    memset( buf, 0, BUF_SIZE ); 

    /* Data Buffer Struct Creation */
    data_t input; 
    input.size_values = 0; 
    input.size_ops = 0; 

    /* Data Extraction */
    int ind_col = 0; 
    while ( fgets( buf, BUF_SIZE, fp) != NULL ) {

        char* token = strtok( buf, "\n" ); /* Removing the newline */
        int count = getElement( &input, ind_col, (const char*) token ); 

        if ( !input.size_ops ) input.size_ops = count; 
    }

    /* Buffer Clean Up */
    free( buf ); 
    fclose(fp); 

    /* -- Algorithmn Section -- */


    return 0; 
}

int getElement( data_t *data, int ind_col, const char* row_seq ) {

    int count = 0; 
    char* token = strtok( (char*) row_seq, " \t" );

    printf("YES\n");

    for ( ;token != NULL; count++ ) {

        printf("%ld,", atol(token) ); 
        token = strtok( NULL, " \t" );
    }
    printf("\n");

    return count; 
}
