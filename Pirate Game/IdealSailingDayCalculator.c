/* Terence Wilchcombe
This program finds the ideal month for a sailor to sail out into sea based off
previously logged temperatures.
*/
#include <stdio.h>
#include <stdlib.h>
int main(void){
 // declare your variables
 int tcount, ccount, i, j;
 int best = 1;
 float cold, hot, percent, current, besttest;
 char name[80];
 //get the name of the text file you want to open
 printf("Please enter the name of the weather data file:\n");
 scanf("%s", name);
 //open file
 FILE* ifp = fopen(name, "r");
 //get the coldest and hottest temperatures the crew can sail in
 printf("Tell me about your crew's preferred temperature for sailing: \nWhat is the coldest temperature they can sail in?\n");
 scanf("%f", &cold);
 printf("What is the hottest temperature they can sail in?\n");
 scanf("%f", &hot);
 //initiate loop through each month and get the amount of days in each month
 for (i=1; i<=12; i++){
 ccount = 0;
 fscanf(ifp, "d%", &tcount);
 //initiate loop through each day and compare the current temperature for the day to the upper limit
 for (j=1; j<=tcount; j++){
 fscanf(ifp, "%d", &current);
 if(current>=cold && current<=hot){
 ccount++;
 }
 }
 //calculate the percent of days in range & determine the best month to sail
 percent = ((float)(ccount*100)/tcount);
 if(percent > besttest){
 best = i;
 besttest = percent;
 }
 //print the percent of days in range for the current month
 printf("Month %d: %.1f percent of days in range.\n", i, percent );
 }
 //print the best month to leave in
 printf("You should leave for the Caribbean in Month %d", best);
 //close file
 fclose(ifp);
 return(0);
}