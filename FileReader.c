#include<stdio.h>
#include<stdlib.h>

void seeRequests(){
    FILE *fptr = fopen("Data\\TripRequests.txt","r");
    char buffer[255];
    if(fptr == NULL){
        printf("No trip Requests found!");
    }else{
        while (fgets(buffer,255,fptr) != NULL)
        {
            printf("%s",buffer);
        }
        printf("\n");
    }
    fclose(fptr);
}

void seeFeedback(){
    FILE *fptr = fopen("Data\\Feedback.txt","r");
    char buffer[255];
    if(fptr == NULL){
        printf("No feedbacks found!");
    }else{
        while (fgets(buffer,255,fptr) != NULL)
        {
            printf("%s",buffer);
        }
        printf("\n");
    }
    fclose(fptr);
}

void seeDetails(){
    FILE *fptr = fopen("Data\\data.txt","r");
    char buffer[255];
    if(fptr == NULL){
        printf("No upcoming trips found!");
        exit(1);
    }
    else{
        printf("\n");
        while (fgets(buffer,255,fptr) != NULL)
        {
            printf("%s",buffer);
        }
        printf("\n");
    }
    fclose(fptr);
}
void seeHistory(){
    FILE *fptr = fopen("Data\\bookingHistory.txt","r");
    char buffer[255];
    if(fptr == NULL){
        printf("No history of Trips found!");
        exit(1);
    }
    else{
        printf("\n");
        while (fgets(buffer,255,fptr) != NULL)
        {
            printf("%s",buffer);
        }
        printf("\n");
    }
    fclose(fptr);
}
void seePayments(){
    FILE *fptr = fopen("Data\\paymentdata.txt","r");
    char buffer[255];
    if(fptr == NULL){
        printf("No payments found!");
        exit(1);
    }
    else{
        printf("\n");
        while(fgets(buffer,255,fptr) != NULL){
            printf("%s",buffer);
        }
        printf("\n");
    }
}
void seeCabs(){
    FILE *fptr = fopen("Data\\cabs.txt","r");
    char buffer[255];
    int i = 1;
    while(fgets(buffer,255,fptr) != NULL){
        printf("location %d has %s cabs\n",i++,buffer);
    }    
    fclose(fptr);
}