#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
long long counter = 0;
pthread_mutex_t mutex;
void* thread_function(void*arg){
    for(int i = 0;i<1000000;i++){
        pthread_mutex_lock(&mutex);
        counter++;
        pthread_mutex_unlock(&mutex);
    }
}
int main(){
    pthread_t thread1,thread2,thread3;
    pthread_create(&thread1,NULL,thread_function,NULL);
    pthread_create(&thread2,NULL,thread_function,NULL);
    pthread_create(&thread3,NULL,thread_function,NULL);

    pthread_join(thread1,NULL);
    pthread_join(thread2,NULL);
    pthread_join(thread3,NULL);
    printf("gia tri counter : %lld\n",counter);
}