/************************************************************/
/* 					Produtor - Consumidor					*/
/* 		Implementado em C usando Pthreads e semaphore.h 	*/
/*															*/
/* Essa implementacao eh para o estudo do problema			*/
/************************************************************/

/* Temos um buffer que so pode ser escrito se nao estiver cheio. 	*/
/* Da mesma forma, so pode ser lido se nao estiver vazio.			*/
/* Somente um produtor pode escrever no buffer por vez.				*/
/* Somente um consumidor pode ler no buffer por vez. 				*/

/* Esses requisitos implicam em um mutex para acessar o buffer		*/
/* Alem desse mutex, um semaforo para o produtor: 					*/
/* 		wait(empty)													*/
/* que faz o produtor esperar caso o buffer esteja cheio.			*/
/* E outro para o consumidor:										*/
/*		wait(full)													*/
/* que faz o consumidor esperar caso o buffer esteja vazio.			*/
/* No inicio full = 0; empty = N;									*/
/* ou seja, 0 recuros cheios e N recursos vazios					*/

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define N_RECURSOS 100
#define REPETICOES 100

/* buffer poderia ser uma pilha, uma fila, um arquivo... */

int cont = 0;			/* numero de itens no buffer */

sem_t mutex;			/* controla acesso a rc */
sem_t empty;			/* recursos vazios */
sem_t full;				/* recursos cheios */

void *consumidor(void *arg) {
	unsigned long id_thread = (unsigned long)pthread_self();
	for (int i = 0; i < REPETICOES; i++) {
		/* Entra na regioa critica */
		sem_wait(&full);
		sem_wait(&mutex);
		/* Consome */
		// consome();
		cont--;
		printf("Thread %lu CONSUMIU. Itens no buffer: %d\n", id_thread, cont);
		/* Sai da regiao critica */
		sem_post(&mutex);
		sem_post(&empty);
	}
	return NULL;
}

void *produtor(void *arg) {
	unsigned long id_thread = (unsigned long)pthread_self();
	for (int i = 0; i < REPETICOES; i++) {
		/* Entra na regiao critica */
		sem_wait(&empty);
		sem_wait(&mutex);
		/* Produz */
		// produz();
		cont++;
		printf("Thread %lu PRODUZIU. Itens no buffer: %d\n", id_thread, cont);
		/* Sai da regiao critica */
		sem_post(&mutex);
		sem_post(&full);
	}
	return NULL;
}

int main(int argc, char *argv[]) {
	sem_init(&mutex, 0, 1);
	sem_init(&empty, 0, N_RECURSOS);
	sem_init(&full, 0, 0);

	pthread_t p, c;

	pthread_create(&p, NULL, produtor, NULL);
	pthread_create(&c, NULL, consumidor, NULL);

	pthread_join(p, NULL);
	pthread_join(c, NULL);

	sem_destroy(&mutex);
	sem_destroy(&empty);
	sem_destroy(&full);

	return 0;
}