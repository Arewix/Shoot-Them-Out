// Operating Systems: sample code  (c) Tomáš Hudec
// Synchronization: Semaphores / Condition Variables / Message Queues

// Modified: 2016-11-21, 2021-11-23

// Assignment:
//
// The program has to print the numbers in the increasing order (1, 2)
// independently on the given sleep value. The order has to be preserved
// even if another sleep is inserted at arbitrary position in the program.
// Synchronize using
//	a) POSIX condition variable,
//	b) POSIX semaphore,
//	c) System V semaphore,
//	d) POSIX message queue,
//	e) System V message queue.

// Zadání:
//
// Program musí vypsat čísla v pořadí 1, 2 nezávisle na zadané hodnotě
// čekáni sleep. Pořadí musí zůstat zachováno i v případě vložení dalšího
// sleep na jakékoliv místo v programu.
// Synchronizujte použitím
//	a) posixové podmínkové proměnné,
//	b) posixového semaforu,
//	c) semaforu System V,
//	d) posixové fronty zpráv,
//	e) fronty zpráv System V.

#include <pthread.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <unistd.h>
#include <stdlib.h>

#include <stdbool.h>

pthread_mutex_t mutex_print=PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_print=PTHREAD_COND_INITIALIZER;
bool done = false;
int sleep_time = 0;

// print by the second thread, called from thread_f1()
void f1(void)
{
	sleep(sleep_time);
	printf("1\n");
	pthread_mutex_lock(&mutex_print);
	done=true;

	pthread_cond_signal(&cond_print);
	pthread_mutex_unlock(&mutex_print);
	return;
}

// print by the first thread, called from main()
void f2(void)
{
	pthread_mutex_lock(&mutex_print);
	if (!done) {
		pthread_cond_wait(&cond_print, &mutex_print);
		pthread_mutex_unlock(&mutex_print);

	}
	printf("2\n");
	return;
}

// 2nd thread
void *thread_f1(void *arg)
{
	f1();
	return NULL;
}

int main(int argc, char *argv[])
{
	pthread_t thread;
	int rc;

	if (argc > 1) {
		sleep_time = atoi(argv[1]);
	}
	// printf("Waiting for sleep_time = %d seconds.\n", sleep_time);

	rc = pthread_create(&thread, NULL, thread_f1, NULL);
	if (rc) {
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}

	f2();

	(void) pthread_join(thread, NULL);

	pthread_mutex_destroy(&mutex_print);
	pthread_cond_destroy(&cond_print);

	return 0;
}

// vim:ts=4:sw=4
// EOF