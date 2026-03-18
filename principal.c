#include "juego.h"
#include "render.h"
#include "entrada.h"
#include <string.h>

void registrar(Juego *j, char t)
{
    if (t != '\0') j->ultima_tecla = t;
}

int main()
{
    Juego j;
    juego_inicializar(&j);

    while (j.estado != ESTADO_SALIR)
    {
        switch (j.estado)
        {
        case ESTADO_MENU:
        {
            render_menu(&j);
            char t = entrada_leer_tecla();
            registrar(&j, t);

            if (t == '1') { juego_reiniciar_partida(&j); j.estado = ESTADO_JUGANDO; }
            else if (t == '2') j.estado = ESTADO_INSTRUCCIONES;
            else if (t == '3') j.estado = ESTADO_SALIR;
            else strcpy(j.mensaje, "Comando no valido");
        }
        break;

        case ESTADO_JUGANDO:
        {
            render_juego(&j);
            char t = entrada_leer_tecla_con_timeout(200);
            registrar(&j, t);

            if (t == 'p') j.estado = ESTADO_PAUSA;
            else if (t == 'q') j.estado = ESTADO_CONFIRMAR_MENU;
            else if (t == 'w') juego_intentar_mover(&j, 0, -1);
            else if (t == 's') juego_intentar_mover(&j, 0, 1);
            else if (t == 'a') juego_intentar_mover(&j, -1, 0);
            else if (t == 'd') juego_intentar_mover(&j, 1, 0);
            else if (t != '\0') strcpy(j.mensaje, "Comando no valido");
        }
        break;

        case ESTADO_PAUSA:
        {
            render_pausa(&j);
            char t = entrada_leer_tecla();
            if (t == 'p') j.estado = ESTADO_JUGANDO;
            else if (t == 'm') j.estado = ESTADO_CONFIRMAR_MENU;
        }
        break;

        case ESTADO_CONFIRMAR_MENU:
        {
            render_confirmar_menu(&j);
            char t = entrada_leer_tecla();
            if (t == 's') j.estado = ESTADO_MENU;
            else if (t == 'n') j.estado = ESTADO_JUGANDO;
        }
        break;

        case ESTADO_INSTRUCCIONES:
            render_instrucciones(&j);
            if (entrada_leer_tecla() == 'b')
                j.estado = ESTADO_MENU;
            break;

        case ESTADO_VICTORIA:
        {
            render_victoria(&j);
            char t = entrada_leer_tecla();
            if (t == 'r') { juego_reiniciar_partida(&j); j.estado = ESTADO_JUGANDO; }
            else if (t == 'm') j.estado = ESTADO_MENU;
        }
        break;
        }
    }

    return 0;
}