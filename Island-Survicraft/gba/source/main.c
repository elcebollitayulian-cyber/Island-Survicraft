#include <gba_console.h>
#include <gba_video.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include <gba_input.h>
#include <stdio.h>

typedef enum {
    MENU_TITULO,         // Logotipo arriba + "Press Start" debajo (avanza con A)
    MENU_PRINCIPAL,      // Arriba: "Selecciona una Partida" + 5 ranuras | Abajo: Copiar/Borrar
    MENU_NOTA_INICIO,
    JUGANDO,             // Pantalla única con HUD adaptado
    MENU_START,          // START: Continuar, Inventario, Construcción, Selección de Islas, Guardar, Salir
    MENU_INVENTARIO,     // Submenú: Mochila / Objetos
    MENU_CONSTRUCCION,   // Submenú: Crafteo y Construcción (Casa, Cama, Internet, Armas)
    MENU_ISLAS,          // Submenú: Las 5 islas de GBA + Confirmación Sí/No
    MENU_MUERTE          // Arriba: HAS MUERTO | Abajo: 2 opciones (Reaparecer / Salir)
} EstadoJuego;

// 3 Islas originales + 2 Islas exclusivas de GBA (Sin Barriland, Himaland ni Mall)
const char* nombresIslasGBA[5] = {
    "El Hogar",
    "City Island",
    "Zombieland",
    "Festipark [GBA]",
    "Isla de lo Mas Alto [GBA]"
};

const char* opcionesStart[6] = {
    "Continuar",
    "Inventario",
    "Construccion",
    "Seleccion de Islas",
    "Guardar partida",
    "Salir al menu principal"
};

const char* itemsConstruccion[5] = {
    "Arma de defensa",
    "Cama",
    "Pared / Refugio",
    "Antena Internet (Senal)",
    "Ropa"
};

EstadoJuego estadoActual = MENU_TITULO;
int islaActual = 0;
int islaSeleccionada = 0;
bool confirmandoIsla = false;
bool partidaGuardadaAviso = false;

int cursorMenu = 0;
int vida = 100, energia = 100, comida = 100, bebida = 100;
bool linternaEncendida = false;
int framesTotales = 8 * 3600;

