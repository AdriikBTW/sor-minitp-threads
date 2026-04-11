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

void atacar_megaciudad(char *nave, char *ciudad)
{
        printf("Nave " BOLD YELLOW "%s: " RESET
               "Lanzando ataque a la ciudad " BOLD GREEN "%s" RESET
               "! Mueran humanos!\n",
               nave, ciudad);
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

void perder_batalla(char *comandante)
{
        printf("Comandante " BOLD RED "%s: " RESET
               "Todas las ciudades han sido destruidas. Es nuestra hora!\n",
               comandante);
}
void descender_a_tierra(void)
{
        printf("Desciendan la nave nodriza ahora mismo!\n");
}
void abrir_compuertas(void)
{
        printf("Hemos aterrizado! Abran las compuertas. "
               "ATAQUEN Y CONQUISTEN!!!\n");
}
void abandonar_tierra(void)
{
        printf("MUAHAHAHAHA!!! Esperen... qué es este... \n"
               "ARGHHHH! QUÉ ES ESTE VENENO EN LA ATMÓSFERA!?\n"
               "RETIRADA, AHORA! \n"
               "Malditos humanos, esto no ha acabado. \n"
               "La próxima no tendrán tanta suerte. Esta vez se han salvado.\n");
}
