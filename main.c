#include<stdio.h>
#include<stdlib.h>
#include "ownerCode.h"
#include "FileReader.h"
#include "commuterCode.h"

void Commuter();

int main(){
    int loginChoice = 0;
    printf("LOGIN AS\n1)Owner\n2)Commuter\n");
    scanf("%d",&loginChoice);

    if(loginChoice > 2 || loginChoice < 1){
        printf("Enter a valid login!");
        exit(1);
    }
    else if(loginChoice == 1){
        int noOfCabsBooked = -1;
        noOfCabsBooked = Owner();

        if(noOfCabsBooked == -1){
            printf("No trips booked!");
            exit(0);
        }
    }
    else if(loginChoice == 2){
        Commuter();
    }
    return 0;
}