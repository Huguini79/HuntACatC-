#include <iostream>
#include <vector>
#include <sstream>
#include <chrono>
#include <thread>
#include <cmath>
#include <unistd.h>
#include "include/raylib.h"

using namespace std;

/* Parámetros de la ventana */
#define VENTANA_ANCHO 1200
#define VENTANA_ALTO 800

int contador = 30;

vector<int> sprites = {};

void Contador() {
    while(true) {
        std::this_thread::sleep_for(1s); // 1000 milisegundos, pongo la unidad s para evitar poner los milisegundos
        contador--;
    }
}

int objetos_recogidos = 0;

int main() {
    thread worker(Contador);
    InitWindow(VENTANA_ANCHO, VENTANA_ALTO, "Hunt a Cat - Huguini79");

    InitAudioDevice();

    HideCursor();

    Music musica = LoadMusicStream("assets/bensound-cute.mp3");
    PlayMusicStream(musica);

    float timePlayed = 0.0f;        // Time played normalized [0.0f..1.0f]
    bool pause = false;             // Music playing paused

    float pan = 0.0f;               // Default audio pan center [-1.0f..1.0f]
    SetMusicPan(musica, pan);

    float volume = 1.0f;            // Default audio volume [0.0f..1.0f]
    SetMusicVolume(musica, volume);

    float velocidad = 3.0f;
    Texture2D gato = LoadTexture("assets/gato.jpg");

    Vector2 PosGato = {100, 100};

    SetTargetFPS(60);

    while (!WindowShouldClose() && contador >= 0) {
            UpdateMusicStream(musica);
            stringstream strs;
            strs << contador;
            string temp_str = strs.str();
            char* char_type = (char*) temp_str.c_str();

            stringstream strs2;
            strs2 << objetos_recogidos;
            string temp_str2 = strs2.str();
            char* char_type_2 = (char*) temp_str2.c_str();

            int RATON_POS_X = GetMouseX();
            int RATON_POS_Y = GetMouseY();

            Vector2 destino = {RATON_POS_X, RATON_POS_Y};

            Vector2 direccion = {
                destino.x - PosGato.x,
                destino.y - PosGato.y
            };

            float magnitud = sqrt(pow(direccion.x, 2) + pow(direccion.y, 2));

            // La magnitud del vector realmente sí da 1 (que eso debe dar cuando se normaliza un vector)
            if (magnitud > 1.0f) {
                direccion.x /= magnitud;
                direccion.y /= magnitud;
            }

            PosGato.x += direccion.x * velocidad;
            PosGato.y += direccion.y * velocidad;

            BeginDrawing();
                ClearBackground(WHITE);
                DrawText(char_type, 0, 0, 20, RED);
                DrawText("HUNT A CAT - HUGUINI79", 475, 0, 20, BLUE);
                DrawTextureEx(gato, PosGato, 0.35f, 0.35f, WHITE);
                ClearBackground(WHITE);
                // DrawText("Objetos recogidos: "+ char_type_2, VENTANA_ANCHO - 30, 0, 20, BLUE);
            EndDrawing();
    }

    UnloadMusicStream(musica);   // Unload music stream buffers from RAM

    CloseAudioDevice();         // Close audio device (music streaming is automatically stopped)

    CloseWindow();

    return 0;

}