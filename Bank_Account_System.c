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

} TRANSACTIONTYPE;

typedef  struct Transaction{
    int transaction_id;
    int account_index;
    int ammount;
    TRANSACTIONTYPE type;
}


ACCOUNT arr[ACCOUNT_COUNT];

Transaction[MAX_QUEUE_SIZE];
int pending_count=0;
int next_transaction_id=1;







