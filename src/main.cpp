#include "lib/geometry.hpp"

void handleInput(Camera& cam, Wind& win, int ch){
    float moveSpeed = 1.0f;
    float rotSpeed  = 0.05f;
    // ===== MOVIMENTO (FPS) =====
    if(ch == 'd') cam.moveRelative( moveSpeed, 0, 0);
    if(ch == 'a') cam.moveRelative(-moveSpeed, 0, 0);

    if(ch == '+') cam.moveRelative(0, -moveSpeed, 0);
    if(ch == '-') cam.moveRelative(0,  moveSpeed, 0);
    // subir / descer
    if(ch == 'w') cam.moveRelative(0, 0,  moveSpeed);
    if(ch == 's') cam.moveRelative(0, 0, -moveSpeed);
    // ===== ROTAÇÃO =====
    if(ch == KEY_UP)    cam.angle(-rotSpeed, 0, 0);
    if(ch == KEY_DOWN)  cam.angle( rotSpeed, 0, 0);
    if(ch == KEY_RIGHT)  cam.angle(0, -rotSpeed, 0);
    if(ch == KEY_LEFT) cam.angle(0,  rotSpeed, 0);
    // roll (Z)
    if(ch == '+') cam.angle(0,0, rotSpeed);
    if(ch == '-') cam.angle(0,0,-rotSpeed);
    // ===== LUZ = LANTERNA =====
    Point f = cam.forward();

    win.light = {
        cam.pos.x+f.x*10,
        cam.pos.y+f.y*10,
        cam.pos.z+f.z*10
    };
}

int main(){
    Init();
    Wind w(120,40,{' ','.',':','-','=','+','*','#','@'},'$',120,{50,50,-50});
    Camera cam(w);
    auto cube = makeCube(10);
    // ===== LOOP =====
    while(1){
        wclear(w.win);
        box(w.win,0,0);

        int ch = getch();
        handleInput(cam,w,ch);
        if(ch == 'q') break;

        cube.draw(w,cam,true);
        cube.rotate(0.1,0.1,0);
        w.clearBuffer();
    }
    endwin();
    return 0;
}