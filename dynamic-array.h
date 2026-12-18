#ifndef DYNAMICARRAY_C
#define DYNAMICARRAY_C


// -------- Includes --------


#include <stddef.h>
#include <stdint.h>




// -------- Struct Declarations --------


struct dynamicArray {

    size_t maxNumberOfItems;
    size_t sizeOfItem;
    size_t ammountOfActiveItems;
    size_t ammountOfThombstones;
    uint32_t* bitmapOfActiveItems;
    char* items;

};




// -------- Function Declarations --------


int daInitialize(struct dynamicArray* da, size_t numberOfItems, size_t sizeOfItem);
int daDissolve(struct dynamicArray* da);

int daGetItem(struct dynamicArray* da, size_t index, void* destination);
int daGetArray(struct dynamicArray* da, void* destination);

int daAppendItem(struct dynamicArray* da, void* item);
int daRemoveItem(struct dynamicArray* da, size_t index);


#endif