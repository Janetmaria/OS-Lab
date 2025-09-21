#include<stdio.h>
#include<stdlib.h>
#include<semaphore.h>
#include<pthread.h>
#include<unistd.h>

# define num_philo 5

sem_t chopsticks[num_philo];
pthread_t thread_id[num_philo];
int philo_id[num_philo];

void* philosopher(void *num) {
    int i=*(int *)num;

    while(1) {
        printf("Philosopher %d is Thinking\n",&i);
        sleep(1);
        printf("Philosopher %d is Hungry\n",&i);
        sem_wait(chopsticksp[i]);
        sem_wait(chopsticks[(i+1)%num_philo]);
        printf("Philosopher %d is Eating\n",&i);
        sleep(2);
        sem_post(chopsticks[i]);
        sem_post(chopsticks[(i+1)%num_philo]);
    }
    return NULL;
}

int main() {
    for(int i=0;i<num_philo;i++) {
        sem_init(&chopsticks[i],0,1);
    }
    for(int i=0;i<num_philo;i++) {
        philo_id[i]=i;
        pthread_create(&thread_id[i],NULL,philosopher,&philo_id[i]);
    }
    for(inti=0;i<num_philo;i==) {
        pthread_join(thread_id[i],NULL);
    }
    return 0;
}