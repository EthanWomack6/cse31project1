#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declarations of the two functions you will implement
// Feel free to declare any helper functions or global variables
void printPuzzle(char** arr);
void searchPuzzle(char** arr, char* word);
void checkSurrounding(char** arr, char* word, int i, int j, int count);
int bSize;
int wordfound = 0;
int count = 0;

// Main function, DO NOT MODIFY 	
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <puzzle file name>\n", argv[0]);
        return 2;
    }
    int i, j;
    FILE *fptr;

    // Open file for reading puzzle
    fptr = fopen(argv[1], "r");
    if (fptr == NULL) {
        printf("Cannot Open Puzzle File!\n");
        return 0;
    }

    // Read the size of the puzzle block
    fscanf(fptr, "%d\n", &bSize);
    
    // Allocate space for the puzzle block and the word to be searched
    char **block = (char**)malloc(bSize * sizeof(char*));
    char *word = (char*)malloc(20 * sizeof(char));

    // Read puzzle block into 2D arrays
    for(i = 0; i < bSize; i++) {
        *(block + i) = (char*)malloc(bSize * sizeof(char));
        for (j = 0; j < bSize - 1; ++j) {
            fscanf(fptr, "%c ", *(block + i) + j);            
        }
        fscanf(fptr, "%c \n", *(block + i) + j);
    }
    fclose(fptr);

    printf("Enter the word to search: ");
    scanf("%s", word);
    
    // Print out original puzzle grid
    printf("\nPrinting puzzle before search:\n");
    printPuzzle(block);
    
    // Call searchPuzzle to the word in the puzzle
    searchPuzzle(block, word);
    
    return 0;
}

void printPuzzle(char** arr) {
	// This function will print out the complete puzzle grid (arr). 
    // It must produce the output in the SAME format as the samples 
    // in the instructions.
    // Your implementation here...


    for(int i = 0; i < bSize; i++) {
        for(int j = 0; j < bSize; j++) {
            printf("%c ", arr[i][j]);   //change to pointer notation 
        }
        printf("\n");
    }

    if (wordfound == 0) {
        printf("The word was not found in the puzzle.\n");
    } else {
        printf("The word was found in the puzzle.\n");
    }

    for (int i = 0; i < bSize; i++) {
        for (int j = 0; j< bSize; i++){
            //if a found letter indice is at the current indice, print the number that the letter that letter is in the word
        }
    }

    //some weird way to print each letter as a zero, but if the indice matches where the word is then print the number the indice is at
    

}

void searchPuzzle(char** arr, char* word) {
    // This function checks if arr contains the search word. If the 
    // word appears in arr, it will print out a message and the path 
    // as shown in the sample runs. If not found, it will print a 
    // different message as shown in the sample runs.
    // Your implementation here...

    for (int i = 0; i < bSize; i++) {
        for (int j = 0; j < bSize; j++) {
            if (arr[i][j] == word[0]) {  // fix to pointer notation
                checkSurrounding(arr, word, i, j, count);
            }
        }
    }
    //starting at first indice, check if the first letter is in the indice

}


void checkSurrounding(char** arr, char* word, int i, int j, int count) {
    //check if the next letter is within the surrounding indices
    //if it is, uptick count and recursively call (save indice of current letter)
    //if not, end and move to next letter

    //starting at first indice, check if the next letter is within the surrounding indice
    //               a   (b)   c 
    //               d    e    f
    //               g    t    i, on b, check if e is within the surrounding indices, then uptick a count variable


    

    if (count == strlen(word)) {
        wordfound = 1;
        return;
    }

     //first row
     if(*(*(arr+i)+j)== word[count]) {   
        count+=1;
        checkSurrounding(arr, word, i-1, j-1, count);

    }
    else if (*(*(arr+i)+j) == word[count]) {
        count+=1;
        checkSurrounding(arr, word, i, j-1, count);
    }
    else if (*(*(arr+i)+j) == word[count]) {
        count+=1;  
        checkSurrounding(arr, word, i+1, j-1, count);
    }
    //second row
    else if (*(*(arr+i)+j) == word[count]) {
        count+=1;
        checkSurrounding(arr, word, i-1, j, count);
    }
    else if (*(*(arr+i)+j) == word[count]) {
        count+=1;
        checkSurrounding(arr, word, i+1, j, count);
    }
    //third row
    else if (*(*(arr+i)+j) == word[count]) {
        count+=1;
        checkSurrounding(arr, word, i, j+1, count);
    }
    else if (*(*(arr+i)+j) == word[count]) {
        count+=1;
        checkSurrounding(arr, word, i+1, j+1, count);
    }
    else if (*(*(arr+i)+j) == word[count]) {
        count+=1;
        checkSurrounding(arr, word, i+1, j+1, count);
    }



    //*(*(arr + i) + j)  to check a matrix grid

    //need to check all indices surrounding it, 

    //              i-1, j-1   i, j-1    i+1,j-1

    //              i-1,j      i,j       i+1,j

    //              i-1,j+1    i, j+1    i+1,j+1  

    //if the next letter is within the surrounding indices, uptick count and recursively call
    //if not, end and move to next letter in main puzzle call



}