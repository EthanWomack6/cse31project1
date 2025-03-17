#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declarations of the two functions you will implement
// Feel free to declare any helper functions or global variables
void printPuzzle(char** arr);
void changeToUpper(char* word, int i);
void searchPuzzle(char** arr, char* word);
void determinePaths(char** arr, char* word, int i, int j, int* count);
void checkSurrounding(char** arr, char* word, int i, int j, int* count);
void updateLocation(int** arr, int i, int j, int* count);
int bSize;
int count = 0;
int wordfound = 0;
int wordsize = 0;
int printcount = 0; //change to 1 when the print happens the first time, when its 1 it prints out the finished puzzle
int **locationArr;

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

    if (wordfound==0){
        for(int i = 0; i < bSize; i++) {
            for(int j = 0; j < bSize; j++) {
                printf("%c ", *(*(arr+i)+j));   //change to pointer notation  *(*(arr + i)+j)
            }
            printf("\n");
        }

        printf("\n");


    }
    else{
        printf("%d wordsize", wordsize);
        int found = 0;
        printf("%d count", count);
        printf("Printing the search path:\n");
        for(int i = 0; i < bSize; i++) {
            for(int j = 0; j < bSize; j++) {
                found = 0;
                for(int k = 0; k<wordsize+1; k++){
                    if(i == locationArr[k][0] && j == locationArr[k][1]){
                        printf("%d       ",locationArr[k][2]);
                        found = 1;

                    }
                    
                }
                if (found == 0){
                    printf("0       ");
                }


                
            }
            printf("\n");
        }



    }

    //for(int i = 0; i<wordsize)



    //if word is found, this prints
    //if (wordfound == 0) {
    //    printf("The word was not found in the puzzle.\n");
    //} else {
    //    printf("The word was found in the puzzle.\n");
    //}

    //for (int i = 0; i < bSize; i++) {
    //    for (int j = 0; j< bSize; i++){
    //        //if a found letter indice is at the current indice, print the number that the letter that letter is in the word
    //    }
    //}

    //some weird way to print each letter as a zero, but if the indice matches where the word is then print the number the indice is at
    

}

void searchPuzzle(char** arr, char* word) {
    // This function checks if arr contains the search word. If the 
    // word appears in arr, it will print out a message and the path 
    // as shown in the sample runs. If not found, it will print a 
    // different message as shown in the sample runs.
    // Your implementation here..

    wordsize+=strlen(word);

    locationArr = (int**)malloc((wordsize * sizeof(int*))+4); //saves location of word
    int i, j;
    for (i = 0; i < wordsize+1; i++) {
        *(locationArr+i) = (int*)malloc(3 * sizeof(int));
        for (j = 0; j < wordsize+1; j++) {
            *(*(locationArr+i)+j) = 0;
        }
    }
    //print the location array
    //for (int i = 0; i<wordsize+1; i++){
    //    for (int j = 0; j<3; j++){
    //        printf("%d", *(*(locationArr+i)+j));
    //    }
     //   printf("\n");
    //}
    
    
    printf("puzzle is being searched!:\n"); //test
    //changes first letter to uppercase
    changeToUpper(word, 0);
    //char *array = malloc(strlen(word) * sizeof(char));
    for (int i = 0; i < bSize; i++) {
        for (int j = 0; j < bSize; j++) {
            if (*(*(arr+i)+j) == *word && wordfound ==0) {  // fix to pointer notation
                updateLocation(locationArr, i, j, &count);
                for (int i = 0; i<wordsize; i++){
                    for (int j = 0; j<3; j++){
                        printf("%d", *(*(locationArr+i)+j));
                    }
                    printf("\n");
                }


                determinePaths(arr, word, i, j, &count); //comment/uncomment to test
                //checkSurrounding(arr, word, i, j, &count);
            }
        }
    }
    //starting at first indice, check if the first letter is in the indice
    if (wordfound == 0) {
        printf("The word was not found in the puzzle.\n");
    }
    
}



void updateLocation(int** arr, int i, int j, int* count){
                *(*(locationArr+*count)+0) = i;
                *(*(locationArr+*count)+1) = j;
                *(*(locationArr+*count)+2) = *count+1;

}


