#include "../lib/ui.hpp"
#include "../lib/geometry.hpp"

using namespace objects;
using namespace form;

// ================= ENTITY =================
struct Entity {
    std::unique_ptr<Surface> mesh;
};

// ================= MODE =================
enum Mode {
    GAME,
    EDITOR
};

int main(){
    Init();

    Wind w(120, 40,
        {' ','.',':','-','=','+','*','#','%','@'},
        '#',
        1.0,
        {30,30,-10},
        0.2
    );

    Camera cam(w, {0,0,-80});

    std::vector<Entity> scene;

    // ================= OBJETOS INICIAIS =================
    {
        auto cube = std::make_unique<Poliedro>(makeCube(10));
        cube->move(-20,0,20);
        scene.push_back({std::move(cube)});
    }

    {
        auto sphere = std::make_unique<ParametricSurface>(makeSphere(8,30));
        sphere->move(20,0,20);
        scene.push_back({std::move(sphere)});
    }

    int selected = 0;
    Mode mode = GAME;

    // ================= LOOP =================
    while(true){
        wclear(w.win);
        int ch = getch();
        if(ch == 'q') break;

        // ================= TOGGLE MODE =================
        if(ch == 'm'){
            mode = (mode == GAME ? EDITOR : GAME);
        }

        // ================= CAMERA (SEMPRE ATIVA) =================
        if(ch == 'w') cam.moveRelative(2,0,0);
        if(ch == 's') cam.moveRelative(-2,0,0);
        if(ch == 'a') cam.moveRelative(0,-2,0);
        if(ch == 'd') cam.moveRelative(0,2,0);
        if(ch == 'q') cam.moveRelative(0,0,2);
        if(ch == 'e') cam.moveRelative(0,0,-2);

        if(ch == KEY_LEFT)  cam.angle(0,-0.05,0);
        if(ch == KEY_RIGHT) cam.angle(0, 0.05,0);
        if(ch == KEY_UP)    cam.angle(-0.05,0,0);
        if(ch == KEY_DOWN)  cam.angle( 0.05,0,0);

        // ================= EDITOR =================
        if(mode == EDITOR){

            // ===== selecionar objeto =====
            if(ch == 'i'){
                selected = (selected - 1 + scene.size()) % scene.size();
            }
            if(ch == 'k'){
                selected = (selected + 1) % scene.size();
            }

            // ===== mover objeto =====
            if(ch == 't') scene[selected].mesh->move(0,1,0);
            if(ch == 'g') scene[selected].mesh->move(0,-1,0);
            if(ch == 'f') scene[selected].mesh->move(-1,0,0);
            if(ch == 'h') scene[selected].mesh->move(1,0,0);

            // ===== rotacionar objeto =====
            if(ch == 'j') scene[selected].mesh->rotate(0,0.1,0);
            if(ch == 'l') scene[selected].mesh->rotate(0.1,0,0);

            // ===== SPAWN NA FRENTE DA CAMERA =====
            auto spawnObject = [&](auto obj){
                Point spawn = cam.pos;
                Point fwd = cam.forward();

                spawn.x += fwd.x * 30;
                spawn.y += fwd.y * 30;
                spawn.z += fwd.z * 30;

                obj->move(spawn.x, spawn.y, spawn.z);
                scene.push_back({std::move(obj)});
            };

            if(ch == '1'){
                spawnObject(std::make_unique<Poliedro>(makeCube(6)));
            }
            if(ch == '2'){
                spawnObject(std::make_unique<ParametricSurface>(makeSphere(6,20)));
            }
            if(ch == '3'){
                spawnObject(std::make_unique<ParametricSurface>(makeTorus(10,3,20)));
            }
        }

        // ================= DRAW =================
        for(int i=0;i<scene.size();i++){
            if(i == selected && mode == EDITOR)
                scene[i].mesh->draw(w, cam, true); // destaque
            else
                scene[i].mesh->draw(w, cam, false);
        }

        // ================= HUD =================
        int hudX = w.width - 32;

        mvwprintw(w.win, 1, hudX, "====== HUD ======");
        mvwprintw(w.win, 2, hudX, "Mode: %s", mode==GAME?"GAME":"EDITOR");

        mvwprintw(w.win, 4, hudX, "Objects:");
        for(int i=0;i<scene.size();i++){
            if(i == selected)
                mvwprintw(w.win, 5+i, hudX, "> Obj %d", i);
            else
                mvwprintw(w.win, 5+i, hudX, "  Obj %d", i);
        }

        mvwprintw(w.win, 15, hudX, "M: toggle mode");

        mvwprintw(w.win, 17, hudX, "CAMERA:");
        mvwprintw(w.win, 18, hudX, "WASD move");
        mvwprintw(w.win, 19, hudX, "QE up/down");
        mvwprintw(w.win, 20, hudX, "Arrows rotate");

        if(mode == EDITOR){
            mvwprintw(w.win, 22, hudX, "EDITOR:");
            mvwprintw(w.win, 23, hudX, "I/K select");
            mvwprintw(w.win, 24, hudX, "TFGH move obj");
            mvwprintw(w.win, 25, hudX, "J/L rotate");
            mvwprintw(w.win, 26, hudX, "1 Cube");
            mvwprintw(w.win, 27, hudX, "2 Sphere");
            mvwprintw(w.win, 28, hudX, "3 Torus");
        }
        w.clearBuffer();
    }

    endwin();
    return 0;
}