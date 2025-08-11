#ifndef VEEDB_H
#define VEEDB_H
#define VEEDB_MAX_STRING 100
#include<math.h>
#include<string.h>
#include<stdlib.h>
/**
* The struct represents the raw vector type used in veedb.
*/
typedef struct {
    float* buffer;
    int length;
    char tag[VEEDB_MAX_STRING];
} veedb_vector;

/**
 * Function to initialize a raw veedb vector.
 * Returns NULL if memory allocation fails or if length is invalid.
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

/**
 * Function which returns the cosine similarity of 2 vectors
 * Returns invalid score (-2.0f) if either of the vectors are null vectors, if either of the pointers are null, if either of the data buffers are null, or the argument vectors are of unequal length.
 */
float cosine_similarity(veedb_vector* v1, veedb_vector* v2) {
    if(v1 == NULL || v2 == NULL || v1->buffer == NULL || v2->buffer == NULL || v1->length != v2->length) return -2.0f;
    float m1 = magnitude(v1), m2 = magnitude(v2);
    if(m1 == 0 || m2 == 0) return -2.0f; //to prevent division by 0
    float component_product_sum = 0.0f;
    int length = v1->length; //lengths are same
    for(int iterator = 0; iterator < length; iterator++)
        component_product_sum += v1->buffer[iterator] * v2->buffer[iterator];
    float cosine_similarity_score = component_product_sum / (magnitude(v1) * magnitude(v2));
    return cosine_similarity_score;
}
#endif