#include <stdio.h>
#include "primitives.h"

#define BOLD "\x1b[1m"
#define RESET "\x1b[0m"
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"

void hablar_con_comandante_extraterreste(char *presidente, char *alien)
{
        printf("Presidente " BOLD BLUE "%s: " RESET
               "El placer es todo mío, " BOLD RED "Comandante %s\n" RESET,
               presidente, alien);
}

void presentarse_a_lideres_mundiales(char *presidente, char *alien)
{
        printf("Comandante " BOLD RED "%s: " RESET
               "Un placer conocerlo, " BOLD BLUE "Presidente %s\n" RESET,
               alien, presidente);
}

void tomar_posicion_en_mega_ciudad(char *ciudad, char *nave)
{
        printf("Nave " BOLD YELLOW "%s: " RESET
               "he tomado posición en la ciudad " BOLD GREEN "%s." RESET
               " Lista para atacar.\n",
               nave, ciudad);
}

void atacar_megaciudad(char *nave)
{
        printf("Nave " BOLD YELLOW "%s: " RESET
               "Lanzando ataque! Mueran humanos!\n",
               nave);
}

void iniciar_protocolo_defensivo(char *ciudad)
{
        printf("Ciudad " BOLD GREEN "%s: " RESET
               "Estamos bajo asedio! Activen Protocolo Defensivo Anti-X!\n",
               ciudad);
}

void contraatacar_naves(char *ciudad, char *nave)
{
        printf("Ciudad " BOLD GREEN "%s: " RESET
               "Es nuestra oportunidad! Activen Protocolo Ofensivo Xterminate contra la nave " BOLD YELLOW
               "%s" RESET "!\n"
               "... no puede ser... ni un rasguño...\n",
               ciudad, nave);
}

void perder_batalla()
{
        printf("Todas las ciudades han sido destruidas... "
               "La humanidad está acabada.\n");
}
void descender_a_tierra()
{
        printf("La nave nodriza desciende para conquistar la tierra.\n");
}
void abrir_compuertas()
{
        printf("La nave nodriza abre las compuertas. "
               "El ejército alien está listo para conqistar a la humanidad!\n");
}
void abandonar_tierra()
{
        printf("Los aliens están sucumbiendo!\n"
               "El polen del aire ha comenzado a matarlos!\n"
               "El comandante ordena la retirada urgente.\n"
               "La humanidad se ha salvado!\n");
}
