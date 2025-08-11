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
 * 
 */
float magnitude(veedb_vector* vector) {
    if(vector == NULL) return -1.0f;
}
#endif