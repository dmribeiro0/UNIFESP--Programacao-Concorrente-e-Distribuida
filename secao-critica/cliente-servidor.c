// Nao finalizado

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int g_counter = 0, request = -1, respond = -1;

void cliente() {
  for (int i = 0; i < 10; i++) {
    // Sessao nao critica

    while (respond != omp_get_thread_num())
      request = omp_get_thread_num();

    // Sessao critica
    printf("Operation %d from Thread: %d\n", i, omp_get_thread_num());
    printf("g_counter: %d\n", g_counter);
    g_counter++;
    
    respond = 0;
  }
}

void servidor() {
  while (true) {

    while (request != 0);

    respond = request;

    while (respond != 0);

    request = 0;
  }
}

int main(void)  {

  #pragma omp parallel num_threads(5)
  {
    if (omp_get_thread_num() == 0) servidor();
    else cliente();
  }

  printf("%d", g_counter);

  return 0;
}
