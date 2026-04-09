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

struct conversacion {
        struct alien *alien;
        struct presidente *presidente;
};

sem_t m_charla;
sem_t s_fin_charlas;
sem_t s_ataque_listo;
sem_t s_ataque_lanzar;
sem_t s_comandante_orden;

void *charla_con_presidentes(void *arg)
{
        struct conversacion *conversacion = (struct conversacion *)arg;

        sem_wait(&m_charla);
        static int i = 0;
        /* printf("\x1b[H\x1b[2J"); */
        presentarse_a_lideres_mundiales(conversacion->presidente->nombre);
        printf("\n"
               "⠀⠀⠀⠀⠀⠀⠀⠀⠀⡠⠤⠐⠒⠂⠤⢄⡀⠀⠀⠀⠀   |\n"
               "⠀⠀⠀⠀⠀⠀⡠⠖⠁⠀⠀⠀⠀⠀⠁⠢⡈⠲⣄⠀⠀   |\n"
               "⠀⠀⠀⠀⠀⡜⠁⠀⢀⠁⠀⠀⠈⢁⠀⠔⠀⠄⠈⢦⠀   |                   _.-\"\"\"\"-._\n"
               "⠀⠀⠀⠀⠀⠁⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠈⡄   |                  /.-......-.\\\n"
               "⠀⠀⠀⠀⠀⣦⡇⠀⠀⠀⠀⡀⡀⠀⠀⠀⠀⠀⢸⣴⠁   |                 //          \\\\\n"
               "⠀⠀⠀⠀⠀⢹⡧⠄⠀⠀⢉⠐⠒⠀⡉⠁⠀⠢⢼⡇⠀   |                 ||          ||\n"
               "⠀⠀⠀⠀⠀⢸⢸⣟⠛⣿⣦⠑⠀⠊⣴⠿⣿⣿⡏⡇⠀   |                 ||.--    --.||\n"
               "⠀⠀⠀⠀⠀⠘⢮⢻⣿⣿⣿⡇⠀⢸⣿⣾⣿⣟⡴⠁⠀   |                 /`  @ || @  '\\\n"
               "⡤⠄⠀⡖⢢⠀⠈⢳⡈⠙⠛⢁⠀⡈⠛⠋⣁⡞⠁⠀⠀   |                 \\    (__)    /\n"
               "⠱⡸⡀⡕⡎⠀⠀⠀⠳⣄⠀⠉⠀⠉⠀⣠⠟⠀⠀⠀⠀   |                  |  ,____,  |\n"
               "⠀⢣⢣⡇⡇⠀⠀⠀⠀⠈⢧⡀⠒⢈⡼⠁⠀⠀⠀⠀⠀   |                   \\  `--'  /\n"
               "⢴⢺⣃⡒⠣⡀⠀⠀⠀⠀⠸⣿⠲⣿⠇⠀⠀⠀⠀⠀⠀   |                _./`'.____.'`\\._\n"
               "⠈⠣⡹⠉⢀⠃⠀⢀⣀⡠⠜⡙⣀⢛⠣⢄⣀⡀⠀⠀⠀   |            _.-'  |  \\    /  |  '-._\n"
               "⠀⠀⠑⡏⣹⠀⢸⠇⢀⠀⠉⠀⣀⠀⠁⠀⡄⠸⡆⠀⠀   |          .'       \\  \\  /  /       '.\n"
               "⠀⠀⠀⢁⠀⢇⡸⢀⣨⡀⠀⠀⢀⠀⠀⢀⣅⠀⡇⠀⠀   |         /          |/`\\/`\\|          \\\n"
               "⠀⠀⠀⠸⡀⠈⠇⣸⠏⣇⠀⠀⠤⠀⠀⣸⡇⠀⠀⠀⠀   |\n"
               "⠀⠀⠀⠀⣿⡀⢨⡟⠀⡗⠀⠀⢀⠀⠀⢺⡇⠀⠇⠀⠀   |\n"
               "⠀⠀⠀⠀⠈⠺⡽⠁⠀⠧⠬⠤⠤⠄⠄⠸⢇⣄⠇⠀⠀   |\n"
               "\n");
        hablar_con_comandante_extraterreste(conversacion->alien->nombre);
        i++;
        sleep(1);
        sem_post(&m_charla);
        sem_post(&s_fin_charlas);

        pthread_exit(NULL);
}

void *naves_destructoras(void *arg)
{
        sleep(1);
        tomar_posicion_en_mega_ciudad();
        sem_post(&s_ataque_listo);
        sem_wait(&s_comandante_orden);
        atacar_megaciudad();

        pthread_exit(NULL);
}

void *comandante_actividad(void *arg)
{
        for (int i = 0; i < CANT_PRESIDENTES; i++)
                sem_wait(&s_fin_charlas);

        for (int i = 0; i < CANT_NAVES_CIUDADES; i++)
                sem_wait(&s_ataque_listo);

        for (int i = 0; i < CANT_NAVES_CIUDADES; i++)
                sem_post(&s_comandante_orden);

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

        if (sem_init(&s_ataque_listo, 0, 0)) {
                perror("Error al iniciar sem_t s_ataque_listo.");
                exit(EXIT_FAILURE);
        }

        if (sem_init(&s_ataque_lanzar, 0, 0)) {
                perror("Error al iniciar sem_t s_ataque_lanzar.");
                exit(EXIT_FAILURE);
        }
}

int main(void)
{
        pthread_t t_presidentes[CANT_PRESIDENTES];
        pthread_t t_comandante;
        pthread_t t_naves[CANT_NAVES_CIUDADES];
        struct conversacion conversaciones[CANT_PRESIDENTES];
        struct alien alien = { .nombre = "Zyrrak'thuun" };
        struct presidente presidentes[CANT_PRESIDENTES] = {
                { "Donald Trump" },      { "Xi Jinping" },
                { "Vladimir Putin" },    { "Emmanuel Macron" },
                { "Lula da Silva" },     { "Droupadi Murmu" },
                { "Prabowo Subianto" },  { "Bola Tinubu" },
                { "Claudia Sheinbaum" }, { "Javier Milei" }
        };

        inicializar_semaforos();

        pthread_create(&t_comandante, NULL, comandante_actividad, NULL);
        for (int i = 0; i < CANT_NAVES_CIUDADES; i++)
                pthread_create(&t_naves[i], NULL, naves_destructoras, NULL);
        for (int i = 0; i < CANT_PRESIDENTES; i++) {
                conversaciones[i].alien = &alien;
                conversaciones[i].presidente = &presidentes[i];
                pthread_create(&t_presidentes[i], NULL, charla_con_presidentes,
                               &conversaciones[i]);
        }

        pthread_join(t_comandante, NULL);
        for (int i = 0; i < CANT_PRESIDENTES; i++)
                pthread_join(t_presidentes[i], NULL);
        for (int i = 0; i < CANT_NAVES_CIUDADES; i++)
                pthread_join(t_naves[i], NULL);

        sem_destroy(&m_charla);
        sem_destroy(&s_fin_charlas);
        sem_destroy(&s_ataque_listo);
        sem_destroy(&s_ataque_lanzar);
        sem_destroy(&s_comandante_orden);

        return EXIT_SUCCESS;
}
