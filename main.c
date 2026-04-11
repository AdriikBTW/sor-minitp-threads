#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#include "primitives.h"

#define CANT_PRESIDENTES 10
#define CANT_NAVES_CIUDADES 33

struct alien {
        char *nombre;
};

struct presidente {
        char *nombre;
};

struct nave {
        char *nombre;
};

struct ciudad {
        char *nombre;
};

struct ataque {
        struct nave *nave;
        struct ciudad *ciudad;
        sem_t s_ataque;
};

struct conversacion {
        struct alien *alien;
        struct presidente *presidente;
};

sem_t m_charla;
sem_t s_fin_charlas;
sem_t s_nave_lista;
sem_t s_comandante_orden;
sem_t s_ciudad_destruida;

void *charla_con_presidentes(void *arg)
{
        struct conversacion *conversacion = (struct conversacion *)arg;

        sem_wait(&m_charla);
        presentarse_a_lideres_mundiales(conversacion->presidente->nombre,
                                        conversacion->alien->nombre);
        hablar_con_comandante_extraterreste(conversacion->presidente->nombre,
                                            conversacion->alien->nombre);
        sem_post(&m_charla);
        sem_post(&s_fin_charlas);

        pthread_exit(NULL);
}

void *naves_destructoras(void *arg)
{
        struct ataque *ataque = (struct ataque *)arg;

        tomar_posicion_en_mega_ciudad(ataque->ciudad->nombre,
                                      ataque->nave->nombre);
        sem_post(&s_nave_lista);

        sem_wait(&s_comandante_orden);
        atacar_megaciudad(ataque->nave->nombre, ataque->ciudad->nombre);
        sem_post(&ataque->s_ataque);

        pthread_exit(NULL);
}

void *defensa_ciudades(void *arg)
{
        struct ataque *ataque = (struct ataque *)arg;
        sem_wait(&ataque->s_ataque);
        iniciar_protocolo_defensivo(ataque->ciudad->nombre);
        contraatacar_naves(ataque->ciudad->nombre, ataque->nave->nombre);
        sem_post(&s_ciudad_destruida);

        pthread_exit(NULL);
}

void *comandante_actividad(void *arg)
{
        struct alien *alien = (struct alien *)arg;

        for (int i = 0; i < CANT_PRESIDENTES; i++)
                sem_wait(&s_fin_charlas);

        for (int i = 0; i < CANT_NAVES_CIUDADES; i++)
                sem_wait(&s_nave_lista);

        for (int i = 0; i < CANT_NAVES_CIUDADES; i++)
                sem_post(&s_comandante_orden);

        for (int i = 0; i < CANT_NAVES_CIUDADES; i++)
                sem_wait(&s_ciudad_destruida);

        perder_batalla(alien->nombre);
        descender_a_tierra();
        abrir_compuertas();
        abandonar_tierra();

        pthread_exit(NULL);
}

void inicializar_semaforos()
{
        if (sem_init(&m_charla, 0, 1)) {
                perror("Error al iniciar sem_t m_charla.");
                exit(EXIT_FAILURE);
        }

        if (sem_init(&s_fin_charlas, 0, 0)) {
                perror("Error al iniciar sem_t s_fin_charlas.");
                exit(EXIT_FAILURE);
        }

        if (sem_init(&s_nave_lista, 0, 0)) {
                perror("Error al iniciar sem_t s_ataque_listo.");
                exit(EXIT_FAILURE);
        }

        if (sem_init(&s_comandante_orden, 0, 0)) {
                perror("Error al iniciar sem_t s_comandante_orden.");
                exit(EXIT_FAILURE);
        }

        if (sem_init(&s_ciudad_destruida, 0, 0)) {
                perror("Error al iniciar sem_t s_ciudad_destruida.");
                exit(EXIT_FAILURE);
        }
}

