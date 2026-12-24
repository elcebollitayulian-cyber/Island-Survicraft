#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    MENU_TITULO,
    MENU_PRINCIPAL,
    MENU_NOTA_INICIO,
    JUGANDO,
    MENU_PAUSA,
    MENU_ISLAS,
    MENU_MUERTE
} EstadoJuego;

const char* nombresIslas3DS[11] = {
    "1. El Hogar",
    "2. City Island (Abandonada)",
    "3. Zombieland",
    "4. Barriland",
    "5. Himaland",
    "6. Mall",
    "7. Montanotas [EXTRA]",
    "8. Estacion Solar / Volcan [EXTRA]",
    "9. Isla de los Salvajes [EXTRA]",
    "10. La Carretera de la Muerte [EXTRA]",
    "11. City Island (Supervivientes) [EXTRA]"
};

EstadoJuego estadoActual = MENU_TITULO;
int islaActual = 0;

int vida = 100, energia = 100, comida = 100, bebida = 100;
bool linternaEncendida = false;
bool enBanoTorre = false;

int framesTotales = 8 * 3600;

int main(int argc, char* argv[]) {
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, NULL);

    u32 micbuf_size = 0x30000;
    u8* micbuf = linearAlloc(micbuf_size);
    bool micDisponible = R_SUCCEEDED(micInit(micbuf, micbuf_size));

    while (aptMainLoop()) {
        hidScanInput();
        u32 kDown = hidKeysDown();
        u32 kHeld = hidKeysHeld();

        consoleClear();

        switch (estadoActual) {
            case MENU_TITULO:
                printf("\x1b[2;4H=== ISLAND SURVICRAFT ===");
                printf("\x1b[3;6HNintendo 3DS Edition");
                printf("\x1b[10;7HPulsa A o toca pantalla");
                printf("\x1b[12;11H[ PRESS START ]");
                if ((kDown & KEY_A) || (kDown & KEY_TOUCH)) estadoActual = MENU_PRINCIPAL;
                break;

            case MENU_PRINCIPAL:
                printf("\x1b[1;2HMENU PRINCIPAL (5 Partidas)");
                printf("\x1b[4;2H> Partida 1 [Vacia]");
                printf("\x1b[14;2H[Copiar]   [Borrar]");
                printf("\x1b[17;2HPulsa A para iniciar");
                if (kDown & KEY_A) estadoActual = MENU_NOTA_INICIO;
                break;

            case MENU_NOTA_INICIO:
                printf("\x1b[1;1HEstoy Perdido en una isla Desierta,");
                printf("\x1b[2;1HPodria Construir una Casa, Buscar");
                printf("\x1b[3;1HCosas, Ropa, Comida, Bebida y agua");
                printf("\x1b[4;1Hy Construir cama e internet...");
                printf("\x1b[14;11H[ Tocar A ]");
                if (kDown & KEY_A) estadoActual = JUGANDO;
                break;

            case JUGANDO:
                framesTotales = (framesTotales + 1) % (24 * 3600);
                int hora = framesTotales / 3600;

                if ((kHeld & KEY_B) && energia > 0 && (framesTotales % 15 == 0)) energia--;
                if (kDown & KEY_X) linternaEncendida = !linternaEncendida;
                if (kDown & KEY_START) estadoActual = MENU_PAUSA;
                if (kDown & KEY_SELECT) estadoActual = MENU_ISLAS;

                printf("\x1b[1;1H%s", nombresIslas3DS[islaActual]);
                printf("\x1b[2;1HHora: %02d:00 | Mic 3DS: %s", hora, micDisponible ? "LISTO" : "OFF");
                printf("\x1b[4;1HVida: %d | Energia: %d", vida, energia);
                printf("\x1b[5;1HComida: %d | Bebida: %d", comida, bebida);
                printf("\x1b[7;1HLinterna (X): %s", linternaEncendida ? "ON" : "OFF");
                printf("\x1b[10;1H[SELECT: 11 Islas] [START: Pausa]");
                break;

            case MENU_PAUSA:
                printf("\x1b[4;10H=== PAUSA 3DS ===");
                printf("\x1b[8;8H- Guardar partida");
                printf("\x1b[10;8H- Salir al menu");
                printf("\x1b[12;8H- Continuar (START)");
                if (kDown & KEY_START) estadoActual = JUGANDO;
                break;

            case MENU_ISLAS:
                printf("\x1b[1;2HSELECCIONA ISLA (Cruceta + A):");
                if (kDown & KEY_DOWN) islaActual = (islaActual + 1) % 11;
                if (kDown & KEY_UP) islaActual = (islaActual + 10) % 11;
                for (int i = 0; i < 11; i++) {
                    printf("\x1b[%d;1H%s %s", 3 + i, (i == islaActual) ? ">" : " ", nombresIslas3DS[i]);
                }
                if (kDown & KEY_A || kDown & KEY_B) estadoActual = JUGANDO;
                break;

            case MENU_MUERTE:
                printf("\x1b[5;11HHAS MUERTO");
                printf("\x1b[7;2HTu mochila se quedo en el lugar.");
                printf("\x1b[14;8H[ Reaparecer (A) ]");
                if (kDown & KEY_A) { vida = 100; estadoActual = JUGANDO; }
                break;
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    if (micDisponible) micExit();
    linearFree(micbuf);
    gfxExit();
    return 0;
}
