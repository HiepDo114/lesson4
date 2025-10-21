#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

int a = 0;
pthread_rwlock_t rwlock;
void* reader(void* arg) {
        pthread_rwlock_rdlock(&rwlock);  
        printf("Reader đọc giá trị: %d\n", a);
        pthread_rwlock_unlock(&rwlock);
    return NULL;
}
void* writer(void* arg) {
   
        pthread_rwlock_wrlock(&rwlock);
        a++;
        printf("Writer tăng giá trị lên: %d\n", a);
        pthread_rwlock_unlock(&rwlock); 
    return NULL;
}
int main() {
    pthread_rwlock_init(&rwlock, NULL);
    
pthread_t thread1,thread2,thread3,thread4,thread5,thread6,thread7;
pthread_create(&thread1,NULL,reader,NULL);
pthread_create(&thread2,NULL,reader,NULL);
pthread_create(&thread3,NULL,reader,NULL);
pthread_create(&thread4,NULL,reader,NULL);
pthread_create(&thread5,NULL,reader,NULL);
pthread_create(&thread6,NULL,writer,NULL);
pthread_create(&thread7,NULL,writer,NULL);
pthread_join(thread1, NULL);
pthread_join(thread2, NULL);
pthread_join(thread3, NULL);
pthread_join(thread4, NULL);
pthread_join(thread5, NULL); 
pthread_join(thread6, NULL); 
pthread_join(thread7, NULL);
   
    pthread_rwlock_destroy(&rwlock);
    
    return 0;
}