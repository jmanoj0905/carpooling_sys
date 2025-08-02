#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *dataPtr;
FILE *paymentPtr;
FILE *reqPtr;
FILE *ownerCSV;
FILE *SortedOwnerCSV;

void openFile(){
    dataPtr = fopen("Data\\data.txt", "w");
    paymentPtr = fopen("Data\\paymentdata.txt", "a");
    reqPtr = fopen("Data\\TripRequests.txt", "w");
    ownerCSV = fopen("Data\\ownerData.csv", "a");
    SortedOwnerCSV = fopen("Data\\SortedOwnerData.csv", "w");
    fprintf(SortedOwnerCSV, "Name,Vehicle Type\n");

    if(dataPtr == NULL || paymentPtr == NULL || reqPtr == NULL || ownerCSV == NULL || SortedOwnerCSV == NULL){
        printf("Error opening files.\n");
        exit(1);
    }
}

void closeFile(){
    fclose(dataPtr);
    fclose(paymentPtr);
    fclose(reqPtr);
    fclose(ownerCSV);
    fclose(SortedOwnerCSV);
}

void SortOwner(){
    FILE* ownerCSV = fopen("Data\\ownerData.csv", "r");
    FILE* SortedOwnerCSV = fopen("Data\\SortedOwnerData.csv", "w");

    if(ownerCSV == NULL || SortedOwnerCSV == NULL){
        printf("Error opening files.\n");
        exit(1);
    }

    char line[1000];
    char* luxuryVehicles[100];
    char* regularVehicles[100];
    int luxuryCount = 0, regularCount = 0;

    //fgets(line, sizeof(line), ownerCSV);
    while(fgets(line, sizeof(line), ownerCSV) != NULL){
        char* entry = strdup(line);

        char* token = strtok(line, ",");
        token = strtok(NULL, ",");
        token = strtok(NULL, ",");
        char* VehicleType = strtok(NULL, "\n");

        if(VehicleType != NULL && strcmp(VehicleType, "Luxury") == 0){
            luxuryVehicles[luxuryCount++] = entry;
        } else if(VehicleType != NULL){
            regularVehicles[regularCount++] = entry;
        }
    }

    for(int i = 0; i < luxuryCount; i++){
        fprintf(SortedOwnerCSV, "%s", luxuryVehicles[i]);
        free(luxuryVehicles[i]);
    }

    for(int i = 0; i < regularCount; i++){
        fprintf(SortedOwnerCSV, "%s", regularVehicles[i]);
        free(regularVehicles[i]);
    }

    fclose(ownerCSV);
    fclose(SortedOwnerCSV);
}

void RecordRequestedTrips(int startLoc, int stopLoc, int hour, int min, int carType){
    printf("\n\n\nRECORDING REQUESTED TRIP\n\n\n");

    FILE *reqPtr = fopen("Data\\TripRequests.txt", "a");
    if(reqPtr == NULL){
        printf("Error opening trip requests file.\n");
        exit(1);
    }

    switch(startLoc){
        case 1:
            fprintf(reqPtr, "Pickup Location: Whitefield\n");
            break;
        case 2:
            fprintf(reqPtr, "Pickup Location: HSR Layout\n");
            break;
        case 3:
            fprintf(reqPtr, "Pickup Location: KRPuram\n");
            break;
        case 4:
            fprintf(reqPtr, "Pickup Location: Kannakpura road\n");
            break;
        default:
            fprintf(reqPtr, "Invalid Pickup Location\n");
            break;
    }

    switch(stopLoc){
        case 1:
            fprintf(reqPtr, "Drop Location: Whitefield\n");
            break;
        case 2:
            fprintf(reqPtr, "Drop Location: HSR Layout\n");
            break;
        case 3:
            fprintf(reqPtr, "Drop Location: KRPuram\n");
            break;
        case 4:
            fprintf(reqPtr, "Drop Location: Kannakpura road\n");
            break;
        default:
            fprintf(reqPtr, "Invalid Drop Location\n");
            break;
    }

    fprintf(reqPtr, "Time: %d:%d\n", hour, min);

    if(carType == 1)
        fprintf(reqPtr, "CarType: Luxury\n");
    else if(carType == 2)
        fprintf(reqPtr, "CarType: Regular\n");
    else
        fprintf(reqPtr, "Unknown Car Type\n");

    fclose(reqPtr);
}

