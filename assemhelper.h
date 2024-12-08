#ifndef SCRATCH_H
#define SCRATCH_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* This function allocates a scratch register by marking it
inuse and returning its index.*/
int scratch_alloc();

// This function frees a previously allocated scratch register.
void scratch_free(int );

/* This function returns the name of a scratch register given
its index */
const char *scratch_name(int );

// This function creates a new unique label
int label_create();

// This function generates a string representation of a label
const char *label_name(int);

int data_create();
const char *data_name(int);

void data_write(char * format, ...);
void instruction_write(char * format, ...);

int arg_alloc();
void arg_free();
const char *arg_name(int );

#endif
