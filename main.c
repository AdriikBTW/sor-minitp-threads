#include <stdio.h>
#include <stdlib.h>
#include "primitives.h"

#define CANT_PRESIDENTES 10

int main(void)
{
        char *alien_nombre = "Zyrrak’thuun";
        char *presidentes_nombres[] = { "Donald Trump",
                                        "Xi Jinping",
                                        "Vladimir Putin",
                                        "Emmanuel Macron",
                                        "Luiz Inácio Lula da Silva",
                                        "Droupadi Murmu",
                                        "Prabowo Subianto",
                                        "Bola Tinubu",
                                        "Claudia Sheinbaum",
                                        "Javier Milei" };

        for (int i = 0; i < CANT_PRESIDENTES; i++) {
                hablar_con_comandante_extraterreste(presidentes_nombres[i],
                                                    alien_nombre);
                presentarse_a_lideres_mundiales(presidentes_nombres[i]);
        }

        return EXIT_SUCCESS;
}
