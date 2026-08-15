#include <stdio.h>
#include <stdlib.h>
#include <string.h>        

// FUNCTION DECLARATIONS 

void showCarAvailability(int carCount);

int rentCar(int carNumber);

void returnCar(int carNumber);

int searchCar(char carNames[][30], char searchName[]);

void showAllCars(char carNames[][30]);

float calculateRentalFee(float carFee, int dayNumbers);

void showStatistics(int carStatus[]);            // car status = available = 0 / rented = 1


char carNames[10][30] = {                     // [10] = how many car?    [30] = how many characters does a car name have?
           
           "Toyota",
           "Renault",
           "Volkswagen",
           "BMW",
           "Mercedes",                     
           "Ford",
           "Honda",
           "Audi",
           "Hyundai",
           "Fiat"
};

float dayFee[10] = {

   500,
   450,
   550,
   900,
   1000,
   500,
   600,
   850,
   450,
   400
};


int carAvailable[10];            

 // we write the functions outside of main so that they can directly access the arrays

// MAIN

int main()
{

int i, choice;
int carCount=10;                 
int carNumber;
int rentalStatus;
int searchStatus;
char searchName[30];             //  We only store the car name here, not how many cars there are, so we won't do [10][30].
float fee;
int dayNumbers;

for(i=0;i<carCount;i++){
      carAvailable[i]=0;             // at first, we made all cars available
}

do{           

printf("------------MENU------------\n");

printf("1.Show Car Availability\n");
printf("2.Rent a Car\n");
printf("3.Return a Car\n");
printf("4.Search Car\n");
printf("5.Show All Cars\n");
printf("6.Calculate Rental Fee\n");
printf("7.Show Rental Statistics\n");
printf("8.Exit\n");

scanf("%d", &choice);

switch(choice){
    case 1:
     showCarAvailability(carCount);
    break;

    case 2:
      showAllCars(carNames);
      printf("Which car: ");                           
      scanf("%d", &carNumber);

      if(carNumber >= 1 && carNumber <= 10){
      rentalStatus = rentCar(carNumber-1);
      }else{
         printf("Invalid car number!\n");
      }
      break;

    case 3:
      showAllCars(carNames);
      printf("Which car: ");
      scanf("%d", &carNumber);

      if(carNumber >= 1 && carNumber <= 10){
      returnCar(carNumber-1);      // Arrays start from 0, so when we say 1. car, we actually mean the car at index 1-1=0.
      }else{
         printf("Invalid car number!\n");
      }
      break;

    case 4:
      printf("Car name: ");
      scanf("%s",searchName);         // We don't use the & because searchName is already a string and the string name itself acts as an address.
      
      searchStatus = searchCar(carNames, searchName);
      break;

    case 5:
     showAllCars(carNames);
     break;

    case 6:
     showAllCars(carNames);
     printf("Which car: ");
     scanf("%d", &carNumber);
     
   if(carNumber >= 1 && carNumber <= 10){
     printf("How many days: ");
     scanf("%d", &dayNumbers);
     
      if(dayNumbers > 0){
     fee = calculateRentalFee(dayFee[carNumber-1], dayNumbers);
     printf("Total rental fee: %.2f TL\n", fee);
      }else{
      printf("Invalid number of days!\n");
      }

   }else{
      printf("Invalid car number!\n");
   }
     break;
   
    case 7:
     showStatistics(carAvailable);
     break;
   }
}

while(choice!=8);              

}



// FUNCTION DEFINITIONS

void showCarAvailability(int carCount){

    int i;

    for(i=0;i<carCount;i++){       //  The function will check the availability status by visiting each car individually.

         if(carAvailable[i]==0){
            printf("Available  %s\n", carNames[i]);      
         }else{
            printf("Rented %s\n", carNames[i]);
         }

    }
}


int rentCar(int carNumber){

if(carAvailable[carNumber]==0){
   carAvailable[carNumber]=1;

    printf("Car rented successfully!\n");
    return 1;

 }else{
    printf("This car is already rented!\n");

    return 0;
 }
}


void returnCar(int carNumber){

   if(carAvailable[carNumber]==1){    

   carAvailable[carNumber]=0;                   
   printf("Car returned successfully!\n");      // Here, the car is considered rented and returned.
 }
 else{
   printf("This car is not rented\n");               
 }
}


int searchCar(char carNames[][30], char searchName[]){          //Purpose of searchCar(): to compare searchName with the 10 car names in carNames

   int i;
   int found = 0; 

   for(i=0;i<10;i++){       // number of cars = 10
    
      if(strcmp(carNames[i], searchName) == 0){        // If the strcmp() result is 0 → same string → car found
          printf("Car found: %s\n", carNames[i]);
          found = 1;
   }
}
     if(found == 0){
      printf("Car not found\n");
   }
   
 return found;
}


void showAllCars(char carNames[][30]){

   int i;

   for(i=0;i<10;i++){
      printf("%d. %s\n", i+1, carNames[i]);     //first we print a number, then we print a text, for example 1.BMW like this.
   }                                           // You cannot write %c because %c holds a single character, but you can write %s (string).
}                                      


float calculateRentalFee(float carFee, int dayNumbers){

   float totalFee;

   totalFee = carFee * dayNumbers;         

   return totalFee;
}

void showStatistics(int carStatus[]){

   int i;                      
   int availableCount=0;
   int rentedCount=0;

   for(i=0;i<10;i++){
      if(carStatus[i]==0){
         availableCount++;
      }else{
         rentedCount++;
      }
   }
   printf("Available cars: %d\n", availableCount);
   printf("Rented cars: %d\n", rentedCount);
}