int main(void) {
    irqInit();
    irqEnable(IRQ_VBLANK);
    consoleDemoInit();

    while (1) {
        VBlankIntrWait();
        scanKeys();
        u16 kDown = keysDown();
        u16 kHeld = keysHeld();

        iprintf("\x1b[2J"); // Limpiar pantalla GBA (30x20)

        switch (estadoActual) {
            case MENU_TITULO:
                // Logotipo en la parte superior y "Press Start" adaptado justo debajo
                iprintf("\x1b[5;6HISLAND SURVICRAFT");
                iprintf("\x1b[8;9HPress Start");
                if (kDown & KEY_A) {
                    cursorMenu = 0;
                    estadoActual = MENU_PRINCIPAL;
                }
                break;

            case MENU_PRINCIPAL:
                iprintf("\x1b[1;4HSelecciona una Partida");
                for (int i = 0; i < 5; i++) {
                    iprintf("\x1b[%d;4H%s Partida %d [Vacia]", 4 + (i * 2), (cursorMenu == i) ? ">" : " ", i + 1);
                }
                iprintf("\x1b[17;3H[Copiar]        [Borrar]");
                if (kDown & KEY_DOWN) cursorMenu = (cursorMenu + 1) % 5;
                if (kDown & KEY_UP) cursorMenu = (cursorMenu + 4) % 5;
                if (kDown & KEY_A) {
                    estadoActual = MENU_NOTA_INICIO;
                }
                break;

            case MENU_NOTA_INICIO:
                iprintf("\x1b[1;1HEstoy Perdido en una isla");
                iprintf("\x1b[2;1HDesierta, Podria Construir");
                iprintf("\x1b[3;1Huna Casa, Buscar Cosas,");
                iprintf("\x1b[4;1HRopa, Comida, Bebida y agua");
                iprintf("\x1b[5;1Hy Construir cama e internet.");
                iprintf("\x1b[7;1HManos a la Obra!");
                iprintf("\x1b[16;9H[ Pulsar A ]");
                if (kDown & KEY_A) {
                    islaActual = 0;
                    estadoActual = JUGANDO;
                }
                break;

            case JUGANDO:
                framesTotales = (framesTotales + 1) % (24 * 3600);
                int hora = framesTotales / 3600;

                if ((kHeld & KEY_B) && energia > 0 && (framesTotales % 15 == 0)) energia--;
                if (kDown & KEY_SELECT) linternaEncendida = !linternaEncendida;
                if (kDown & KEY_START) {
                    cursorMenu = 0;
                    partidaGuardadaAviso = false;
                    estadoActual = MENU_START;
                }

                // HUD adaptado a una sola pantalla GBA
                iprintf("\x1b[0;0H%s (%02d:00)", nombresIslasGBA[islaActual], hora);
                iprintf("\x1b[1;0HVID:%d ENE:%d COM:%d BEB:%d", vida, energia, comida, bebida);
                iprintf("\x1b[17;0HLuz(SEL):%s", linternaEncendida ? "ON" : "OFF");
                iprintf("\x1b[18;0H[START: Menu de Opciones]");
                break;

            case MENU_START:
                iprintf("\x1b[1;4H=== MENU DE OPCIONES ===");
                for (int i = 0; i < 6; i++) {
                    iprintf("\x1b[%d;3H%s %s", 3 + (i * 2), (cursorMenu == i) ? ">" : " ", opcionesStart[i]);
                }

                if (partidaGuardadaAviso) {
                    iprintf("\x1b[16;4H* Partida guardada! *");
                }

                iprintf("\x1b[18;2H[A: Elegir] [B/START: Volver]");

                if (kDown & KEY_DOWN) {
                    cursorMenu = (cursorMenu + 1) % 6;
                    partidaGuardadaAviso = false;
                }
                if (kDown & KEY_UP) {
                    cursorMenu = (cursorMenu + 5) % 6;
                    partidaGuardadaAviso = false;
                }

                if (kDown & KEY_A) {
                    if (cursorMenu == 0) {
                        // Continuar
                        estadoActual = JUGANDO;
                    } else if (cursorMenu == 1) {
                        // Inventario
                        cursorMenu = 0;
                        estadoActual = MENU_INVENTARIO;
                    } else if (cursorMenu == 2) {
                        // Construcción
                        cursorMenu = 0;
                        estadoActual = MENU_CONSTRUCCION;
                    } else if (cursorMenu == 3) {
                        // Selección de Islas
                        islaSeleccionada = islaActual;
                        confirmandoIsla = false;
                        estadoActual = MENU_ISLAS;
                    } else if (cursorMenu == 4) {
                        // Guardar partida
                        partidaGuardadaAviso = true;
                    } else if (cursorMenu == 5) {
                        // Salir al menú principal
                        cursorMenu = 0;
                        estadoActual = MENU_PRINCIPAL;
                    }
                }

                if ((kDown & KEY_B) || (kDown & KEY_START)) {
                    estadoActual = JUGANDO;
                }
                break;

            case MENU_INVENTARIO:
                iprintf("\x1b[1;6H=== INVENTARIO ===");
                iprintf("\x1b[4;3H- Linterna Infinita [Equipada]");
                iprintf("\x1b[6;3H- Mochila (Vacia)");
                iprintf("\x1b[18;6H[Pulsa B para volver]");
                if (kDown & KEY_B) {
                    cursorMenu = 1;
                    estadoActual = MENU_START;
                }
                break;

            case MENU_CONSTRUCCION:
                iprintf("\x1b[1;5H=== CONSTRUCCION ===");
                for (int i = 0; i < 5; i++) {
                    iprintf("\x1b[%d;3H%s %s", 4 + (i * 2), (cursorMenu == i) ? ">" : " ", itemsConstruccion[i]);
                }
                iprintf("\x1b[18;3H[A: Crear]  [B: Volver]");
                if (kDown & KEY_DOWN) cursorMenu = (cursorMenu + 1) % 5;
                if (kDown & KEY_UP) cursorMenu = (cursorMenu + 4) % 5;
                if (kDown & KEY_B) {
                    cursorMenu = 2;
                    estadoActual = MENU_START;
                }
                break;

            case MENU_ISLAS:
                iprintf("\x1b[1;3H=== SELECCION DE ISLAS ===");
                for (int i = 0; i < 5; i++) {
                    iprintf("\x1b[%d;2H%s %s", 4 + (i * 2), (islaSeleccionada == i) ? ">" : " ", nombresIslasGBA[i]);
                }

                if (!confirmandoIsla) {
                    iprintf("\x1b[18;3H[A: Viajar]  [B: Volver]");
                    if (kDown & KEY_DOWN) islaSeleccionada = (islaSeleccionada + 1) % 5;
                    if (kDown & KEY_UP) islaSeleccionada = (islaSeleccionada + 4) % 5;
                    if (kDown & KEY_A) confirmandoIsla = true;
                    if (kDown & KEY_B) {
                        cursorMenu = 3;
                        estadoActual = MENU_START;
                    }
                } else {
                    iprintf("\x1b[15;3HQuieres ir a la isla?");
                    iprintf("\x1b[17;5H[A: Si]      [B: No]");
                    if (kDown & KEY_A) {
                        islaActual = islaSeleccionada;
                        confirmandoIsla = false;
                        estadoActual = JUGANDO;
                    }
                    if (kDown & KEY_B) {
                        confirmandoIsla = false;
                    }
                }
                break;

            case MENU_MUERTE:
                iprintf("\x1b[3;9HHAS MUERTO");
                iprintf("\x1b[6;2HTu mochila se quedo en el");
                iprintf("\x1b[7;5Hlugar de la muerte.");
                iprintf("\x1b[16;2H%s Reaparecer   %s Salir",
                        (cursorMenu == 0) ? ">" : " ",
                        (cursorMenu == 1) ? ">" : " ");
                if (kDown & KEY_LEFT || kDown & KEY_RIGHT) cursorMenu = 1 - cursorMenu;
                if (kDown & KEY_A) {
                    if (cursorMenu == 0) {
                        vida = 100;
                        estadoActual = JUGANDO;
                    } else {
                        cursorMenu = 0;
                        estadoActual = MENU_PRINCIPAL;
                    }
                }
                break;
        }
    }
    return 0;
}
