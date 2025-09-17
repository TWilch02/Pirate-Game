/* Terence Wilchcombe
*This program calculates the average rowing time per day over a set amount of days
*/
#include <stdio.h>
int main(void){
 // declare the input and output variables that will be used
 int days;
 int trips;
 int i;
 int j;
 float time;
 float average;
 // ask for the amount of days that will be observed for the program
 printf("How many days will you observe the landing crew? \n");
 scanf("%d", &days);
 // loop between days & find out how many trips to account for
 for (i=1; i<days + 1; i++){
 printf("How many trips were completed in day %d \n", i);
 scanf("%d", &trips);
 // loop between trips and find out how long each trip was
 for (j=1; j<trips + 1; j++){
 printf("How long was trip %d \n", j);
 scanf("%f", &time);
 average = average + time;
 }
 //calculate and output average per day
 average = average / trips;
 printf("Day %d: The average time was %.3f \n", i, average);
 average = 0;
 }
 return (0);
}