#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#include "primitives.h"

#define CANT_PRESIDENTES 10
#define CANT_NAVES_CIUDADES 33

struct nombres {
        char *alien;
        char *presidentes[CANT_PRESIDENTES];
};

sem_t m_charla;
sem_t s_fin_charlas;

void *charla_con_presidentes(void *arg)
{
        struct nombres *nombres = (struct nombres *)arg;

        sem_wait(&m_charla);
        static int i = 0;
        hablar_con_comandante_extraterreste(nombres->presidentes[i],
                                            nombres->alien);
        presentarse_a_lideres_mundiales(nombres->alien,
                                        nombres->presidentes[i]);
        printf("\n");
        i++;
        sem_post(&m_charla);
        sem_post(&s_fin_charlas);

        pthread_exit(NULL);
}

void *comandante_actividad(void *arg)
{
        for (int i = 0; i < CANT_PRESIDENTES; i++)
                sem_wait(&s_fin_charlas);
        printf("Charlas finalizadas.\n");

        pthread_exit(NULL);
}

int main(void)
{
        struct nombres nombres = { "Zyrrak'thuun",
                                   { "Donald Trump", "Xi Jinping",
                                     "Vladimir Putin", "Emmanuel Macron",
                                     "Lula da Silva", "Droupadi Murmu",
                                     "Prabowo Subianto", "Bola Tinubu",
                                     "Claudia Sheinbaum", "Javier Milei" } };
        pthread_t presidentes[CANT_PRESIDENTES];
        pthread_t comandante;

        if (sem_init(&m_charla, 0, 1)) {
                fprintf(stderr, "Error al inicial semáforo.\n");
                return EXIT_FAILURE;
        }

        if (sem_init(&s_fin_charlas, 0, 0)) {
                fprintf(stderr, "Error al iniciar semáforo.\n");
                return EXIT_FAILURE;
        }

        pthread_create(&comandante, NULL, comandante_actividad, NULL);
        for (int i = 0; i < CANT_PRESIDENTES; i++)
                pthread_create(&presidentes[i], NULL, charla_con_presidentes,
                               &nombres);

        for (int i = 0; i < CANT_PRESIDENTES; i++)
                pthread_join(presidentes[i], NULL);

        return EXIT_SUCCESS;
}
