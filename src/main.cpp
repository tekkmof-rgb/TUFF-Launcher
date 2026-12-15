#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <cmath>
#include <cstdlib>
#include <algorithm>

struct ResourceNode { Vector3 pos; int type; bool alive=true; };
struct Structure { Vector3 pos; bool door=false; bool open=false; int lock=0; };

static float heightAt(float x,float z) {
    return 1.65f*sinf(x*0.025f)*cosf(z*0.022f)
         + 0.85f*sinf((x+z)*0.043f)
         + 0.32f*cosf(z*0.085f+x*0.031f);
}
static Vector3 normalAt(float x,float z) {
    const float e=0.25f;
    return Vector3Normalize({heightAt(x-e,z)-heightAt(x+e,z),2.0f,
                             heightAt(x,z-e)-heightAt(x,z+e)});
}
static Mesh makeTerrain(int resolution,float size) {
    Mesh m{};
    m.vertexCount=resolution*resolution;
    m.triangleCount=(resolution-1)*(resolution-1)*2;
    m.vertices=(float*)MemAlloc(m.vertexCount*3*sizeof(float));
    m.normals=(float*)MemAlloc(m.vertexCount*3*sizeof(float));
    m.texcoords=(float*)MemAlloc(m.vertexCount*2*sizeof(float));
    m.indices=(unsigned short*)MemAlloc(m.triangleCount*3*sizeof(unsigned short));
    for(int z=0;z<resolution;z++) for(int x=0;x<resolution;x++) {
        int i=z*resolution+x;
        float wx=((float)x/(resolution-1)-0.5f)*size;
        float wz=((float)z/(resolution-1)-0.5f)*size;
        Vector3 n=normalAt(wx,wz);
        m.vertices[i*3]=wx; m.vertices[i*3+1]=heightAt(wx,wz); m.vertices[i*3+2]=wz;
        m.normals[i*3]=n.x; m.normals[i*3+1]=n.y; m.normals[i*3+2]=n.z;
        m.texcoords[i*2]=(float)x/(resolution-1)*24.0f;
        m.texcoords[i*2+1]=(float)z/(resolution-1)*24.0f;
    }
    int t=0;
    for(int z=0;z<resolution-1;z++) for(int x=0;x<resolution-1;x++) {
        unsigned short a=(unsigned short)(z*resolution+x);
        unsigned short b=(unsigned short)(a+1);
        unsigned short c=(unsigned short)(a+resolution);
        unsigned short d=(unsigned short)(c+1);
        m.indices[t++]=a; m.indices[t++]=c; m.indices[t++]=b;
        m.indices[t++]=b; m.indices[t++]=c; m.indices[t++]=d;
    }
    UploadMesh(&m,false);
    return m;
}
static Color nodeColor(int t) {
    if(t==1) return {125,130,133,255};
    if(t==2) return {154,99,61,255};
    return {214,185,69,255};
}
static void drawTree(Vector3 p,float scale) {
    DrawCylinder({p.x,p.y+1.35f*scale,p.z},0.22f*scale,0.15f*scale,2.7f*scale,8,{91,65,43,255});
    DrawCylinder({p.x,p.y+2.35f*scale,p.z},0.0f,1.35f*scale,2.5f*scale,9,{42,91,51,255});
    DrawCylinder({p.x,p.y+3.35f*scale,p.z},0.0f,0.98f*scale,1.9f*scale,9,{49,107,58,255});
    DrawCylinder({p.x,p.y+4.05f*scale,p.z},0.0f,0.62f*scale,1.25f*scale,9,{57,119,63,255});
}
static void drawHands2D(int w,int h) {
    // Camera-locked viewmodel overlay: no world-space drift when looking around.
    const Color sleeve={43,50,45,255}, sleeveHi={72,80,69,255};
    const Color skin={180,127,94,255}, skinHi={207,155,119,255}, crease={125,82,61,255};
    DrawTriangle({w*0.24f,(float)h},{w*0.395f,h*0.77f},{w*0.48f,h*0.92f},sleeve);
    DrawTriangle({w*0.76f,(float)h},{w*0.605f,h*0.77f},{w*0.52f,h*0.92f},sleeve);
    DrawTriangle({w*0.29f,(float)h},{w*0.405f,h*0.80f},{w*0.465f,h*0.92f},sleeveHi);
    DrawTriangle({w*0.71f,(float)h},{w*0.595f,h*0.80f},{w*0.535f,h*0.92f},sleeveHi);
    DrawEllipse((int)(w*0.445f),(int)(h*0.91f),(int)(w*0.052f),(int)(h*0.045f),skin);
    DrawEllipse((int)(w*0.555f),(int)(h*0.91f),(int)(w*0.052f),(int)(h*0.045f),skin);
    DrawEllipse((int)(w*0.445f),(int)(h*0.895f),(int)(w*0.039f),(int)(h*0.027f),skinHi);
    DrawEllipse((int)(w*0.555f),(int)(h*0.895f),(int)(w*0.039f),(int)(h*0.027f),skinHi);
    for(int i=0;i<3;i++) {
        float off=(float)i*7.0f;
        DrawLineEx({w*0.416f+off,h*0.91f},{w*0.432f+off,h*0.925f},2.0f,crease);
        DrawLineEx({w*0.568f-off,h*0.91f},{w*0.552f-off,h*0.925f},2.0f,crease);
    }
}
static Texture2D makeGroundTexture() {
    Image noise=GenImagePerlinNoise(512,512,0,0,5.5f);
    Image tex=GenImageColor(512,512,{70,83,54,255});
    for(int y=0;y<512;y++) for(int x=0;x<512;x++) {
        Color n=GetImageColor(noise,x,y);
        float v=(float)n.r/255.0f;
        float fine=(float)((x*17+y*31+(x*y)%97)%23)/23.0f;
        float k=0.72f+v*0.48f+fine*0.12f;
        Color c={(unsigned char)Clamp(68*k,0,255),(unsigned char)Clamp(91*k,0,255),(unsigned char)Clamp(48*k,0,255),255};
        if(v<0.24f) c=ColorLerp(c,{77,67,48,255},0.42f);
        if(v>0.78f) c=ColorLerp(c,{105,111,75,255},0.35f);
        ImageDrawPixel(&tex,x,y,c);
    }
    UnloadImage(noise);
    Texture2D result=LoadTextureFromImage(tex);
    SetTextureWrap(result,TEXTURE_WRAP_REPEAT);
    UnloadImage(tex);
    return result;
}
int main() {
    const int screenW=1440,screenH=900;
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenW,screenH,"STONEWAKE | Survival");
    SetTargetFPS(120);
    DisableCursor();
    SetExitKey(KEY_NULL);

    Mesh terrainMesh=makeTerrain(181,720.0f);
    Model terrainModel=LoadModelFromMesh(terrainMesh);
    Texture2D groundTexture=makeGroundTexture();
    terrainModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture=groundTexture;
    terrainModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].color=WHITE;
    Camera3D camera{};
    camera.position={0,4.0f,10.0f}; camera.target={0,4.0f,9.0f};
    camera.up={0,1,0}; camera.fovy=76.0f; camera.projection=CAMERA_PERSPECTIVE;
    float yaw=PI,pitch=-0.08f,verticalVelocity=0;
    bool grounded=false;
    int wood=0,stone=0,metal=0,sulfur=0;
    std::vector<ResourceNode> nodes;
    std::vector<Structure> structures;
    std::srand(7319);
    for(int i=0;i<230;i++) {
        float x=(float)(std::rand()%640-320),z=(float)(std::rand()%640-320);
        if(fabsf(x)<12&&fabsf(z)<12) continue;
        int type=(i%19==0)?3:(i%13==0)?2:(i%5==0)?1:0;
        nodes.push_back({{x,heightAt(x,z),z},type,true});
    }

    while(!WindowShouldClose()) {
        float dt=std::min(GetFrameTime(),0.033f);
        if(IsKeyPressed(KEY_ESCAPE)) { if(IsCursorHidden()) EnableCursor(); else DisableCursor(); }
        if(IsCursorHidden()) {
            Vector2 md=GetMouseDelta(); yaw-=md.x*0.0024f; pitch=Clamp(pitch-md.y*0.0024f,-1.42f,1.42f);
        }
        Vector3 forward={sinf(yaw),0,cosf(yaw)},right={cosf(yaw),0,-sinf(yaw)};
        Vector3 movement={0,0,0};
        if(IsKeyDown(KEY_W)) movement=Vector3Add(movement,forward);
        if(IsKeyDown(KEY_S)) movement=Vector3Subtract(movement,forward);
        if(IsKeyDown(KEY_D)) movement=Vector3Add(movement,right);
        if(IsKeyDown(KEY_A)) movement=Vector3Subtract(movement,right);
        if(Vector3Length(movement)>0) movement=Vector3Normalize(movement);
        float speed=IsKeyDown(KEY_LEFT_SHIFT)?10.5f:6.5f;
        camera.position.x+=movement.x*speed*dt;
        camera.position.z+=movement.z*speed*dt;
        float floorY=heightAt(camera.position.x,camera.position.z)+1.72f;
        if(IsKeyPressed(KEY_SPACE)&&grounded) { verticalVelocity=6.8f; grounded=false; }
        verticalVelocity-=18.0f*dt; camera.position.y+=verticalVelocity*dt;
        if(camera.position.y<floorY) { camera.position.y=floorY; verticalVelocity=0; grounded=true; }
        Vector3 view={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
        camera.target=Vector3Add(camera.position,view);

        if(IsKeyPressed(KEY_B)) {
            Vector3 p=Vector3Add(camera.position,Vector3Scale(forward,3.8f));
            p.y=heightAt(p.x,p.z)+0.18f; structures.push_back({p,false,false,0});
        }
        if(IsKeyPressed(KEY_F)) {
            Vector3 p=Vector3Add(camera.position,Vector3Scale(forward,3.0f));
            p.y=heightAt(p.x,p.z); structures.push_back({p,true,false,0});
        }
        if(IsKeyPressed(KEY_L)) for(auto it=structures.rbegin();it!=structures.rend();++it)
            if(it->door&&Vector3Distance(it->pos,camera.position)<5.0f) { it->lock=(it->lock+1)%3; break; }
        if(IsKeyPressed(KEY_E)) {
            bool used=false;
            for(auto &s:structures) if(s.door&&Vector3Distance(s.pos,camera.position)<4.0f) {
                if(s.lock==0) s.open=!s.open;
                used=true; break;
            }
            if(!used) {
                int best=-1; float nearest=3.8f;
                for(int i=0;i<(int)nodes.size();i++) if(nodes[i].alive) {
                    float d=Vector3Distance(camera.position,nodes[i].pos);
                    if(d<nearest) { nearest=d; best=i; }
                }
                if(best>=0) {
                    auto &n=nodes[best];
                    if(n.type==0) wood+=30; else if(n.type==1) stone+=20; else if(n.type==2) metal+=15; else sulfur+=15;
                    n.alive=false;
                }
            }
        }

        BeginDrawing();
        ClearBackground({137,181,211,255});
        BeginMode3D(camera);
        DrawModel(terrainModel,{0,0,0},1.0f,WHITE);
        DrawPlane({0,-1.5f,0},{1000,1000},{59,103,133,255});
        for(const auto &n:nodes) if(n.alive) {
            if(n.type==0) drawTree(n.pos,0.82f+(float)((int)(n.pos.x*13)%5)*0.035f);
            else {
                Color c=nodeColor(n.type);
                DrawSphere({n.pos.x,n.pos.y+0.45f,n.pos.z},0.66f,c);
                DrawSphere({n.pos.x+0.34f,n.pos.y+0.32f,n.pos.z-0.18f},0.39f,ColorLerp(c,BLACK,0.22f));
                DrawSphere({n.pos.x-0.25f,n.pos.y+0.28f,n.pos.z+0.2f},0.31f,ColorLerp(c,WHITE,0.12f));
            }
        }
        for(const auto &s:structures) {
            if(!s.door) {
                DrawCube({s.pos.x,s.pos.y,s.pos.z},4.0f,0.34f,4.0f,{139,106,70,255});
                DrawCube({s.pos.x,s.pos.y+0.20f,s.pos.z},3.82f,0.08f,3.82f,{173,137,91,255});
            } else {
                DrawCube({s.pos.x-1.0f,s.pos.y+1.1f,s.pos.z},0.18f,2.2f,0.22f,{94,65,42,255});
                DrawCube({s.pos.x+1.0f,s.pos.y+1.1f,s.pos.z},0.18f,2.2f,0.22f,{94,65,42,255});
                DrawCube({s.pos.x,s.pos.y+2.15f,s.pos.z},2.15f,0.18f,0.22f,{94,65,42,255});
                DrawCube({s.pos.x+(s.open?1.0f:0),s.pos.y+1.0f,s.pos.z+0.12f},1.8f,1.95f,0.12f,{132,91,55,255});
                DrawSphere({s.pos.x+0.58f,s.pos.y+1.0f,s.pos.z+0.23f},0.075f,GOLD);
            }
        }
        EndMode3D();
        drawHands2D(screenW,screenH);

        DrawRectangle(18,18,520,104,{13,20,25,218});
        DrawText("STONEWAKE",34,29,25,RAYWHITE);
        DrawText("SURVIVAL  /  FIELD TEST",190,36,14,{179,199,184,255});
        DrawText(TextFormat("WOOD %d   STONE %d   METAL %d   SULFUR %d",wood,stone,metal,sulfur),34,75,17,RAYWHITE);
        DrawRectangle(18,screenH-76,600,58,{13,20,25,190});
        DrawText("WASD move  |  SHIFT run  |  SPACE jump  |  E gather / door",30,screenH-65,15,RAYWHITE);
        DrawText("B foundation  |  F door  |  L lock mode  |  ESC cursor",30,screenH-39,15,LIGHTGRAY);
        DrawLine(screenW/2-9,screenH/2,screenW/2+9,screenH/2,WHITE);
        DrawLine(screenW/2,screenH/2-9,screenW/2,screenH/2+9,WHITE);
        DrawFPS(screenW-90,18);
        EndDrawing();
    }
    UnloadModel(terrainModel);
    UnloadTexture(groundTexture);
    CloseWindow();
    return 0;
}
