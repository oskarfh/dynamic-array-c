// -------- Includes --------


#include "dynamic-array.h"

#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>



// -------- Functions Bitmap --------


uint32_t* getBitmapChunk(struct dynamicArray* da, size_t itemIndex) {


    if(da == NULL) {
        return NULL;
    }

    if(itemIndex >= da -> maxNumberOfItems) {
        return NULL;
    }

    uint32_t* bitmapPointer = da -> bitmapOfActiveItems;

    size_t bitmapChunk = itemIndex / 32;

    uint32_t* bitmapChunkPointer = bitmapPointer + bitmapChunk;

    return bitmapChunkPointer;

}


uint32_t getBitmapMask(size_t itemIndex) {

    size_t localPositionInChunk = itemIndex % 32;

    uint32_t bitmapMask = 1U << localPositionInChunk;

    return bitmapMask;

}


int bitmapEnableItem(struct dynamicArray* da, size_t itemIndex) {

    if(da == NULL) {
        return 0;
    }

    if(itemIndex >= da -> maxNumberOfItems) {
        return 0;
    }

    uint32_t* bitmapChunkPointer = getBitmapChunk(da, itemIndex);
    uint32_t maskForBitmap = getBitmapMask(itemIndex);

    *bitmapChunkPointer |= maskForBitmap;

}


int bitmapDisableItem(struct dynamicArray* da, size_t itemIndex) {

    if(da == NULL) {
        return 0;
    }

    if(itemIndex >= da -> maxNumberOfItems) {
        return 0;
    }

    uint32_t* bitmapChunkPointer = getBitmapChunk(da, itemIndex);
    uint32_t maskForBitmap = getBitmapMask(itemIndex);

    *bitmapChunkPointer &= (~maskForBitmap);

}


bool bitmapCheckItem(struct dynamicArray* da, size_t itemIndex) {

    uint32_t* bitmapChunkPointer = getBitmapChunk(da, itemIndex);
    uint32_t maskForBitmap = getBitmapMask(itemIndex);

    uint32_t result = (*bitmapChunkPointer) & maskForBitmap;

    if(result > 0) {
        return true;
    } else {
        return false;
    }

}



// -------- Functions Helper daReshuffle --------


int getNextFreePosition(struct dynamicArray* da, size_t startIndex) {

    if(da == NULL) {
        return -1;
    }

    size_t index = startIndex;

    while(!bitmapCheckItem(da, index)) {

        if(index > da -> maxNumberOfItems) {
            return -1;
        }

        index++;
    }

    return index;

    
}


int getNextFreeIndex(struct dynamicArray* da, size_t startIndex) {

    if(da == NULL) {
        return -1;
    }

    size_t index = startIndex;

    while(bitmapCheckItem(da, index)) {

        if(index > da -> maxNumberOfItems) {
            return -1;
        }

        index++;
    }

    return index;


}

int daShuffleItem(struct dynamicArray* da, size_t itemToShuffle, size_t newIndex) {




    if(da == NULL || da -> items == NULL || da -> bitmapOfActiveItems == NULL) {
        return 0;
    }

    if(itemToShuffle == newIndex){
        return 1;
    }


    char* destinationPointer = da -> items + (newIndex * (da -> sizeOfItem));
    char* itemToShufflePointer = da -> items + (itemToShuffle * (da -> sizeOfItem));

    memcpy(destinationPointer, itemToShufflePointer, da -> sizeOfItem);


    bitmapEnableItem(da, newIndex);
    bitmapDisableItem(da, itemToShuffle);



    return 1;

}




// -------- Functions Size Management --------


int daExpand(struct dynamicArray* da) {

    if(da == NULL) {
        return 0;
    }

    size_t expansionFactor = 2;

    da -> items = realloc(da -> items, (da -> maxNumberOfItems * 2));

    if(da -> items == NULL) {
        return 0;
    } else {
        return 1;
    }

}


