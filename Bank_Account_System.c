#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<pthread.h>

#define ACCOUNT_COUNT 3
#define MAX_QUEUE_SIZE 100


typedef struct Account{

    int id;
    long long balance;
    pthread_mutex_t lock;

} Account;

typedef enum{

    Deposit=1,
    Withdraw=2,
    Inquiry=3

} TransactionType;

typedef struct Transaction{
    int transaction_id;
    int account_index;
    int ammount;
    TransactionType type;
}Transaction;


Account arr[ACCOUNT_COUNT];

Transaction pending[MAX_QUEUE_SIZE];
int pending_count=0;
int next_transaction_id=1;



void initialize_accounts(){
    arr[0].id=1;
    arr[0].balance=10000;

    arr[1].id=2;
    arr[1].balance=20000;

    arr[2].id=3;
    arr[2].balance=30000;
}

int find_account(int account_number){
    
    for(int i=0;i<ACCOUNT_COUNT;i++){

        if (arr[i].id==account_number){
            return i;
        }
    }
    printf("No Account with ACC No. %d found \n",account_number);
    return -1;

}


void display_accounts(){

    printf("\nDisplaying all accounts information \n");

    for (int i=0;i<ACCOUNT_COUNT;i++){
        printf("\nACC No. %d \n",arr[i].id);
        printf("Balance :%lld \n",arr[i].balance);
    }
}











