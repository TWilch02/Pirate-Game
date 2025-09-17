/* Terence Wilchcombe
This is a compilation of functions for the purpose of selecting a ship crew's
necessities
*/
//Included Libraries
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
//Constants for Arrays
#define STRLENGTH 30
#define NUMCREW 5
#define NUMSUPPLIES 4
//Constants for Distances (measured in miles)
#define CANARY 1261
#define GRENADA 3110
#define FINAL 500
#define DISTANCE 4871
//Function Signatures - do not change these
void setup(char crewnames[NUMCREW][STRLENGTH], int crewstatus[NUMCREW], int
supplies[NUMSUPPLIES], int *captaintype, int *funds, int *distanceperday);
int countcrew(int crewstatus[NUMCREW]);
void printstatus(char crewnames[NUMCREW][STRLENGTH], int crewstatus[NUMCREW]);
void getsupplies(char supplytypes[NUMSUPPLIES][STRLENGTH], int
supplies[NUMSUPPLIES], int *funds);
void dailyreport(char crewnames[NUMCREW][STRLENGTH], int crewstatus[NUMCREW], int
supplies[NUMSUPPLIES], int funds, int traveled);
void rest(int supplies[NUMSUPPLIES], char crewnames[NUMCREW][STRLENGTH], int
crewstatus[NUMCREW], int *days);
int fish();
int maximum(int a, int b);
int minimum(int a, int b);
void event(char crewnames[NUMCREW][STRLENGTH], int crewstatus[NUMCREW], int *days,
int supplies[NUMSUPPLIES]);
//Main function - This is the final version of main. Any changes you make while
//creating the functions should be removed prior to submission.
int main(void) {
 //crewnames and supplytypes are arrays of strings to store the names of the crew members
 //and the types of supplies that can be purchased and taken on the voyage
 char crewnames[NUMCREW][STRLENGTH];
 char supplytypes[NUMSUPPLIES][STRLENGTH] = {"Food", "Clothes", "Ship Parts",
"Shovels"};
 //stop indicates whether or not the user would like to stop at a port
 //crewstatus indicates the status of each crew member, corresponding to the order of names
 //supplies has a total for each type of supply, corresponding to the order of supplies
 char stop;
 int crewstatus[NUMCREW], supplies[NUMSUPPLIES];
 //the distanceperday and funds depends on the captaintype the user selects
 //day is the current day, traveled is the total miles traveled, i is a loop counter
 //and action stores the intended action of the user for the day
 int distanceperday, captaintype, funds, traveled=0, day=1;
 int i, action;
 //seed the pseudorandom number generator
 srand(time(0));
 //initialize each variable with information from the user
 setup(crewnames, crewstatus, supplies, &captaintype, &funds, &distanceperday);
 //begin the game by purchasing initial supplies
 printf("\nBefore leaving Port Marin, you should purchase some supplies.\n");
 getsupplies(supplytypes, supplies, &funds);
 //continue the voyage until the ship reaches the intended destination
 //if all crew members perish, the journey cannot continui
 while (traveled < DISTANCE && countcrew(crewstatus) > 0) {
 printf("\n\n--It is day #%d.--\n", day);
 //check to see if the ship has reached the next port
 if(traveled >= (GRENADA+CANARY) && traveled < (GRENADA + CANARY +
distanceperday) ) {
 printf("You have arrived at Grenada, at the edge of the Carribbean Sea.\n");
 printf("Would you like to make port? (Y/N)\n");
 scanf(" %c", &stop);
 if (stop == 'Y' || stop == 'y')
 getsupplies(supplytypes, supplies, &funds);
 traveled = (GRENADA+CANARY) + distanceperday;
 }
 else if (traveled >= CANARY && traveled < (CANARY + distanceperday) ) {
 printf("You have arrived at the Canary Islands.\n");
 printf("Would you like to make port? (Y/N)\n");
 scanf(" %c", &stop);
 if (stop == 'Y' || stop == 'y')
 getsupplies(supplytypes, supplies, &funds);
 traveled = CANARY + distanceperday;
 }
 //if between destinations: print the daily report and process the user's action for the day
 else {
 dailyreport(crewnames, crewstatus, supplies, funds, traveled);
 printf("\nWhat would you like to do?\n");
 printf("1 - Fish\n");
 printf("2 - Rest\n");
 printf("3 - Continue\n");
 scanf("%d", &action);
 if(action == 1) {
 supplies[0] += fish();
 }
 else if(action == 2) {
 day--;
 rest(supplies, crewnames, crewstatus, &day);
 }
 else {
 traveled += distanceperday;
 supplies[0] = maximum(supplies[0] - countcrew(crewstatus) * 2, 0);
 event(crewnames, crewstatus, &day, supplies);
 }
 }
 day++;
 }
 printf("\n\n");
 //The final printout changes based on which condition broke the while loop
 if (countcrew(crewstatus) == 0) {
 printf("Your crew has perished in the search for treasure. :(\n");
 printstatus(crewnames, crewstatus);
 }
 else {
 printf("Your crew has made it safely to the island.\n");
 printstatus(crewnames, crewstatus);
 if(supplies[3] >= countcrew(crewstatus))
 printf("You have enough shovels to dig up the treasure!\n");
 else
 printf("Unfortunately, you will not be able to dig up the treasure.\
n");
 }
 return 0;
}
//Pre-conditions: none
//Post-conditions: each input parameter should be assigned an initial value
void setup(char crewnames[NUMCREW][STRLENGTH], int crewstatus[NUMCREW], int
supplies[NUMSUPPLIES], int *captaintype, int *funds, int *distanceperday) {
 //Initializing crew's variables needed for the rest of the code
 int i;
 printf("You may now take your ship and crew from Port Marin, Spain to the hidden island in the Caribbean on the old pirate's map.\nHow will you travel?\n1. As a merchant \n2. As a privateer \n3. As a pirate\n");
 scanf("%d", &*captaintype);
 if (*captaintype == 1){
 *funds = 1000;
 *distanceperday = 80;
 }
 if (*captaintype == 2){
 *funds = 900;
 *distanceperday = 90;
 }
 if (*captaintype == 3){
 *funds = 800;
 *distanceperday = 100;
 }
 printf("Nice selection! You will begin your trip with %d gold pieces. \nYou will be sailing your Ship, with an average speed of %d miles per day.\nWhat is your name, Captain?\n", *funds, *distanceperday);
 scanf("%s", &crewnames[0]);
 printf("Who are the other members of your crew?\n");
 for (i=1; i<NUMCREW; i++){
 scanf("\n%s", &crewnames[i]);
 }
 for (i=0; i<NUMCREW; i++){
 crewstatus[i] = 2;
 }
 for (i=0; i<NUMSUPPLIES; i++){
 supplies[i] = 0;
 }
}
//Pre-conditions: crewstatus is an array of numerical indicators for the status of each crew member
// 0 - deceased, 1 - ill, 2 - healthy
//Post-conditions: returns the number of crew members that are alive
int countcrew(int crewstatus[NUMCREW]) {
 //function used to count the number of alive crew members.
 int count = 0;
 for (int i=0; i<NUMCREW; i++){
 if (crewstatus[i] != 0){
 count++;
 }
 }
 return count;
}
//Pre-conditions: crew names is an array of strings for the crew members
// crewstatus is an array of numerical indicators for the status of each crew member
// 0 - deceased, 1 - ill, 2 - healthy
//Post-conditions: none
void printstatus(char crewnames[NUMCREW][STRLENGTH], int crewstatus[NUMCREW]) {
 //function used to print out the status of all crew members at whatever point in the voyage they are in.
 char status[3][STRLENGTH] = {"Deceased", "Ill", "Healthy"};
 int i;
 for (i=0; i<NUMCREW; i++){
 printf("%s: %s\n", crewnames[i], status[crewstatus[i]]);
 }
}
//Pre-conditions: supplytypes in an array of strings and gives the name of each supply type
// supplies is an array of integers representing how many of each type the crew has
// funds represents how many gold pieces the crew has to spend
//Post-conditions: the user may choose to buy supplies: incrementing values in supplies and
// decrementing funds
void getsupplies(char supplytypes[NUMSUPPLIES][STRLENGTH], int
supplies[NUMSUPPLIES], int *funds) {
 int supplycosts[NUMSUPPLIES] = {1, 2, 20, 10};
 int select1, select2, spending = 0;
 //makes sure that the supplies function stays open until the player chooses to leave.
 while (select1 != 5){
 printf("You have %d gold pieces.\nAvailable Supples:\n1. Food - 1 gold pieces\n2. Clothes - 2 gold pieces\n3. Ship Parts - 20 gold pieces\n4. Shovels - 10 gold pieces\n5. Leave Store\n", *funds);
 scanf("%d", &select1);
 select1--;
 //exits the shop if 5 is selected.
 if (select1 == 4){
 break;
 }
 printf("What amount of %s do you want to purchase?\n",
supplytypes[select1]);
 scanf("%d", &select2);
 spending += (supplycosts[select1] * select2);
 if (*funds >= spending){
 *funds -= spending;
 supplies[select1] += select2;
 }
 else{
 printf("You do not have enough gold to buy this item\n");
 }
 spending = 0;
 }
}
//Pre-conditions: crew names is an array of strings for the crew members
// crewstatus is an array of numerical indicators for the status of each crew member
// 0 - deceased, 1 - ill, 2 - healthy
// supplies is an array of integers representing how many of each type the crew has
// funds represents how many gold pieces the crew has to spend
// traveled represents the total number of miles the ship has traveled from the beginning
//Post-conditions: none
void dailyreport(char crewnames[NUMCREW][STRLENGTH], int crewstatus[NUMCREW], int
supplies[NUMSUPPLIES], int funds, int traveled) {
 //function gives the daily report of the crew members.
 int nextd = 0;
 printf("You have traveled %d miles\n", traveled);
 printstatus(crewnames, crewstatus);
 printf("\nYou have %d gold pieces.\nYou have %d pounds of food.\n", funds,
supplies[0]);
 //makes sure that the distance is from the next destination and not the final
 if (traveled < CANARY){
 nextd = CANARY - traveled;
 }
 else if (traveled < GRENADA){
 nextd = GRENADA - traveled;
 }
 else if (traveled >= GRENADA){
 nextd = DISTANCE - traveled;
 }
 printf("You are %d miles from your next destination", nextd);
}
//Pre-conditions: a and b are both integers
//Post-conditions: the larger value will be returned
int maximum(int a, int b) {
 int maxvalue = 0;
 if (a >= b){
    maxvalue = a;
 }
 else{
    maxvalue = b;
 }
 return maxvalue;
}
//Pre-conditions: a and b are both integers
//Post-conditions: the smaller value will be returned
int minimum(int a, int b) {
 int minvalue = 0;
 if (a <= b){
 minvalue = a;
 }
 else{
 minvalue = b;
 }
 return minvalue;
}
//Pre-conditions: supplies is an array of integers representing how many of each type the crew has
// crew names is an array of strings for the crew members
// crewstatus is an array of numerical indicators for the status of each crew member
// 0 - deceased, 1 - ill, 2 - healthy
// days represents the current day
//Post-conditions: the user will select a number of days to rest for. update days to reflect this number
// there is a small chance an ill crew member will recover during rest days
void rest(int supplies[NUMSUPPLIES], char crewnames[NUMCREW][STRLENGTH], int
crewstatus[NUMCREW], int *days) {
 int restdays, num1, num2;
 srand(time(0));
 //asks user for amount of rest days.
 printf("\nHow many days would you like to rest?\n");
 scanf("%d", &restdays);
 *days += restdays;
 num1 = rand() % 2;
 num2 = rand() % 5;
 //heals one of the crew members if conditions are met.
 if (num1 == 1){
 if (crewstatus[num2] == 1){
 crewstatus[num2] = 2;
 printf("%s has recovered!", crewnames[num2]);
 }
 }
 supplies[0] -= restdays * countcrew(crewstatus);
}
//Pre-conditions: none
//Post-conditions: returns the number of pounds of fish gained by the ship
//What to do in this function: Generate a pseudorandom value between 0 and 3, inclusive.
// Multiply this number by 50 and tell the user how many fish were caught. Return
// this value.
int fish() {
 int i;
 srand(time(0));
 i = rand() % 4;
 i *= 50;
 printf("\nYour crew lowers the net and pulls up %d pounds of fish!\n", i);
 return i;
}
//Pre-conditions: crew names is an array of strings for the crew members
// crewstatus is an array of numerical indicators for the status of each crew member
// 0 - deceased, 1 - ill, 2 - healthy
// days represents the current day
// supplies is an array of integers representing how many of each type the crew has
//Post-conditions: the status of a crew member or supplies may be affected by a random event,
// some events cause the ship to be delayed a certain number of days
void event(char crewnames[NUMCREW][STRLENGTH], int crewstatus[NUMCREW], int *days,
int supplies[NUMSUPPLIES]) {
 int i,j;
 srand(time(0));
 i = rand() % 10;
 //checks for if the crew has food left. if not, the conditions get harsher.
 if (supplies[0] <= 0){
 if (i <= 7){
 i+=2;
 }
 if (i == 8){
 i++;
 }
 }
 //gives conditions for random selection 3 - 9 ( 0, 1, 2 omitted since they don't have any effect ).
 if (i == 3){
 j = rand() % 4 + 1;
 printf("\nAnother pirate ship pulls alongside and attacks! \nYou fend them off and take %d extra ship parts. \nYou spend the day recovering.\n", j);
 supplies[2] += j;
 *days++;
 supplies[0] -= 2 * countcrew(crewstatus);
 }
 if (i == 4){
 j = rand() % 50 + 5;
 printf("\nAnother pirate ship pulls alongside and attacks! \nYou fend them off and take %d pounds of their food. \nYou spend the day recovering.\n", j);
 supplies[0] += j;
 *days++;
 supplies[0] -= 2 * countcrew(crewstatus);
 }
 if (i == 5){
 j = rand() % 50 + 5;
 printf("\nAnother pirate ship pulls alongside and attacks! \nThey took %d pounds of food and you spend the day recovering.\n", j);
 supplies[0] -= j;
 *days++;
 supplies[0] -= 2 * countcrew(crewstatus);
 }
 if (i == 6){
 printf("\nFog surrounds your ship. Drop anchor for one day.\n");
 *days++;
 supplies[0] -= 2 * countcrew(crewstatus);
 }
 if (i == 7){
 printf("\nAn ocean storm batters your ship. Drop anchor for two days.\n");
 *days+=2;
 supplies[0] -= 4 * countcrew(crewstatus);
 }
 if (i == 8){
 if (supplies[2] > 0){
 printf("\nA part of your ship has broken! \nYou replace the broken part. It takes one day.\n");
 supplies[2]--;
 *days++;
 supplies[0] -= 2 * countcrew(crewstatus);
 }
 else{
 printf("\nA part of your ship has broken!\nYou have no replacement parts. It takes three days to repair.\n");
 *days+=3;
 supplies[0] -= 6 * countcrew(crewstatus);
 }
 }
 if (i == 9){
 j = rand() % 5;
 if (crewstatus[j] == 2){
 crewstatus[j] = 1;
 printf("\n%s has fallen ill.\n", crewnames[j]);
 }
 else if (crewstatus[j] == 1){
 crewstatus[j] = 0;
 printf("%\n%s has died.\n", crewnames[j]);
 }
 supplies[0] -= 2 * countcrew(crewstatus);
 }
}