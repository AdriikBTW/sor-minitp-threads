#include <stdio.h>
#include "primitives.h"

void hablar_con_comandante_extraterreste(char *alien)
{
        printf("\n"
               "          _.-\"\"\"\"-._ \n"
               "         /.-......-.\\ \n"
               "        //          \\\\ \n"
               "        ||          || \n"
               "        ||.--    --.||         El placer es todo mío\n"
               "        /`  @ || @  '\\        Comandante %s\n"
               "        \\    (__)    / \n"
               "         |  ,____,  | \n"
               "          \\  `--'  / \n"
               "       _./`'.____.'`\\._ \n"
               "   _.-'  |  \\    /  |  '-._ \n"
               " .'       \\  \\  /  /       '. \n"
               "/          |/`\\/`\\|          \\ \n"
               "\n",
               alien);
}

void presentarse_a_lideres_mundiales(char *presidente)
{
        printf("\n"
               "⠀⠀⠀⠀⢀⣴⣶⠿⠟⠻⠿⢷⣦⣄⠀⠀⠀  \n"
               "⠀⠀⠀⠀⣾⠏⠀⠀⣠⣤⣤⣤⣬⣿⣷⣄⡀  \n"
               "⠀⢀⣀⣸⡿⠀⠀⣼⡟⠁⠀⠀⠀⠀⠀⠙⣷  \n"
               "⢸⡟⠉⣽⡇⠀⠀⣿⡇⠀⠀⠀⠀⠀⠀⢀⣿       Un placer conocerlo\n"
               "⣾⠇⠀⣿⡇⠀⠀⠘⠿⢶⣶⣤⣤⣶⡶⣿⠋       Presidente %s\n"
               "⣿⠂⠀⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⠃  \n"
               "⣿⡆⠀⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⠀  \n"
               "⢿⡇⠀⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣿⠀  \n"
               "⠘⠻⠷⢿⡇⠀⠀⠀⣴⣶⣶⠶⠖⠀⢸⡟⠀  \n"
               "⠀⠀⠀⢸⣇⠀⠀⠀⣿⡇⣿⡄⠀⢀⣿⠇⠀  \n"
               "⠀⠀⠀⠘⣿⣤⣤⣴⡿⠃⠙⠛⠛⠛⠋⠀⠀  \n"
               "\n",
               presidente);
}

void tomar_posicion_en_mega_ciudad(char *ciudad, char *nave)
{
        printf("%s ha tomado posición en %s. Lista para atacar.\n", nave,
               ciudad);
}

void atacar_megaciudad(char *nave)
{
        printf("%s ha iniciado ataque!\n", nave);
}

void iniciar_protocolo_defensivo(char *ciudad)
{
        printf("%s activa Protocolo Defensivo Anti-X!\n", ciudad);
}

void contraatacar_naves(char *ciudad, char *nave)
{
        printf("%s inicia Protocolo Ofensivo Xterminate contra %s!\n"
               "Pero resulta ser ineficaz...\n",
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
        printf("Los aliens están sucumbiendo! "
               "El polen del aire ha comenzado a matarlos! "
               "El comandante ordena la retirada urgente. "
               "La humanidad se ha salvado!\n");
}
