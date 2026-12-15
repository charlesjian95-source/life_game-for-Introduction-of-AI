#include "game.h"
#include "life_map.h" 
#include <raylib.h>
#include <string>
int user_path = 20;

/*======================gamePage1設計======================*/
void gamePage1(int mapp[][map_width],int mapp2[][map_width],int &user_x , int &user_y,int &time_stop , bool doubleMode , int placeColor , int mode){
    time_stop = -1;
    std::string color;
    int gen_num =0;
    bool iter_lock = 0;
    while(!WindowShouldClose()){
        if(time_stop != -1 || iter_lock==1){gen_num ++;}
        if(placeColor == 0){color = "RED";}
        else if(placeColor == 1){color = "BLUE";}
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("up/down/left/right:move",300,100,20 , WHITE);
        DrawText("L-ctrl:Stop time",300,120,20 , WHITE);
        DrawText("Spcae:create(only work when time stop)",300,140,20 , WHITE);
        DrawText("Q:Back to menu",300,160,20 , WHITE);
        DrawText("L-ALT:Delete life",300,180,20 , WHITE);
        //DrawText("In fact,If you create life when time moving.It will die immeditely",300,200,20 , WHITE);
        DrawText("N:Run an iteration" , 300 , 200 , 20 , WHITE);
        DrawText("R:Restart this map",300 ,220, 20, WHITE );
        DrawText(TextFormat("Generation num: %d" , gen_num) , 300 , 240 , 20 , WHITE);
        if(doubleMode){DrawText(("1,2 can choose the color you place   Current color:"+color).c_str() ,300 , 260 , 20 , WHITE);}
        if(time_stop == 1 || iter_lock == 1){
            iter_lock = 0;
            if(!doubleMode){nextGen(mapp);}
            else{nextGen(mapp,mapp2);}
        }
        else{DrawText("TIME STOP!", 450,550 , 50, DARKGREEN);}
        for(int i=1; i<map_width-1; i++){ //接替showMap() 輸出地圖
            for(int j=1; j<map_height-1; j++){
                if(mapp[i][j]==1){
                    DrawRectangle(j*cell_size,i*cell_size,cell_size-5,cell_size-5,RED);
                }
                if(mapp2[i][j]==1 && doubleMode){
                    DrawRectangle(j*cell_size,i*cell_size,cell_size-5,cell_size-5,BLUE);
                }
            }
        }
        /*按鍵判斷*/
        if(IsKeyPressed(KEY_RIGHT)&&user_x+2*user_path <=x) user_x+=user_path;
        if(IsKeyPressed(KEY_LEFT)&&user_x-user_path >=0) user_x-=user_path;
        if(IsKeyPressed(KEY_DOWN)&&user_y + 2*user_path <=y) user_y+=user_path;
        if(IsKeyPressed(KEY_UP)&&user_y - user_path >=0) user_y-=user_path;
        if(IsKeyPressed(KEY_SPACE) && time_stop == -1 && placeColor == 0 && (!doubleMode||mapp2[user_y / cell_size][user_x / cell_size]==0)) mapp[user_y / cell_size][user_x / cell_size] = 1;
        if(IsKeyPressed(KEY_SPACE) && time_stop == -1 && placeColor == 1 && (mapp[user_y / cell_size][user_x / cell_size]==0)) mapp2[user_y / cell_size][user_x / cell_size] = 1;
        if(IsKeyPressed(KEY_LEFT_ALT)){ mapp[user_y / cell_size][user_x / cell_size] = 0;mapp2[user_y / cell_size][user_x / cell_size] = 0;}
        if(IsKeyPressed(KEY_LEFT_CONTROL)) time_stop *=-1;
        if(IsKeyPressed(KEY_Q)){EndDrawing();break;}
        if(IsKeyPressed(KEY_ONE) && doubleMode){placeColor = 0;}
        if(IsKeyPressed(KEY_TWO)&& doubleMode){placeColor = 1;}
        if(IsKeyPressed(KEY_N)){iter_lock = 1;}
        if(IsKeyPressed(KEY_R)){if(!doubleMode){initMode(mapp , mode);}else{initMode(mapp , mapp2 , mode);}time_stop = -1 ; gen_num = 0; iter_lock =0;}
        if(placeColor == 1 && doubleMode){DrawRectangle(user_x,user_y,cell_size-5,cell_size-5,BLUE);}
        if(placeColor == 0 && doubleMode){DrawRectangle(user_x,user_y,cell_size-5,cell_size-5,RED);}
        if(!doubleMode){DrawRectangle(user_x,user_y,cell_size-5,cell_size-5,BLUE);}
        
        EndDrawing();
    }   
}