int daShrink(struct dynamicArray* da) {

    if(da == NULL) {
        return 0;
    }

    da -> maxNumberOfItems = (da -> maxNumberOfItems / 2);

    da -> items = realloc(da -> items, da -> maxNumberOfItems);

}


int daReshuffle(struct dynamicArray* da) {

    if(da == NULL) {
        return 0;
    }

    size_t nextItemToShuffle = 0;
    size_t nextFreeIndex = 0;

    size_t shuffledItemsCount = 0;

    while(shuffledItemsCount <= da -> ammountOfActiveItems) {

        nextItemToShuffle = getNextFreePosition
    (da, nextItemToShuffle);
        nextFreeIndex = getNextFreeIndex(da, nextFreeIndex); 

        if(nextItemToShuffle == -1 || nextFreeIndex == -1) {
            return 0;
        }

        if(nextItemToShuffle > nextFreeIndex){

            daShuffleItem(da, nextItemToShuffle, nextFreeIndex);

        }

        nextItemToShuffle++;
        nextFreeIndex++;
        shuffledItemsCount++;
        da -> ammountOfThombstones--;

    }

    return 1;

}


void daValidateSize(struct dynamicArray* da) {

    if(da -> ammountOfThombstones >= (da -> maxNumberOfItems / 2)) {

        daReshuffle(da);

    }

    if((da -> ammountOfActiveItems) >= (da -> maxNumberOfItems)) {
    
        daExpand(da);
    
    } else if(da -> ammountOfActiveItems < ((da -> maxNumberOfItems) / 2)) {
        
        daShrink(da);

    }
    
}




// -------- Functions Public --------


int daAppendItem(struct dynamicArray* da, void* item) {

    daValidateSize(da);

    size_t nextAvailablePos = (da -> ammountOfActiveItems) * (da -> sizeOfItem); 

    char* itemDestinationPtr = (da -> items) + nextAvailablePos;

    memcpy(itemDestinationPtr, item, da -> sizeOfItem);

}


int daRemoveItem(struct dynamicArray* da, size_t index) {

    if(index >= 0 && index <= da -> ammountOfActiveItems) {

        bitmapDisableItem(da, index);
        daValidateSize(da);
        return 1;

    } else { 
        return 0;
    }

}


int daInitialize(struct dynamicArray* da, size_t maxNumberOfItems, size_t sizeOfItem) {


    da -> maxNumberOfItems = maxNumberOfItems;
    da -> sizeOfItem = sizeOfItem;
    da -> ammountOfActiveItems = 0;
    da -> ammountOfThombstones = 0;

    size_t bitmapSize = 1 + (maxNumberOfItems % 32);

    uint32_t* bitmapLocationHeap = calloc(bitmapSize, sizeof(uint32_t));

    char* itemsLocationHeap = calloc(maxNumberOfItems, sizeof(sizeOfItem));

    if(itemsLocationHeap != NULL && bitmapLocationHeap != NULL) {

        da -> bitmapOfActiveItems = bitmapLocationHeap;
        da -> items = itemsLocationHeap;
        return 1;

    } else {
        
        printf("\nMemory allocation for dynamic array failed!");
        return 0;

    } 

}


int daDissolve(struct dynamicArray* da) {

    if(da == NULL){
        return 0;
    }

    if((da -> items) == NULL && (da -> bitmapOfActiveItems) == NULL){

        printf("ERROR: da_subpointer does not exist.");
        return 0;

    }

    free(da -> items);
    free(da -> bitmapOfActiveItems);

    da -> items = NULL;
    da -> bitmapOfActiveItems = NULL;
    printf("da has successfully been dissolved.");
    return 1;

}




// For debug 

void main() {

    printf("Hello world!");

    struct dynamicArray test_array_int32;
    daInitialize(&test_array_int32, 10, 4);

    int newItem;

    for(int i; i < 10; i++) {

        newItem = 2*i;

        daAppendItem(&test_array_int32, &newItem);

    }

}