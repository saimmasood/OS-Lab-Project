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
    long long amount;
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
    printf("\nNo Account with ACC No. %d found \n",account_number);
    return -1;

}


void display_accounts(){

    printf("\nDisplaying all accounts information \n");

    for (int i=0;i<ACCOUNT_COUNT;i++){
        printf("\nACC No. %d \n",arr[i].id);
        printf("Balance :%lld \n",arr[i].balance);
    }
}


void add_transaction(){

    if (pending_count >=MAX_QUEUE_SIZE){
        printf("\nTransaction Queue is FUll, process transaction first! \n");
        return;
    }
    else{

        int account_number;

        printf("\nEnter the account number (1-%d):",ACCOUNT_COUNT);
        scanf("%d",&account_number);

        int index=find_account(account_number);

        if(index==-1){
            return;
        }

        TransactionType type;

        while(1){
            printf("\nEnter the Transaction Type (1-3):\n");
            printf("1.Deposit\n");
            printf("2.Withdraw\n");
            printf("3.Inquiry\n");

            scanf("%d", &type);

            if(type!=Deposit && type!=Withdraw && type != Inquiry){
                printf("Please enter between (1-3) !\n");
                continue;
            }
            break;
        }

        long long amount=0;
        if(type == Deposit || type == Withdraw){

            printf("\nEnter the transaction amount :");
            scanf("%lld",&amount);

            if(amount <= 0){
                printf("\nAmount must be greater than zero!\n");
                return;
            }
        }

        pending[pending_count].account_index=index;
        pending[pending_count].transaction_id=next_transaction_id++;
        pending[pending_count].amount=amount;
        pending[pending_count].type=type;

        pending_count++;

        printf("\nTransaction Added Successfully! \n");
    }

}


void display_pending_transactions(){

    if(pending_count==0){
        printf("\nPending Transactions Queue is empty! \n");
        return;
    }

    printf("\nDisplaying all the Pending Transactions Queue! \n");

    for (int i=0; i < pending_count; i++){

        printf("\nTransaction Id :%d",pending[i].transaction_id);
        printf("\nTransaction Amount :%lld",pending[i].amount);

        //printf("\nTransaction Type :%d",pending[i].type);    // commented it because it was printing the ids like 1,2 not the string types lie deposit or withdraw

        if( pending[i].type == Deposit){
            printf("\nTransaction Type : Deposit");
        }
        else if( pending[i].type == Withdraw ){
            printf("\nTransaction Type : Withdraw");
        }
        else if( pending[i].type == Inquiry ){
            printf("\nTransaction Type : Inquiry");
        }

        printf("\nAccount Number :%d",arr[pending[i].account_index].id);      // transaction pendind queue k (i) index walay transaction index ko nikala hai , or us k zariye se Account array mai se accout number nikala hai , just like this arr[i] but the i came from the pending transaction array

        printf("\n------------------------\n");
    }

}





int main(){

    initialize_accounts();

    int choice;

    while(1){

        printf("\n========== BANK MANAGEMENT SYSTEM ==========\n");
        printf("\n1. Display All Accounts");
        printf("\n2. Add Transaction");
        printf("\n3. Display Pending Transactions");
        printf("\n4. Process Pending Transactions");
        printf("\n5. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        if(choice == 1){
            display_accounts();
        }

        else if(choice == 2){
            add_transaction();
        }

        else if(choice == 3){
            display_pending_transactions();
        }

        else if(choice == 4){
            printf("\n ISRAR Bhai karain gy ye.\n");
        }

        else if(choice == 5){
            printf("\nExiting!\n");
            return 0;
        }

        else{
            printf("\nInvalid choice! select (1 and 5).\n");
        }
    }

    return 0;
}






