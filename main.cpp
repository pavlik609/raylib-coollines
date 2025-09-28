#include <vector>
#include <math.h>
#include "include/engine/random.h"
#include "include/external/raylib/raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "include/external/raylib/raygui.h"
#include "include/external/raylib/raymath.h"

class point {
public:
    Vector2 pos;
    Vector2 vel;
};


int main (int argc, char *argv[]) {
    InitWindow(400, 400, "raylib - [ cool lines ]");

    std::vector<point> points;

    float border_max = 500;
    float border_mix = -100;
    float border_may = 500;
    float border_miy = -100;

    float distance = 100;

    for(int i=0; i<100;i++){
        points.push_back(point{{G_RAND.GetFloat(0, 400),G_RAND.GetFloat(0, 400)},{G_RAND.GetFloat(-60, 60),G_RAND.GetFloat(-60, 60)}});
        points.push_back(point{{G_RAND.GetFloat(0, 400),G_RAND.GetFloat(0, 400)},{G_RAND.GetFloat(-60, 60),G_RAND.GetFloat(-60, 60)}});
    }

    while(!WindowShouldClose()){
        float deltatime = GetFrameTime();
        BeginDrawing();
        
        ClearBackground(BLACK);

        GuiSlider({10,10,120,10}, NULL, NULL, &distance, 1, 200);

        int idx = 0;
        for(point& p : points){

            p.pos = Vector2Add(p.pos, Vector2Scale(p.vel, deltatime));
            
            int best_point = -1;
            float best_distance = pow(10,7);
            
            std::vector<int> idxes;
            int idx2 = 0;
            for(point p2 : points){
                if(Vector2Distance(p.pos,p2.pos) <= distance){
                    idxes.push_back(idx2);
                }
                idx2++;
            }
            int idxidx = 0;
            for(int line_idx : idxes){
                float light = (idxidx+1.0f)/idxes.size();
                Color c = {(unsigned char)(light*255),(unsigned char)(light*255),(unsigned char)(light*255),255};
                DrawLineV(p.pos,points[line_idx].pos,c);
                idxidx++;
            }

            if(p.pos.x < border_mix){
                p.pos.x = border_max;
            }
            if(p.pos.y < border_miy){
                p.pos.y = border_may;
            }
            if(p.pos.x > border_max){
                p.pos.x = border_mix;
            }
            if(p.pos.y > border_may){
                p.pos.y = border_miy;
            }
            idx++;
        }

        EndDrawing();
    }
    return 0;
}