void checkSurrounding(char** arr, char* word, int i, int j, int* count) {
    //check if the next letter is within the surrounding indices
    //if it is, uptick count and recursively call (save indice of current letter)
    //if not, end and move to next letter

    //starting at first indice, check if the next letter is within the surrounding indice
    //               a   (b)   c 
    //               d    e    f
    //               g    t    i, on b, check if e is within the surrounding indices, then uptick a count variable
    updateLocation(locationArr, i, j, count);
    if (*count+1 < strlen(word)) {
        changeToUpper(word, *count+1);
    }


    if (*count == strlen(word)-1) {
        wordfound = 1;

        //printf("count is %d\n", *count);
        //printf("location of 'final' last letter is %d, %d\n", i, j);
        printf("Word Found!\n");
        int wordsize = 0;
        wordsize+=strlen(word);
        *(*(locationArr+wordsize)+0) = wordsize;
        printPuzzle(arr);
        return;
         
     }

     
     (*count)+=1;
     //printf("location of previous letter is %d, %d\n", i, j);
     //first row 
     //top left
    
     if(i-1 >= 0 && j-1 >= 0 && *(*(arr+i-1)+j-1)== *(word + *count)) {   // used to be word[*count]/ *(word + *count) for all if statements
        //printf("count is %d\n", *count);
        //printf("printed letter %c\n", *(*(arr+i-1)+j-1));
        //printf("location is %d, %d\n", i-1, j-1);
        
        checkSurrounding(arr, word, i-1, j-1, count);

    }
    //top center
    else if (j-1 >= 0 && *(*(arr+i)+j-1) == *(word + *count)) {
        
        //printf("count is %d\n", *count);
        //printf("printed letter %c\n", *(*(arr+i)+j));
        //printf("location is %d, %d\n", i, j-1);
        
        checkSurrounding(arr, word, i, j-1, count);
    }
    //top right
    else if (i+1 < bSize && j-1 >= 0 && *(*(arr+i+1)+j-1) == *(word + *count)) {
       
        //printf("count is %d\n", *count);
        //printf("printed letter %c\n", *(*(arr+i+1)+j-1));
        //printf("location is %d, %d\n", i+1, j-1);
        
        checkSurrounding(arr, word, i+1, j-1, count);
    }
    //second row
    //middle left
    else if (i-1 >= 0 && *(*(arr+i-1)+j) == *(word + *count)) {
        
        //printf("count is %d\n", *count);
        //printf("printed letter %c\n", *(*(arr+i-1)+j));
        //printf("location is %d, %d\n", i-1, j);
        
        checkSurrounding(arr, word, i-1, j, count);
    }
    //middle right
    else if (i+1 < bSize && *(*(arr+i+1)+j) == *(word + *count)) {
       
        //printf("count is %d\n", *count);
        //printf("printed letter %c\n", *(*(arr+i+1)+j));
        //printf("location is %d, %d\n", i+1, j);
        
        checkSurrounding(arr, word, i+1, j, count);
    }
    //third row
    //bottom left
    else if (i-1 >= 0 && *(*(arr+i-1)+j+1) == *(word + *count)) {
        
        //printf("count is %d\n", *count);
        //printf("printed letter %c\n", *(*(arr+i-1)+j+1));
        //printf("location is %d, %d\n", i-1, j+1);
        
        checkSurrounding(arr, word, i-1, j+1, count);
    }
    //bottom center
    else if (j+1 < bSize && *(*(arr+i)+j+1) == *(word + *count)) {
        
        //printf("count is %d\n", *count);
        //printf("printed letter %c\n", *(*(arr+i)+j+1));
        //printf("location is %d, %d\n", i, j+1);
        
        checkSurrounding(arr, word, i, j+1, count);
    }
    //bottom right
    else if (i+1 < bSize && j+1 < bSize && *(*(arr+i+1)+j+1) == *(word + *count)) {
        
        //printf("count is %d\n", *count);
        //printf("printed letter %c\n", *(*(arr+i+1)+j+1));
        //printf("location is %d, %d\n", i+1, j+1);
        
        checkSurrounding(arr, word, i+1, j+1, count);
    }

    else{
        (*count)--;
        
        return;
    }


    //*(*(arr + i) + j)  to check a matrix grid

    //need to check all indices surrounding it, 

    //              i-1, j-1   i, j-1    i+1,j-1

    //              i-1,j      i,j       i+1,j

    //              i-1,j+1    i, j+1    i+1,j+1  


    //if the next letter is within the surrounding indices, uptick count and recursively call
    //if not, end and move to next letter in main puzzle call

    //ie:       
    //      0 1 2 3 4      format of (r, c), ie: b is 0,2
    //
    //  0   W E B M O    W !2  B M O    
    //  1   I L H L L    I !3 !1 L L
    //  2   M L Z E L    M ?4  Z E L
    //  3   M Y E K O    M  Y  E K O
    //  4   A O A B A    A  O  A B A       maybe a way to check every single path one time
}

