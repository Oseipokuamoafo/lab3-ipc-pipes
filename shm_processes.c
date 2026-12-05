#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

#define LOOPS 25

void ParentProcess(volatile int *BankAccount, volatile int *Turn);
void ChildProcess(volatile int *BankAccount, volatile int *Turn);

int main(void)
{
    int    ShmID;
    int   *ShmPTR;
    pid_t  pid;
    int    status;

    /* Print line by line, even when output is piped to a file or grader */
    setvbuf(stdout, NULL, _IOLBF, 0);

    /* Two shared integers: BankAccount and Turn */
    ShmID = shmget(IPC_PRIVATE, 2 * sizeof(int), IPC_CREAT | 0666);
    if (ShmID < 0) {
        perror("shmget");
        exit(1);
    }

    ShmPTR = (int *) shmat(ShmID, NULL, 0);
    if (ShmPTR == (int *) -1) {
        perror("shmat");
        shmctl(ShmID, IPC_RMID, NULL);
        exit(1);
    }

    /* volatile: the other process can change these at any time */
    volatile int *BankAccount = &ShmPTR[0];
    volatile int *Turn        = &ShmPTR[1];
    *BankAccount = 0;
    *Turn        = 0;

    pid = fork();
    if (pid < 0) {
        perror("fork");
        shmdt(ShmPTR);
        shmctl(ShmID, IPC_RMID, NULL);
        exit(1);
    }
    else if (pid == 0) {
        ChildProcess(BankAccount, Turn);
        shmdt(ShmPTR);
        exit(0);
    }

    ParentProcess(BankAccount, Turn);

    wait(&status);
    shmdt(ShmPTR);
    shmctl(ShmID, IPC_RMID, NULL);
    return 0;
}

/* Dear Old Dad */
void ParentProcess(volatile int *BankAccount, volatile int *Turn)
{
    int i, account, balance;

    srand(getpid());

    for (i = 0; i < LOOPS; i++) {
        sleep(rand() % 6);                  /* 0 - 5 seconds */
        account = *BankAccount;

        while (*Turn != 0)
            ;                               /* no-op */

        account = *BankAccount;             /* re-read: may have changed while waiting */

        if (account <= 100) {
            balance = rand() % 101;         /* 0 - 100 */
            if (balance % 2 == 0) {
                account += balance;
                printf("Dear old Dad: Deposits $%d / Balance = $%d\n", balance, account);
            }
            else {
                printf("Dear old Dad: Doesn't have any money to give\n");
            }
        }
        else {
            printf("Dear old Dad: Thinks Student has enough Cash ($%d)\n", account);
        }

        *BankAccount = account;
        *Turn = 1;
    }
}

/* Poor Student */
void ChildProcess(volatile int *BankAccount, volatile int *Turn)
{
    int i, account, balance;

    srand(getpid());

    for (i = 0; i < LOOPS; i++) {
        sleep(rand() % 6);                  /* 0 - 5 seconds */
        account = *BankAccount;

        while (*Turn != 1)
            ;                               /* no-op */

        account = *BankAccount;             /* re-read: may have changed while waiting */

        balance = rand() % 51;              /* 0 - 50 */
        printf("Poor Student needs $%d\n", balance);

        if (balance <= account) {
            account -= balance;
            printf("Poor Student: Withdraws $%d / Balance = $%d\n", balance, account);
        }
        else {
            printf("Poor Student: Not Enough Cash ($%d)\n", account);
        }

        *BankAccount = account;
        *Turn = 0;
    }
}