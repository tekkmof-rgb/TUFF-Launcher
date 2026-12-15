#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>

struct Node { Vector3 p; int kind; bool alive=true; };
struct Build { Vector3 p; int kind; int lock=0; bool open=false; };
static float terrain(float x,float z) {
    return 1.7f*sinf(x*0.035f)*cosf(z*0.029f)+1.05f*sinf((x+z)*0.061f)+0.45f*cosf(z*0.11f+x*0.04f);
}
static Color resourceColor(int k) {
    if(k==0) return {102,145,78,255};
    if(k==1) return {118,119,124,255};
    if(k==2) return {148,91,57,255};
    return {218,190,70,255};
}
int main() {
    const int sw=1440, sh=900;
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(sw,sh,"STONEWAKE | Survival Sandbox");
    SetTargetFPS(120);
    DisableCursor();
    Camera3D cam{};
    cam.position={0,5,12}; cam.target={0,4,11}; cam.up={0,1,0}; cam.fovy=75; cam.projection=CAMERA_PERSPECTIVE;
    float yaw=PI, pitch=-0.12f, vy=0; bool grounded=false;
    int wood=0, stone=0, metal=0, sulfur=0;
    std::vector<Node> nodes;
    std::srand(7319);
    for(int i=0;i<165;i++) {
        float x=(float)(std::rand()%520-260), z=(float)(std::rand()%520-260);
        if(fabsf(x)<8 && fabsf(z)<8) continue;
        int k=(i%11==0)?3:(i%7==0)?2:(i%3==0)?1:0;
        nodes.push_back({{x,terrain(x,z),z},k,true});
    }
    std::vector<Build> builds;
    bool codePrompt=false; char code[5]=""; int codeIndex=0;
    while(!WindowShouldClose()) {
        float dt=GetFrameTime();
        if(IsKeyPressed(KEY_ESCAPE)) { if(IsCursorHidden()) EnableCursor(); else DisableCursor(); }
        if(IsCursorHidden()) {
            Vector2 md=GetMouseDelta(); yaw-=md.x*0.0025f; pitch-=md.y*0.0025f;
            pitch=Clamp(pitch,-1.45f,1.45f);
        }
        Vector3 forward={sinf(yaw),0,cosf(yaw)}, right={cosf(yaw),0,-sinf(yaw)};
        Vector3 move={0,0,0};
        if(IsKeyDown(KEY_W)) move=Vector3Add(move,forward);
        if(IsKeyDown(KEY_S)) move=Vector3Subtract(move,forward);
        if(IsKeyDown(KEY_D)) move=Vector3Add(move,right);
        if(IsKeyDown(KEY_A)) move=Vector3Subtract(move,right);
        if(Vector3Length(move)>0) move=Vector3Normalize(move);
        cam.position.x+=move.x*8.0f*dt; cam.position.z+=move.z*8.0f*dt;
        float ground=terrain(cam.position.x,cam.position.z)+1.75f;
        if(IsKeyPressed(KEY_SPACE)&&grounded) { vy=7.0f; grounded=false; }
        vy-=19.0f*dt; cam.position.y+=vy*dt;
        if(cam.position.y<ground) { cam.position.y=ground; vy=0; grounded=true; }
        Vector3 look={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
        cam.target=Vector3Add(cam.position,Vector3Scale(look,1.0f));
        if(IsKeyPressed(KEY_B)) builds.push_back({{roundf(cam.position.x/4)*4,terrain(cam.position.x,cam.position.z)+0.18f,roundf(cam.position.z/4)*4},0,0,false});
        if(IsKeyPressed(KEY_F)) {
            Vector3 p=Vector3Add(cam.position,Vector3Scale(forward,3.2f)); p.y=terrain(p.x,p.z)+1.1f;
            builds.push_back({p,1,0,false});
        }
        if(IsKeyPressed(KEY_L)&&!builds.empty()) {
            for(auto it=builds.rbegin();it!=builds.rend();++it) if(it->kind==1 && Vector3Distance(it->p,cam.position)<5) { it->lock=(it->lock+1)%3; break; }
        }
        if(IsKeyPressed(KEY_E)) {
            bool acted=false;
            for(auto &b:builds) if(b.kind==1 && Vector3Distance(b.p,cam.position)<4.0f) {
                if(b.lock==2) { codePrompt=true; codeIndex=0; code[0]='\0'; }
                else if(b.lock==1) { /* key-locked prototype: press E again after switching lock mode */ }
                else b.open=!b.open;
                acted=true; break;
            }
            if(!acted) {
                int best=-1; float bd=4.2f;
                for(int i=0;i<(int)nodes.size();i++) if(nodes[i].alive) {
                    float d=Vector3Distance(cam.position,nodes[i].p);
                    if(d<bd) { bd=d; best=i; }
                }
                if(best>=0) {
                    Node &n=nodes[best]; int amount=(n.kind==0)?25:12;
                    if(n.kind==0) wood+=amount; else if(n.kind==1) stone+=amount; else if(n.kind==2) metal+=amount; else sulfur+=amount;
                    n.alive=false;
                }
            }
        }
        BeginDrawing(); ClearBackground({115,169,207,255});
        BeginMode3D(cam);
        DrawPlane({0,-1.4f,0},{1000,1000},{67,116,151,255});
        const int grid=42; const float step=8;
        for(int x=-grid;x<grid;x++) for(int z=-grid;z<grid;z++) {
            float wx=x*step,wz=z*step;
            Vector3 a={wx,terrain(wx,wz),wz}, b={wx+step,terrain(wx+step,wz),wz};
            Vector3 c={wx+step,terrain(wx+step,wz+step),wz+step}, d={wx,terrain(wx,wz+step),wz+step};
            Color col=ColorLerp({62,104,61,255},{111,112,91,255},Clamp((a.y+2.8f)/6.0f,0,1));
            DrawTriangle3D(a,d,b,col); DrawTriangle3D(b,d,c,col);
        }
        for(const auto &n:nodes) if(n.alive) {
            if(n.kind==0) { DrawCylinder({n.p.x,n.p.y+1.1f,n.p.z},0.22f,0.3f,2.2f,7,{91,65,43,255}); DrawSphere({n.p.x,n.p.y+2.65f,n.p.z},1.25f,{47,104,57,255}); DrawSphere({n.p.x+0.65f,n.p.y+2.35f,n.p.z+0.3f},0.85f,{56,119,62,255}); }
            else { DrawSphere({n.p.x,n.p.y+0.55f,n.p.z},0.72f,resourceColor(n.kind)); DrawSphere({n.p.x+0.35f,n.p.y+0.35f,n.p.z-0.2f},0.42f,ColorLerp(resourceColor(n.kind),BLACK,0.18f)); }
        }
        for(const auto &b:builds) {
            if(b.kind==0) DrawCube({b.p.x,b.p.y,b.p.z},4,0.35f,4,{143,111,76,255});
            else {
                DrawCube({b.p.x,b.p.y+1.15f,b.p.z},0.22f,2.3f,0.22f,{111,77,48,255});
                DrawCube({b.p.x+1.7f,b.p.y+1.15f,b.p.z},0.22f,2.3f,0.22f,{111,77,48,255});
                DrawCube({b.p.x,b.p.y+2.25f,b.p.z},3.6f,0.22f,0.22f,{111,77,48,255});
                DrawCube({b.p.x+(b.open?1.35f:0),b.p.y+1.05f+(b.open?0.25f:0),b.p.z+0.12f},1.45f,2.05f,0.16f,{126,83,48,255});
                DrawSphere({b.p.x+0.5f,b.p.y+1.1f,b.p.z+0.25f},0.09f,GOLD);
            }
        }
        EndMode3D();
        DrawRectangle(22,20,390,116,{12,17,22,205});
        DrawText("STONEWAKE  |  SURVIVAL SANDBOX",38,34,20,RAYWHITE);
        DrawText(TextFormat("WOOD %d   STONE %d   METAL %d   SULFUR %d",wood,stone,metal,sulfur),38,69,17,{224,231,222,255});
        DrawText("WASD move  |  Mouse look  |  SPACE jump  |  E gather / door",24,sh-58,17,RAYWHITE);
        DrawText("B foundation  |  F door  |  L cycle lock  |  ESC cursor",24,sh-32,17,RAYWHITE);
        DrawCircle(sw/2,sh/2,3,RAYWHITE); DrawLine(sw/2-9,sh/2,sw/2+9,sh/2,WHITE); DrawLine(sw/2,sh/2-9,sw/2,sh/2+9,WHITE);
        if(codePrompt) { DrawRectangle(sw/2-170,sh/2-65,340,130,{10,14,20,240}); DrawText("CODE LOCK (prototype)",sw/2-135,sh/2-42,20,RAYWHITE); DrawText("Numeric keypad integration planned",sw/2-145,sh/2,15,LIGHTGRAY); if(IsKeyPressed(KEY_ENTER)||IsKeyPressed(KEY_ESCAPE)) codePrompt=false; }
        DrawFPS(sw-90,20);
        EndDrawing();
    }
    CloseWindow(); return 0;
}
