#ifndef VEEDB_H
#define VEEDB_H
#define VEEDB_MAX_STRING 100
#include<math.h>
#include<string.h>
#include<stdlib.h>
/**
* The struct represents the raw vector type. 
*/
typedef struct {
    float* buffer;
    int length;
    char tag[VEEDB_MAX_STRING];
} veedb_vector;

/**
    Function to initialize a raw veedb vector.
    Returns NULL if memory allocation fails or if length is invalid.
*/
veedb_vector* init_veedb_vector(int length, char tag[VEEDB_MAX_STRING]) {
    veedb_vector* vector = (veedb_vector*) malloc(sizeof(veedb_vector));
    if(vector == NULL || length < 1) {
        return NULL;
    }
    vector->length = length;
    strcpy(vector->tag, tag);
    for(int iterator = 0; iterator < vector->length; iterator++)
        vector->buffer[iterator] = 0.0f;
    return vector;
}

/**
 * Function which calculates and returns the magnitude of a veedb vector.
 * returns negative 1 as magnitude when pointer is NULL
 */
float magnitude(veedb_vector* vector) {
    if(vector == NULL) return -1.0f;
    if(vector->buffer == NULL) return -1.0f;
    float sum_of_squares = 0.0f;
    for(int iterator = 0; iterator < vector->length; iterator++)
        sum_of_squares += pow(vector->buffer[iterator], 2.0f);
    return sqrt(sum_of_squares);
}
#endif