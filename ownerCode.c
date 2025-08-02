#include<stdio.h>
#include<stdlib.h>
#include "FileWriter.h"
#include "FileReader.h"
#include "calculations.h"

void readNoOfCabsFromFile();
void AddRemCabs(int noOfCabs[], int n);
void updateCabs(int noOfCabs[], int n);
int Owner();
int BookTrips();

int noOfCabs[4] ={4,4,4,4};

void readNoOfCabsFromFile(){
    FILE *filePtr = fopen("Data\\cabs.txt", "r");
    if (filePtr == NULL){
        printf("Error opening cabs file.\n");
        exit(1);
    }

    for (int i = 0; i < 4; i++){
        fscanf(filePtr, "%d", &noOfCabs[i]);
    }

    fclose(filePtr);
}

void AddRemCabs(int noOfCabs[], int n){
    int locCh = 0, updCh = 0;
    printf("enter your choice \n1)Reset All cars\n2)Add or Remove Cars\n");
    scanf("%d",&updCh);
    if(updCh == 1){
        for (int i = 0; i < n; i++)
        {
            noOfCabs[i] = 4;
        }
    }
    else if(updCh == 2){
        updCh = 0;
        printf("enter the loc no you want to add or remove cabs\n1)Whitefield\n2)HSR Layout\n3)KRPuram\n4)Kannakpura road\n");
        scanf("%d",&locCh);
        if(locCh < 1 || locCh > 4){
            printf("enter a valid choice!");
            exit(1);
        }
        printf("\nDo you want to \n1)Add cabs\n2)Remove Cabs\n");
        scanf("%d", &updCh);
        if(updCh == 1) noOfCabs[locCh-1]++;
        else if(updCh == 2) noOfCabs[locCh-1]--;
        else{
            printf("enter a valid choice!");
            exit(1);
        }
    }
    else{
        printf("enter a valid choice");
        exit(1);
    }
    updateCabs(noOfCabs,n);
}

void updateCabs(int noOfCabs[], int n){
    FILE *filePtr = fopen("Data\\cabs.txt", "w");
    if (filePtr == NULL){
        printf("Error opening cabs file.\n");
        exit(1);
    }

    for (int i = 0; i < n; i++){
        fprintf(filePtr, "%d\n", noOfCabs[i]);
    }

    fclose(filePtr);
}

int Owner(){
    int noOfTrips = 0, ownerChoice = 0, noOfLocations = 4;
    printf("enter your choice \n1)Begin Carpool\n2)update cars\n3)view cars\n4)view all trips\n5)view payments\n6)view Trip requests\n7)view all Feedbacks\n");
    scanf("%d",&ownerChoice);
    switch (ownerChoice)
   {
    case 1:
        noOfTrips = BookTrips();
        return noOfTrips;
        break;
    case 2:
        AddRemCabs(noOfCabs, noOfLocations);
        break;
    case 3:
        seeCabs();
        return 0;
        break;
    case 4:
        seeHistory();
        return 0;
        break;
    case 5:
        seePayments();
        return 0;
        break;
    case 6:
        seeRequests();
        return 0;
        break;
    case 7:
        seeFeedback();
        return 0;
        break;
    
    default:
        printf("enter a valid choice!");
        exit(1);
        break;
    }
    return 0;
}

int BookTrips(){
    int noOfTrips = 0;
    int noOfLocations = 4;
    int startNo, stopNo;

    openFile();
    readNoOfCabsFromFile();

    do{
        char ownerName[100];
        printf("Enter your name : ");
        scanf(" %[^\n]",ownerName);

        printf("Enter start location\n1)Whitefield\n2)HSR Layout\n3)KRPuram\n4)Kannakpura road\n");
        scanf("%d", &startNo);

        if (startNo < 1 || startNo > noOfLocations){
            printf("Invalid start location. Please enter a number between 1 and %d.\n", noOfLocations);
            continue;
        }
        printf("\nThere are %d number of cabs here\n",noOfCabs[startNo-1]);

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
            continue;
        }

        if(noOfCabs[startNo - 1] == 0){
            printf("add more vehicles to this area, no more cars available");
            exit(1);
        }
        else{
            noOfCabs[startNo - 1]--;
            int n = sizeof(noOfCabs)/sizeof(noOfCabs[0]);
            updateCabs(noOfCabs, n);
            noOfTrips ++;
        }

        pickup(ownerName,startNo);
        drop(stopNo);

        int hour, min;
        printf("\nEnter the time in hours (24hr Format) : ");
        scanf("%d", &hour);
        while (hour <= 0 || hour >= 24){
            printf("Please enter a valid time : ");
            scanf("%d", &hour);
        }
        printf("Choose the time of the Trip\n");
        printf("1)%d:00\n2)%d:15\n3)%d:30\n4)%d:45\n", hour, hour, hour, hour);
        scanf("%d", &min);
        switch (min){
            case 1:
                writeDateAndTime(hour, 0);
                break;
            case 2:
                writeDateAndTime(hour, 15);
                break;
            case 3:
                writeDateAndTime(hour, 30);
                break;
            case 4:
                writeDateAndTime(hour, 45);
                break;
            default:
                exit(0);
        }

        double locData[4][3] ={{12.971389, 77.750130},{12.9161, 77.6354},{13.004725, 77.687592},{12.546244, 77.419884}};
        double distance = calcDistance(locData[startNo - 1][0], locData[startNo - 1][1], locData[stopNo - 1][0], locData[stopNo - 1][1]);
        int carChoice;
        float price;

        printf("\nEnter the car choice\n1)Luxury (Rs.12/Km)\n2)Regular (Rs.8/Km)\n");
        scanf("%d",&carChoice);
        if(carChoice == 1) price = distance * 12;
        else if(carChoice == 2) price = distance * 8;
        else{
            printf("Invalid choice! Exiting.\n");
            exit(0);
        }
        
        printf("Distance = %.2lf Km\n", distance);
        writeDistanceNPrice(distance, price, carChoice);

        int bookAgainChoice;
        printf("\nDo you want to add another trip? (1=yes/0=no) : ");
        scanf("%d", &bookAgainChoice);
        if (bookAgainChoice == 0){
            printf("\nTHANK YOU !\n");
            break;
        }else if (noOfCabs[startNo - 1] <= 0){
            printf("Add more cars to this location to continue \n");
            break;
        }
    }while(1);

    closeFile();
    recordHistory();
    return noOfTrips;
}
