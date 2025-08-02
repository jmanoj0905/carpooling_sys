#include<stdio.h>
#include<stdlib.h>
#include "FileReader.h"
#include "FileWriter.h"
#include "ownerCode.h"

void ChooseTrip();
void RequestTrip();
void Feedback();


void Feedback() {
    FILE *file = fopen("Data\\Feedback.txt", "a");
    if (file == NULL) {
        printf("File not opened\n");
        exit(1);
    }

    printf("enter your feedback (click return to submit)\n");

    char text[1000];
    scanf(" %[^\n]s",text);
    fprintf(file, "\n\n%s",text);
    fclose(file);
    printf("\nThank you for the feedback!\n");
}

void Commuter(){
    int commuterCh = 0;
    printf("\n1)Choose Trip\n2)Request Trip\n3)Payment History\n4)Booking History\n5)Feedback\n6)Luxury Cars\n");
    scanf("%d",&commuterCh);
    switch(commuterCh)
  {
    case 1:
        ChooseTrip(); 
        break;
    case 2:
        RequestTrip();
        break;
    case 3:
        seePayments(); 
        break;
    case 4:
        seeHistory(); 
        break;
    case 5:
        Feedback();
        break;
    case 6:
        SortOwner();
        break;
    default:
        printf("enter valid choice!");
        exit(1);
        break;
    }
}

void RequestTrip(){
    readNoOfCabsFromFile();
    int noOfTrips = 0;
    int noOfLocations = 4;
    int startNo, stopNo;

    printf("Enter start location\n1)Whitefield\n2)HSR Layout\n3)KRPuram\n4)Kannakpura road\n");
    scanf("%d", &startNo);
    if (startNo < 1 || startNo > noOfLocations){
        printf("Invalid start location. Please enter a number between 1 and %d.\n", noOfLocations);
        exit(1);
    }
    switch (startNo){
        case 1:
            printf("\nEnter stop point\n2)HSR Layout\n3)KRPuram\n4)Kannakpura road\n");
            break;
        case 2:
            printf("\nEnter stop point\n1)Whitefield\n3)KRPuram\n4)Kannakpura road\n");
            break;
        case 3:
            printf("\nEnter stop point\n1)Whitefield\n2)HSR Layout\n4)Kannakpura road\n");
            break;
        case 4:
            printf("\nEnter stop point\n1)Whitefield\n2)HSR Layout\n3)KRPuram\n");
            break;
    }
    scanf("%d", &stopNo);
    if (stopNo < 1 || stopNo > noOfLocations || stopNo == startNo){
        printf("Invalid stop point\n");
        exit(1);
    }
    noOfTrips++;
    int hour, min;
    printf("\nEnter the time in hours (24hr Format) : ");
    scanf("%d", &hour);
    while (hour < 0 || hour >= 24){
        printf("Please enter a valid time : ");
        scanf("%d", &hour);
    }
    printf("Choose the time of the Trip\n");
    printf("1)%d:00\n2)%d:15\n3)%d:30\n4)%d:45\n", hour, hour, hour, hour);
    int choice;
    scanf("%d", &choice);
    switch (choice){
        case 1:
            min = 0;
            break;
        case 2:
            min = 15;
            break;
        case 3:
            min = 30;
            break;
        case 4:
            min = 45;
            break;
        default:
            exit(0);
    }

    int carChoice;
    printf("\nEnter the car choice\n1)Luxury (Rs.12/Km)\n2)Regular (Rs.8/Km)\n");
    scanf("%d", &carChoice);
    if (carChoice < 1 || carChoice > 2){
        printf("Invalid choice\n");
        exit(0);
    }
    RecordRequestedTrips(startNo, stopNo, hour, min, carChoice);
}


void ChooseTrip() {
    FILE *fptr = fopen("Data\\data.txt", "r");
    FILE *paymentPtr = fopen("Data\\paymentdata.txt", "a");
    if (fptr == NULL || paymentPtr == NULL) {
        printf("Sorry, no trips available!\n");
        exit(1);
    }

    char pickup[100], drop[100], time[100], carType[100], temp[100];
    double price;
    int tripNum = 1, choice, tripsAvailable = 0;

    printf("Available Trips:\n");

    while (fscanf(fptr, " Pickup Location: %[^\n]\n", pickup) == 1) {
        fscanf(fptr, " Drop Location: %[^\n]\n", drop);
        fscanf(fptr, " Time: %[^\n]\n", time);
        fscanf(fptr, " Distance: %[^\n]\n", temp); // Read and discard distance
        fscanf(fptr, " Car Type = %[^\n]\n", carType);
        fscanf(fptr, " Price: Rs %lf/-\n", &price);

        printf("%d.\nPickup Location: %s\n", tripNum, pickup);
        printf("Drop Location: %s\n", drop);
        printf("Time: %s\n", time);
        printf("Car Type: %s\n", carType);
        printf("Price: Rs %.2lf/-\n", price);
        printf("\n");

        tripNum++;
        tripsAvailable++;
    }

    if (tripsAvailable == 0) {
        printf("No trips available.\n");
        fclose(fptr);
        fclose(paymentPtr);
        return;
    }

    printf("Choose a Trip:\n");
    scanf("%d", &choice);
    fseek(fptr, 0, SEEK_SET); // Set the file pointer to the start
    tripNum = 1;
    while (fscanf(fptr, " Pickup Location: %[^\n]\n", pickup) == 1) {
        if (tripNum == choice) {
            fscanf(fptr, " Drop Location: %[^\n]\n", drop);
            fscanf(fptr, " Time: %[^\n]\n", time);
            fscanf(fptr, " Distance: %[^\n]\n", temp); // Read and discard distance
            fscanf(fptr, " Car Type = %[^\n]\n", carType);
            fscanf(fptr, " Price: Rs %lf/-\n", &price);

            fprintf(paymentPtr, "%s - Rs %.2lf/-\n", time, price);
            break;
        }
        tripNum++;
    }
    printf("\n\nTrip successfully booked!\n\n");

    fclose(fptr);
    fclose(paymentPtr);
}