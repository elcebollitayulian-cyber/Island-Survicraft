#include <nds.h>
#include <stdio.h>

typedef enum {
    MENU_TITULO,
    MENU_PRINCIPAL,
    MENU_NOTA_INICIO,
    JUGANDO,
    MENU_PAUSA,
    MENU_ISLAS,
    MENU_MUERTE
} EstadoJuego;

typedef enum {
    ISLA_EL_HOGAR = 0,
    ISLA_CITY,
    ISLA_ZOMBIELAND,
    ISLA_BARRILAND,
    ISLA_HIMALAND,
    ISLA_MALL
} IslaID;

const char* nombresIslas[6] = {
    "El Hogar",
    "City Island",
    "Zombieland",
    "Barriland",
    "Himaland",
    "Mall"
};

EstadoJuego estadoActual = MENU_TITULO;
IslaID islaActual = ISLA_EL_HOGAR;

int vida = 100;
int energia = 100;
int comida = 100;
int bebida = 100;
bool linternaEncendida = false;

int framesTotales = 8 * 3600;

void actualizarReloj() {
    framesTotales++;
    if (framesTotales >= 24 * 3600) {
        framesTotales = 0;
    }
}

int obtenerHoraJuego() {
    return framesTotales / 3600;
}

int main(void) {
    videoSetMode(MODE_0_3D);
    videoSetModeSub(MODE_0_2D);
    vramSetBankA(VRAM_A_TEXTURE);
    vramSetBankC(VRAM_C_SUB_BG);

    glInit();
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_ANTIALIAS);

    consoleDemoInit();

    touchPosition touch;

    while(1) {
        scanKeys();
        uint32 keysDown = keysDown();
        uint32 keysHeld = keysHeld();
        touchRead(&touch);

        consoleClear();

        switch (estadoActual) {
            case MENU_TITULO:
                iprintf("\x1b[2;6H=== ISLAND SURVICRAFT ===");
                iprintf("\x1b[10;8HToca A o la pantalla");
                iprintf("\x1b[12;10H[ PRESS START ]");
                if ((keysDown & KEY_A) || (keysDown & KEY_TOUCH)) {
                    estadoActual = MENU_PRINCIPAL;
                }
                break;

            case MENU_PRINCIPAL:
                iprintf("\x1b[1;2HMENU PRINCIPAL (5 Partidas)");
                iprintf("\x1b[4;2H> Partida 1 [Vacia]");
                iprintf("\x1b[6;2H  Partida 2 [Vacia]");
                iprintf("\x1b[15;2H[Copiar]   [Borrar]");
                iprintf("\x1b[18;2HPulsa A para iniciar Partida 1");
                if (keysDown & KEY_A) {
                    estadoActual = MENU_NOTA_INICIO;
                }
                break;

            case MENU_NOTA_INICIO:
                iprintf("\x1b[1;1HEstoy Perdido en una isla");
                iprintf("\x1b[2;1HDesierta, Podria Construir");
                iprintf("\x1b[3;1Huna Casa, Buscar Cosas,");
                iprintf("\x1b[4;1HRopa, Comida, Bebida y agua...");
                iprintf("\x1b[6;1HHe visto 5 islas lejanas.");
                iprintf("\x1b[8;1HManos a la Obra!");
                iprintf("\x1b[15;10H[ Tocar A ]");
                if (keysDown & KEY_A) {
                    islaActual = ISLA_EL_HOGAR;
                    estadoActual = JUGANDO;
                }
                break;

            case JUGANDO:
                actualizarReloj();

                if (keysHeld & KEY_B) {
                    if (energia > 0 && (framesTotales % 15 == 0)) energia--;
                }
                if (keysDown & KEY_X) {
                    linternaEncendida = !linternaEncendida;
                }
                if (keysDown & KEY_Y) {
                }
                if (keysDown & KEY_START) {
                    estadoActual = MENU_PAUSA;
                }
                if (keysDown & KEY_SELECT) {
                    estadoActual = MENU_ISLAS;
                }

                iprintf("\x1b[1;1HIsla: %s | Hora: %02d:00", nombresIslas[islaActual], obtenerHoraJuego());
                iprintf("\x1b[3;1HVida:    %d/100", vida);
                iprintf("\x1b[4;1HEnergia: %d/100", energia);
                iprintf("\x1b[5;1HComida:  %d/100", comida);
                iprintf("\x1b[6;1HBebida:  %d/100", bebida);
                iprintf("\x1b[8;1HLinterna (X): %s", linternaEncendida ? "ENCENDIDA" : "APAGADA");
                iprintf("\x1b[12;1H[MOCHILA / CONSTRUIR (Tactil)]");
                break;

            case MENU_PAUSA:
                iprintf("\x1b[4;10H=== PAUSA ===");
                iprintf("\x1b[8;8H- Guardar partida");
                iprintf("\x1b[10;8H- Salir al menu");
                iprintf("\x1b[12;8H- Continuar (START)");
                if (keysDown & KEY_START) {
                    estadoActual = JUGANDO;
                }
                break;

            case MENU_ISLAS:
                iprintf("\x1b[1;4HSELECCIONA UNA ISLA:");
                for(int i = 0; i < 6; i++) {
                    iprintf("\x1b[%d;4H%d. %s", 4 + (i*2), i+1, nombresIslas[i]);
                }
                iprintf("\x1b[18;2H(Pulsa B para volver)");
                if (keysDown & KEY_B) {
                    estadoActual = JUGANDO;
                }
                break;

            case MENU_MUERTE:
                iprintf("\x1b[5;10HHAS MUERTO");
                iprintf("\x1b[7;2HTu mochila se quedo en el");
                iprintf("\x1b[8;2Hlugar de la muerte.");
                iprintf("\x1b[14;6H[ Reaparecer (A) ]");
                if (keysDown & KEY_A) {
                    vida = 100;
                    estadoActual = JUGANDO;
                }
                break;
        }

        glFlush(0);
        swiWaitForVBlank();
    }

    return 0;
}
