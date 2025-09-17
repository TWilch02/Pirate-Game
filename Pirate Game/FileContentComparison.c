/* Terence Wilchcombe
* This program reads inputed numbers and compares them to a file's contents.
*/
#include <stdio.h>
#include <stdlib.h>
int main(){
 //declare variables
 FILE *ifp;
 int i, j, cv, found, done=0, correct=0;
 int goal[7];
 int keys[7];
 char fname[20];
 //ask for and read input file
 printf("What is the name of the file?\n");
 scanf("%s", fname);
 ifp = fopen(fname, "r");
 //record all file contents into an array
 for (i=0; i<7; i++){
 fscanf( ifp, "%d", &cv);
 goal[i] = cv;
 }
 printf("To get to me treasure you'll have to figure out which of me 100 keys are used in the 7 locks of me treasure chest\n");
 //while loop so the main function repeats until all keys are correct
 while (done == 0){
 //get the keys that the player wants to input
 printf("What is the first key ye will use?\n");
 for (i=0; i<7; i++){
 scanf("%d", &cv);
 keys[i] = cv;
 printf("Next key?\n");
 }
 //check if the key values are correct and in the right place
 for (i=0; i<7; i++){
 for (j=0; j<7; j++){
 if (keys[i] == goal[j]){
 found++;
 if (i == j){
 correct++;
 }
 }
 }
 }
 //output if there are no correct keys
 if (found == 0){
 printf("Hah! None of those keys will work!\n");
 found = 0;
 correct = 0;
 }
 //output if all keys are correct or some are correct
 if (found > 0) {
     if (correct == 7){
         printf("Arr! You've opened me treasure chest and found.. . A map! To the rest of me treasure on Treasure Island. Hahaha!\n");
         done = 1;
 }
    else{
         printf(" %d of those keys are correct, matey! But are they in the right order?\n", found);
         found = 0;
         correct =0;
        }
     }
 }
 fclose(ifp);
 return(0);
}