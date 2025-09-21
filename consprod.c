#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

#define BUFFER_SIZE 5

typedef struct {
    int buffer[BUFFER_SIZE];
    int in, out;
} SharedBuffer;

int main() {
    int shmid = shmget(1234, sizeof(SharedBuffer), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    SharedBuffer *shared = (SharedBuffer *)shmat(shmid, NULL, 0);
    if (shared == (void *)-1) {
        perror("shmat");
        exit(1);
    }

    shared->in = 0;
    shared->out = 0;

    int item = 1;
    while (1) {
        if (((shared->in + 1) % BUFFER_SIZE) == shared->out) {
            printf("Buffer Full! Producer waiting...\n");
            sleep(1);
            continue;
        }

        shared->buffer[shared->in] = item;
        printf("Produced: %d\n", item);
        shared->in = (shared->in + 1) % BUFFER_SIZE;
        item++;
        sleep(1);
    }

    shmdt(shared);
    return 0;
}






#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

#define BUFFER_SIZE 5

typedef struct {
    int buffer[BUFFER_SIZE];
    int in, out;
} SharedBuffer;

int main() {
    int shmid = shmget(1234, sizeof(SharedBuffer), 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    SharedBuffer *shared = (SharedBuffer *)shmat(shmid, NULL, 0);
    if (shared == (void *)-1) {
        perror("shmat");
        exit(1);
    }

    while (1) {
        if (shared->in == shared->out) {
            printf("Buffer Empty! Consumer waiting...\n");
            sleep(1);
            continue;
        }

        int item = shared->buffer[shared->out];
        printf("Consumed: %d\n", item);
        shared->out = (shared->out + 1) % BUFFER_SIZE;
        sleep(2);
    }

    shmdt(shared);
    return 0;
}