void pickup(char *name, int loc){
    ownerCSV = fopen("Data\\ownerData.csv", "a");
    fprintf(ownerCSV, "%s,", name);

    switch(loc){
        case 1:
            fprintf(dataPtr, "Pickup Location: Whitefield\n");
            fprintf(ownerCSV, "Whitefield,");
            break;
        case 2:
            fprintf(dataPtr, "Pickup Location: HSR Layout\n");
            fprintf(ownerCSV, "HSR Layout,");
            break;
        case 3:
            fprintf(dataPtr, "Pickup Location: KRPuram\n");
            fprintf(ownerCSV, "KRPuram,");
            break;
        case 4:
            fprintf(dataPtr, "Pickup Location: Kannakpura road\n");
            fprintf(ownerCSV, "Kannakpura Road,");
            break;
        default:
            fprintf(dataPtr, "Invalid Pickup Location\n");
            break;
    }
    fclose(ownerCSV);
}

void drop(int loc){
    ownerCSV = fopen("Data\\ownerData.csv", "a");
    switch(loc){
        case 1:
            fprintf(dataPtr, "Drop Location: Whitefield\n");
            fprintf(ownerCSV, "Whitefield,");
            break;
        case 2:
            fprintf(dataPtr, "Drop Location: HSR Layout\n");
            fprintf(ownerCSV, "HSR Layout,");
            break;
        case 3:
            fprintf(dataPtr, "Drop Location: KRPuram\n");
            fprintf(ownerCSV, "KRPuram,");
            break;
        case 4:
            fprintf(dataPtr, "Drop Location: Kannakpura road\n");
            fprintf(ownerCSV, "Kannakpura road,");
            break;
        default:
            fprintf(dataPtr, "Invalid Drop Location\n");
            break;
    }
    fclose(ownerCSV);
}

void writeDateAndTime(int hour, int min){
    fprintf(dataPtr, "Time: %d:%d\n", hour, min);
}

void writeDistanceNPrice(double dist, float price, int carChoice){
    ownerCSV = fopen("Data\\ownerData.csv", "a");
    char carType[20];

    if(carChoice == 1)
        strcpy(carType, "Luxury");
    else if(carChoice == 2)
        strcpy(carType, "Regular");
    else
        strcpy(carType, "Unknown");

    fprintf(dataPtr, "Distance: %.2lf Km\n", dist);
    fprintf(dataPtr, "Car Type = %s\n", carType);
    fprintf(ownerCSV,"%s\n",carType);
    fprintf(dataPtr, "Price: Rs %.2f/-\n", price);
    fclose(ownerCSV);
}

void recordHistory(){
    printf("\n\n\nRECORDING HISTORY\n\n\n");
    FILE *fptr1 = fopen("Data\\data.txt", "r");
    if(fptr1 == NULL){
        printf("Error opening data file.\n");
        exit(1);
    }

    FILE *fptr2 = fopen("Data\\bookingHistory.txt", "a");
    if(fptr2 == NULL){
        printf("Error opening booking history file.\n");
        exit(1);
    }

    int rideNum = 1;
    char buffer[255];

    while(fgets(buffer, 255, fptr1) != NULL){
        fprintf(fptr2, "Ride %d:\n", rideNum);
        fprintf(fptr2, "%s", buffer);

        for(int i = 0; i < 5; i++){
            fgets(buffer, 255, fptr1);
            fprintf(fptr2, "%s", buffer);
        }
        rideNum++;
    }
    fclose(fptr1);
    fclose(fptr2);
}
