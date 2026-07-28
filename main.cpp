#include "raylib.h"
void drawcross(int a, int b){
            for(int i = 1; i <= 300; i++){
                DrawCircle(i+(a*300), i+(300*b), 2, RED);
                DrawCircle((a*300)+i, (300*b)-i+300, 2, RED);
            }
}
void drawring(int a, int b){
    DrawRing(
    (Vector2){(300.0f *(a+1))-150, (300.0f *(b+1))-150},
    146,                  
    150,                 
    0,                   
    360,                 
    64,                  
    BLUE
);
}
bool isbuttonpressed(int a, int b){
    Rectangle button = {300.0f*a, 300.0f*b, 300, 300};
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, button);
    if (hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            return 1;
        }
    return 0;
}
bool isbuttonpressednorm(float a, float b){
    Rectangle button = {a, b, 300, 300};
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, button);
    if (hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            return 1;
        }
    return 0;
}
int checkWinner(int a[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        if (a[i][0] != -1 && a[i][0] == a[i][1] && a[i][1] == a[i][2])
            return a[i][0];

        if (a[0][i] != -1 && a[0][i] == a[1][i] && a[1][i] == a[2][i])
            return a[0][i];
    }

    if (a[0][0] != -1 && a[0][0] == a[1][1] && a[1][1] == a[2][2])
        return a[0][0];

    if (a[0][2] != -1 && a[0][2] == a[1][1] && a[1][1] == a[2][0])
        return a[0][2];

    return -1;
}
int play(){
    int a[3][3];
    for(int i = 0; i < 3; i++){
        for(int q = 0; q < 3; q++){
            a[i][q] = -1;
        }
    }
    int schet = 0;
    bool move = 1;
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);
        for(int i = 0; i < 3; i++){
        for(int q = 0; q < 3; q++){
            if(isbuttonpressed(i, q) && move && a[i][q]==-1){a[i][q] = 1;move = 0;schet++;}
            else if(isbuttonpressed(i, q) && !move && a[i][q]==-1){a[i][q] = 0;move = 1;schet++;}
            if(a[i][q]==1){
                drawcross(i, q);
            }
            if(a[i][q]==0){
                drawring(i, q);
            }
        }
    }
        for(int i = 0; i <= 900; i++){
            DrawCircle(i, 300, 2, BLACK);
            DrawCircle(i, 600, 2, BLACK);
            DrawCircle(300, i, 2, BLACK);
            DrawCircle(600, i, 2, BLACK);
        }
        if(checkWinner(a)!=-1){EndDrawing();return checkWinner(a);}
        if(schet==9){EndDrawing();return -1;}
        EndDrawing();
    }
    CloseWindow();
    return -1;
}
int main(){
    InitWindow(900, 900, "Raylib test");
    SetTargetFPS(60);
    int winner = play();
    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(WHITE);
        if(winner==0) DrawText("O won", 300, 50, 100, BLACK);
        else if(winner==1) DrawText("X won", 300, 50, 100, BLACK);
        else DrawText("Draw", 300, 50, 100, BLACK);
        DrawText("Again?", 300, 250, 100, BLACK);
        DrawText("YES", 150, 650, 100, BLACK);
        DrawText("No", 650, 650, 100, BLACK);
        if(isbuttonpressednorm(100, 500)){EndDrawing();winner = play();}
        else if(isbuttonpressednorm(500, 500)){EndDrawing();break;}
        EndDrawing();
    }
    CloseWindow();
    }