/************************************************************/
/* 					Jantar dos Filosofos					*/
/* 		Implementado em C usando Pthreads e semaphore.h 	*/
/*															*/
/* Essa implementacao eh para o estudo do problema			*/
/************************************************************/

/* 5 filosofos, pensam e comem, so podem comer com dois		*/
/* garfos em maos. Cada filosofo tem um prato em sua frente	*/
/* e cada par de prato tem um garfo entre si.				*/
/* Devemos garantir maximo numero de filosofos comendo.		*/

/* Solucao 1: Mutex para cada garfo, mas nao evita deadlock */
/* Solucao 2: Alem do mutex, limita quantidade de filosofos */
/* 	querendo comer. Isso evita deadlock						*/
/* Solucao 3: Inverte o acesso ao garfo para um dos			*/
/* 	filosofos. Tbm evita deadlock							*/

#include <semaphore.h>
#include <pthread.h>