void changeToUpper(char* word, int i){   //for the love of god i need to change this to like the normal pointer arithmatic version of this :sob:

    while (*(word +i) != '\0'){
        if (*(word + i) >= 'a' && *(word + i) <= 'z'){      
            *(word + i) = *(word + i) - ('a' - 'A');
        }
    i++;
    } 
}

void determinePaths(char** arr, char* word, int i, int j, int* count){
        // if multiple paths are present, this will call and check each path
        //ie: given index i,j, check each adjacent index for the next letter, and call checkSurrounding for each path

        int originCount = *count;
        if (*count+1 < strlen(word)) {
            changeToUpper(word, *count+1);
        }

         //first row 
         //top left
         
         if(i-1 >= 0 && j-1 >= 0 && *(*(arr+i-1)+j-1) == *(word + (*count +1))) {   // *(word + (*count +1))
            
            int tempcount = originCount+1;
            updateLocation(locationArr, i, j, count);
            checkSurrounding(arr, word, i-1, j-1, &tempcount);
    
        }
        //top center
        
        if (j-1 >= 0 && *(*(arr+i)+j-1) == *(word + (*count +1))) {
            
            //printf("count is %d\n", *count);
            //printf("printed letter %c\n", *(*(arr+i)+j));
            
            int tempcount = originCount+1;
            updateLocation(locationArr, i, j, count);
            checkSurrounding(arr, word, i, j-1, &tempcount);
        }
        //top right
        
        if (i+1 < bSize && j-1 >= 0 && *(*(arr+i+1)+j-1) == *(word + (*count +1))) {
           
            //printf("count is %d\n", *count);
            //printf("printed letter %c\n", *(*(arr+i+1)+j-1));
            
            int tempcount = originCount+1;
            updateLocation(locationArr, i, j, count);
            checkSurrounding(arr, word, i+1, j-1, &tempcount);
        }
        //second row
        //middle left
       
        if (i-1 >= 0 && *(*(arr+i-1)+j) == *(word + (*count +1))) {
            
            //printf("count is %d\n", *count);
            //printf("printed letter %c\n", *(*(arr+i-1)+j));
            
            int tempcount = originCount+1;
            updateLocation(locationArr, i, j, count);
            checkSurrounding(arr, word, i-1, j, &tempcount);
        }
        //middle right
        
        if (i+1 < bSize && *(*(arr+i+1)+j) == *(word + (*count +1))) {
           
            //printf("count is %d\n", *count);
            //printf("printed letter %c\n", *(*(arr+i+1)+j));
            
            int tempcount = originCount+1;
            updateLocation(locationArr, i, j, count);
            checkSurrounding(arr, word, i+1, j, &tempcount);
        }
        //third row
        //bottom left
        
         if (j+1<bSize && i-1 >= 0 && *(*(arr+i-1)+j+1) == *(word + (*count +1))) {
            
            //printf("count is %d\n", *count);
            //printf("printed letter %c\n", *(*(arr+i-1)+j+1));
            
            int tempcount = originCount+1;
            updateLocation(locationArr, i, j, count);
            checkSurrounding(arr, word, i-1, j+1, &tempcount);
        }
        //bottom center
        
        if (j+1 < bSize && *(*(arr+i)+j+1) == *(word + (*count +1))) {
            
            //printf("count is %d\n", *count);
            //printf("printed letter %c\n", *(*(arr+i)+j+1));
            
            int tempcount = originCount+1;
            updateLocation(locationArr, i, j, count);
            checkSurrounding(arr, word, i, j+1, &tempcount);
        }
        //bottom right
        
        if (i+1 < bSize && j+1 < bSize && *(*(arr+i+1)+j+1) == *(word + (*count +1))) {
            
            //printf("count is %d\n", *count);
            //printf("printed letter %c\n", *(*(arr+i+1)+j+1));
            
            int tempcount = originCount+1;
            updateLocation(locationArr, i, j, count);
            checkSurrounding(arr, word, i+1, j+1, &tempcount);
        }
    
        else{
            
            return;
        }

}




//working on combining the numbers in path indices
void combinearrayindices(int** locationArr, int wordsize, int count){
    //if two indices are the same, turn them into a char/add them
    //1+1 = 12

    for(int i = 0; i < wordsize; i++) { //for each row in wordsize
        for(int j = 0; j < 1; j++) { //for each column space
            for(int k = 0; k<wordsize; k++){ //for each row in the full word
                if ( *(*(locationArr+i)+0)== locationArr[k][0] && *(*(locationArr+i)+1) == locationArr[k][1]          ){
                        int digit1 = locationArr[k][2];
                        int digit2 = locationArr[i][2];

                        char cdigit1 = digit1+'0';
                        char cdigit2 = digit2+'0';


                        
                }
                
            }
        }
    }


}