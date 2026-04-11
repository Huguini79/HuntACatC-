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

// vector<Vector2> sprites = {};

int sprites_recogidos = 0;

void Contador() {
    while(true) {
        std::this_thread::sleep_for(1s); // 1000 milisegundos, pongo la unidad s para evitar poner los milisegundos
        contador--;
    }
}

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

    float velocidad = 5.0f;
    Texture2D gato = LoadTexture("assets/gato.jpg");
    Texture2D raton = LoadTexture("assets/raton.jpeg");

    Vector2 PosGato = {100, 100};

    SetTargetFPS(60);

    int x_aleatorio = rand() % VENTANA_ANCHO;
    int y_aleatorio = rand() % VENTANA_ALTO;

system("clear");

    while (!WindowShouldClose() && contador >= 0) {
            UpdateMusicStream(musica);
            stringstream strs;
            strs << contador;
            string temp_str = strs.str();
            char* char_type = (char*) temp_str.c_str();

            stringstream strs2;
            strs2 << sprites_recogidos;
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

            Vector2 SpritePos = {x_aleatorio, y_aleatorio};

            float dx = PosGato.x - SpritePos.x;
            float dy = PosGato.y - SpritePos.y;
            float distancia = sqrt(pow(dx, 2) + pow(dy, 2));

            if (distancia < 40) {
                sprites_recogidos++;

                x_aleatorio = rand() % VENTANA_ANCHO;
                y_aleatorio = rand() % VENTANA_ALTO;
            }

            BeginDrawing();
                DrawText(char_type, 0, 0, 20, RED);
                DrawText("HUNT A CAT - HUGUINI79", 475, 0, 20, BLUE);
                DrawText(char_type_2, VENTANA_ANCHO - 20, 0, 20, BLACK);
                DrawCircle(x_aleatorio, y_aleatorio, 20, RED);
                DrawTextureEx(gato, PosGato, 0.35f, 0.35f, WHITE);
                DrawTextureEx(raton, destino, 0.20f, 0.20f, WHITE);
                ClearBackground(WHITE);
                // DrawText("Objetos recogidos: "+ char_type_2, VENTANA_ANCHO - 30, 0, 20, BLUE);
            EndDrawing();
    }

    UnloadMusicStream(musica);   // Unload music stream buffers from RAM

    CloseAudioDevice();         // Close audio device (music streaming is automatically stopped)

    CloseWindow();

    system("clear");
    cout << "Sprites recogidos: " << sprites_recogidos << endl;

    exit(0);

}