/************************************************************/
/* 					Leitores - Escritores					*/
/* 		Implementado em C usando Pthreads e semaphore.h 	*/
/*															*/
/* Essa implementacao eh para o estudo do problema			*/
/************************************************************/

/* Leitores podem ler a base de dados concorrentemente.		*/
/* Escritores nao podem acessar a base ao mesmo tempo		*/
/* A base nao permite leitores e escritores ao mesmo tempo. */
/* Se algum leitor tentar acessar o escritor 				*/
/* nao pode deixar.											*/
/* Algumas decisoes de politica de acesso precisam ser		*/
/* tomadas.													*/

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define N_LEITORES 50
#define N_ESCRITORES 10
#define REPETICOES 5

/* base de dados */
int dados = 0;

/* contadores de leitores e escritores acessando a base de dados */
int in_leitores = 0, in_escritores = 0;

/* contadores de leitores e escritores esperando para acessar a base de dados */
int wait_leitores = 0, wait_escritores = 0;

/* mutex para os contadores */
sem_t mutex;

/* semaforos */
sem_t ler;			/* bloqueia leitores */
sem_t escrever;		/* bloqueia escritores */

void *leitor(void *arg) {
	int id_thread = *(int *)arg;
	int dado;

	for (int i = 0; i < REPETICOES; i++) {
		/* Protocolo de acesso */
		sem_wait(&mutex);
		if (in_escritores > 0 || wait_escritores > 0) {		/* impede se houverem escritores acessando ou esperando */
			wait_leitores += 1;
			sem_post(&mutex);
			sem_wait(&ler);
		}
	
		/* Acesso liberado */
		in_leitores += 1;
		usleep(1000);
	
		/* Libera outros leitores em cascata */
		if (wait_leitores > 0) {
			wait_leitores -= 1;
			sem_post(&ler);
		}
		else {
			sem_post(&mutex);
		}
	
		/* Leitura */ 
		dado = dados;
		printf("LEITURA realizada pela thread %d. Valor do dado: %d\n", id_thread, dado);
	
		/* Protocolo de saida */
		sem_wait(&mutex);
		in_leitores -= 1;
		if (in_leitores == 0 && wait_escritores > 0) {
			wait_escritores -= 1;
			sem_post(&escrever);
		} else {
			sem_post(&mutex);
		}
		usleep(1000);
	}

	return NULL;
}

void *escritor(void *arg) {
	int id_thread = *(int *)arg;
	for (int i = 0; i < REPETICOES; i++) {
		/* Protocolo de acesso */
		sem_wait(&mutex);
		if (in_leitores > 0 || in_escritores > 0) {
			wait_escritores += 1;
			sem_post(&mutex);
			sem_wait(&escrever);
		}
	
		/* Acesso liberado */
		in_escritores += 1;
		sem_post(&mutex);
	
		/* Escrita */
		dados++;
		printf("ESCRITA realizada pela thread %d. Valor do dado: %d\n", id_thread, dados);
		usleep(1000);

		/* Protocolo de saida */
		sem_wait(&mutex);
		in_escritores -= 1;
		if (wait_escritores > 0) {
			wait_escritores -= 1;
			sem_post(&escrever);
		} else if(wait_leitores > 0) {
			wait_leitores -= 1;
			sem_post(&ler);
		} else {
			sem_post(&mutex);
		}
		usleep(1000);
	}

	return NULL;
}

int main(int argc, char *argv[]) {
	sem_init(&mutex, 0, 1);
	sem_init(&ler, 0, 0);
	sem_init(&escrever, 0, 0);

	pthread_t leitores[N_LEITORES], escritores[N_ESCRITORES];
	int id_leitores[N_LEITORES], id_escritores[N_ESCRITORES];

	for (int i = 0; i < N_LEITORES; i++) {
		id_leitores[i] = i;
		pthread_create(&leitores[i], NULL, leitor, (void *)&id_leitores[i]);
	}

	for (int i = 0; i < N_ESCRITORES; i++) {
		id_escritores[i] = i;
		pthread_create(&escritores[i], NULL, escritor, (void *)&id_escritores[i]);
	}

	for (int i = 0; i < N_LEITORES; i++)
		pthread_join(leitores[i], NULL);
	for (int i = 0; i < N_ESCRITORES; i++)
		pthread_join(escritores[i], NULL);

	printf("Valor final: %d (esperado %d)\n", dados, N_ESCRITORES * REPETICOES);

	sem_destroy(&mutex);
	sem_destroy(&ler);
	sem_destroy(&escrever);
	return 0;
}