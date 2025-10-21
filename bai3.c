#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
pthread_mutex_t mutex;
pthread_cond_t cond;
int data = 0 ;
int get_random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}
bool data_ready= false;
void* producer(void*arg){
int value = get_random_number(1, 100);
 pthread_mutex_lock(&mutex);
 data=value;
 data_ready = true;
 pthread_cond_signal(&cond);
 pthread_mutex_unlock(&mutex);
 return NULL;
}

void* consumer(void*arg){
    pthread_mutex_lock(&mutex);
    while (data_ready==0)
    {
        pthread_cond_wait(&cond, &mutex);
    }
    printf("data is %d \n", data);
    data_ready = false;
    pthread_mutex_unlock(&mutex);
    return NULL;
}
int main(){
    pthread_t thread1,thread2;
    pthread_create(&thread1,NULL,producer,NULL);
    pthread_create(&thread2,NULL,consumer,NULL);
    pthread_join(thread1,NULL);
     pthread_join(thread2,NULL);
}