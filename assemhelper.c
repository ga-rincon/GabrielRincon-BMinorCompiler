#include "assemhelper.h"

#include <stdarg.h>
#include <stdbool.h>

char* name[7] = {"%rbx", "%r10", "%r11", "%r12", "%r13", "%r14", "%r15"};
bool inuse[7] = {false, false, false, false, false, false, false};
char* argreg[6] = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
int argcursor = 0;
int labelCounter = 0;
int dataCounter = 0;
char data_block[1024 * 1024];
char inst_block[1024 * 1024];

/* This function allocates a scratch register by marking it
inuse and returning its index.*/
int scratch_alloc() {
    for (int x = 0; x < 7; x++) {
        if (inuse[x] == false) {
            inuse[x] = true;
            return x;
        }
    }

    printf("Code generation error: out of registers\n");
    exit(1);
}

// This function frees a previously allocated scratch register.
void scratch_free(int r) {
    if (r < 0 || r > 6) {
        printf("Dev ineptitude, trying to free non-scrath register\n");
    }

    inuse[r] = false;
}

/* This function returns the name of a scratch register given
its index */
const char* scratch_name(int r) {
    if (r < 0 || r > 6) {
        printf("Dev ineptitude, trying to refer to a non-scrath register\n");
    }
    return name[r];
}

// This function creates a new unique label
int label_create() {
    labelCounter++;
    return labelCounter;
}

// This function generates a string representation of a label
const char* label_name(int label) {
    char* name = malloc(6);  // Surely we don't need more than 1000 labels
    sprintf(name, ".L%d", label);
    return name;
}

// This function creates a new unique label
int data_create() {
    dataCounter++;
    return dataCounter;
}

// This function generates a string representation of a label
const char* data_name(int data) {
    char* name = malloc(6);  // Surely we don't need more than 1000 labels
    sprintf(name, "D%d", data);
    return name;
}

void data_write(char* format, ...) {
    va_list args;
    va_start(args, format);
    // vsprintf(data_block + strlen(data_block), format, args);
    vsprintf(inst_block + strlen(inst_block), format, args);
    va_end(args);
}

void instruction_write(char* format, ...) {
    va_list args;
    va_start(args, format);
    vsprintf(inst_block + strlen(inst_block), format, args);
    va_end(args);
}

int arg_alloc() {
    if (argcursor > 5) {
        printf("Too many arguments\n");
        exit(1);
    }

    int temp = argcursor;
    argcursor++;
    return temp;
}

void arg_free() {
    argcursor = 0;
}

const char* arg_name(int r) {
    if (r < 0 || r > 5) {
        printf("Dev ineptitude, trying to refer to a non-scrath register\n");
    }
    return argreg[r];
}