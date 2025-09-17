/* Terence Wilchcombe.
This program creates an interface for a pirate to buy their new gear, returning the
prices and amount purchased
*/
//Included Libraries
#include <stdio.h>
//Main Function
int main(void){
//Variable Declaration
 int used = 5 ;
 int newp = 15 ;
 int total ;
 int newcount = 0;
 int usedcount = 0;
 int totalcount ;
 int selection ;
 int xused ;
 int xnew ;
 float price ;
 float average ;
//While loop controlled by a boolean so that everything can continue looping until "quit" is selected.
 while ( selection != 3 ){
 printf("What would you like to do? \n 1. Buy New Gear. \n 2. Buy Used Gear \n 3. Quit. \n");
 scanf( "%d" , &selection );
 //loop for if 1 is selected, calculating the price addition of the new gear purchased
 if (selection == 1){
 printf("How many pieces of new gear would you like to buy?\n");
 scanf( "%d" , &xnew );
 newcount = newcount + xnew ;
 price = price + ( newp * xnew );
 }
 //loop for if 2 is selected, calculating the price addition of the used gear purchased.
 if (selection == 2){
 printf("How many pieces of used gear would you like to buy?\n");
 scanf( "%d" , &xused );
 usedcount = usedcount + xused ;
 price = price + ( used * xused );
 }
 //loop for if 3 is selected. this breaks the loop so the output can be presented.
 /*if (selection == 3){
 x = true ;
 }*/
 if (selection < 0 || selection > 3){
 printf("Sorry, %d is not a valid choice \n" , selection );
 }
 }
//Output. While loop for when 3 is selected and the loop is broken.
 if ( selection == 3 ){
 totalcount = newcount + usedcount ;
 average = price / totalcount ;
 if (totalcount == 0){
 average = 0 ;
 }
 printf(" Your total cost is %d gold pieces. \n You obtained %d pieces of new gear and %d pieces of old gear. \n The cost per piece of gear is %.2f pieces of gold" , price , newcount , usedcount , average);
 }
 return (0);
}