int main(void)
{
        pthread_t t_presidentes[CANT_PRESIDENTES];
        pthread_t t_comandante;
        pthread_t t_naves[CANT_NAVES_CIUDADES];
        pthread_t t_ciudades[CANT_NAVES_CIUDADES];

        struct conversacion conversaciones[CANT_PRESIDENTES];
        struct ataque ataques[CANT_NAVES_CIUDADES];
        struct alien alien = { "Zyrrak'thuun" };
        struct nave naves[] = { { "Voidreaver" },       { "Nexarath" },
                                { "Starscourge" },      { "Oblivion Fang" },
                                { "Graviton Maw" },     { "Ebonspire" },
                                { "Deathnova" },        { "Xyrkath" },
                                { "Apocalypse Drift" }, { "Shadowrend" },
                                { "Quantum Shredder" }, { "Vorthex" },
                                { "Nihilstorm" },       { "Crypteon" },
                                { "Riftbreaker" },      { "Soulharvester" },
                                { "Dreadnexus" },       { "Plasmacide" },
                                { "Ecliptor" },         { "Zetharok" },
                                { "Annihilance" },      { "Darkspire" },
                                { "Hellion Swarm" },    { "Necroflux" },
                                { "Stellaris Rex" },    { "Viperion" },
                                { "Chaosrend" },        { "Ironvoid" },
                                { "Specterion" },       { "Doomspire" },
                                { "Aetherkill" },       { "Tyrannex" },
                                { "Obliterator" } };
        struct presidente presidentes[CANT_PRESIDENTES] = {
                { "Donald Trump" },      { "Xi Jinping" },
                { "Vladimir Putin" },    { "Emmanuel Macron" },
                { "Lula da Silva" },     { "Droupadi Murmu" },
                { "Prabowo Subianto" },  { "Bola Tinubu" },
                { "Claudia Sheinbaum" }, { "Javier Milei" }
        };

        struct ciudad ciudades[CANT_NAVES_CIUDADES] = {
                { "New York" },    { "Beijing" },      { "Moscow" },
                { "Paris" },       { "São Paulo" },    { "Delhi" },
                { "Jakarta" },     { "Buenos Aires" }, { "Abuja" },
                { "Mexico City" }, { "Cairo" },        { "Seoul" },
                { "Tokyo" },       { "London" },       { "Berlin" },
                { "Rome" },        { "Madrid" },       { "Toronto" },
                { "Sydney" },      { "Bangkok" },      { "Hanoi" },
                { "Nairobi" },     { "Lima" },         { "Santiago" },
                { "Bogotá" },      { "Caracas" },      { "Lisbon" },
                { "Amsterdam" },   { "Brussels" },     { "Vienna" },
                { "Prague" },      { "Warsaw" },       { "Budapest" }
        };

        inicializar_semaforos();

        pthread_create(&t_comandante, NULL, comandante_actividad, &alien.nombre);
        for (int i = 0; i < CANT_NAVES_CIUDADES; i++) {
                ataques[i].ciudad = &ciudades[i];
                ataques[i].nave = &naves[i];

                if (sem_init(&ataques[i].s_ataque, 0, 0)) {
                        perror("Error al iniciar sem_t s_ataque.");
                        return EXIT_FAILURE;
                }

                pthread_create(&t_naves[i], NULL, naves_destructoras,
                               &ataques[i]);
                pthread_create(&t_ciudades[i], NULL, defensa_ciudades,
                               &ataques[i]);
        }

        for (int i = 0; i < CANT_PRESIDENTES; i++) {
                conversaciones[i].alien = &alien;
                conversaciones[i].presidente = &presidentes[i];
                pthread_create(&t_presidentes[i], NULL, charla_con_presidentes,
                               &conversaciones[i]);
        }

        pthread_join(t_comandante, NULL);
        for (int i = 0; i < CANT_PRESIDENTES; i++)
                pthread_join(t_presidentes[i], NULL);
        for (int i = 0; i < CANT_NAVES_CIUDADES; i++) {
                pthread_join(t_naves[i], NULL);
                pthread_join(t_ciudades[i], NULL);
        }

        sem_destroy(&m_charla);
        sem_destroy(&s_fin_charlas);
        sem_destroy(&s_nave_lista);
        sem_destroy(&s_comandante_orden);
        sem_destroy(&s_ciudad_destruida);

        for (int i = 0; i < CANT_NAVES_CIUDADES; i++)
                sem_destroy(&ataques[i].s_ataque);

        return EXIT_SUCCESS;
}
