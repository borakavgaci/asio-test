#include "raylib.h"
#include "string"


int main() {
    InitWindow(1600, 900, "Jam Room");
    SetTargetFPS(60);

   float jitter;
   float latency;
    
    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(GetColor(0xb3b3ccFF));

        DrawText((std::string("Jitter: ") + std::to_string(jitter)).c_str(), 50, 50, 24, BLACK);
        DrawText((std::string("Latency: ") + std::to_string(latency)).c_str(), 50, 100, 24, BLACK);
        

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
