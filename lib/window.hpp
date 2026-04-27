#pragma once
//Ncurses e controle de atualização de tela
#include <ncurses.h>
#include <unistd.h>
//Bibliotecas do Std C++
#include <cmath>
#include <vector>
#include <array>
#include <functional>
#include <algorithm>
#include <string>
#include <sstream>
#include <memory>
#include <cctype>

namespace mini_lib{
//Inicialização basica de coisas Ncurses
inline void Init(){
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
}
//Ponto 3D
struct Point{
    double x,y,z;
};
// Classe básica para construção de janela ncurses com renderizador 3d
class Wind{
    public:
        WINDOW* win;
        int width,height;
        double ilum_max;
        Point light;

        std::vector<std::vector<double>> zbuffer;
        std::vector<char> fill_palette;
        char border;
        double amb;

        //Movimentação do foco de luz via dislocamento em x,y e z
        void move_light(double x,double y,double z){
            light.x+=x;
            light.y+=y;
            light.z+=z;
        }
        //Construtor da janela
        Wind(int w=100,int h=100, std::vector<char> Paleta_de_caracteres={'.'},char Arestas_caracteres= '%', double ilum=120,Point light_point={0.0,0.0,0.0},double ambiente=0.25){
            win = newwin(h,w,0,0);
            width = w;
            height = h;
            fill_palette = Paleta_de_caracteres;
            border=Arestas_caracteres;
            ilum_max = ilum;
            light = light_point;
            amb=ambiente;
            clearBuffer();
        }
        //Limpar coisas e define tempo de atualização da tela
        void clearBuffer(long long ms=16000){
            zbuffer.assign(height, std::vector<double>(width, 1e9));
            wrefresh(win);
            usleep(ms);
        }
};
// Função de desenho para caractere individual na tela
inline void drawPixel(Wind& w, int x,int y,double intensity,bool border=false){
    if(x<0||x>=w.width||y<0||y>=w.height) return;

    intensity = std::max(0.05, std::min(1.0, intensity));

    auto &pal = w.fill_palette;
    int idx = (int)(intensity * (pal.size()-1) + 0.5f);
    idx = std::max(0,std::min((int)pal.size()-1,idx));
    if(!border) mvwaddch(w.win,y,x,pal[idx]);
    else {mvwaddch(w.win,y,x,w.border);}

}
/* Funções de otimização de calculos: */
//Define a distancia entre 1 ponto e outro em 3d
inline double dot(Point a, Point b){
    return a.x*b.x + a.y*b.y + a.z*b.z;
}
//Cruzamento entre 2 pontos 3d
inline Point cross(Point a, Point b){
    return {
        a.y*b.z - a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x
    };
}
//Normalização da distancia para 3 dimenções
inline Point normalize(Point p){
    double m = sqrt(dot(p,p));
    if(m == 0) return {0,0,0};
    return {p.x/m, p.y/m, p.z/m};
}
//Função para fazer arestas(desenho)
inline double edgeFunc(double x0,double y0,double x1,double y1,double x,double y){
    return (x-x0)*(y1-y0) - (y-y0)*(x1-x0);
}
//Detecção de intersecção entre 2 pontos de acordo com 1 valor em Z
inline Point intersect(Point a, Point b, double near){
    double t = (near - a.z) / (b.z - a.z);
    return {
        a.x + t*(b.x - a.x),
        a.y + t*(b.y - a.y),
        near
    };
}
// Criação de triangulos de prenchimento(Poligonos) para desenho na tela
inline std::vector<std::array<Point,3>> clipTriangle(std::array<Point,3> tri, double near){
    std::vector<Point> in, out;
    std::vector<std::array<Point,3>> res;

    for(auto &p : tri){
        if(p.z >= near) in.push_back(p);
        else out.push_back(p);
    }

    if(in.size() == 0) return res;
    if(in.size() == 3){
        res.push_back(tri);
        return res;
    }
    if(in.size() == 1){
        Point A = in[0];
        Point B = out[0];
        Point C = out[1];

        Point AB = intersect(A,B,near);
        Point AC = intersect(A,C,near);

        res.push_back({A,AB,AC});
    }
    if(in.size() == 2){
        Point A = in[0];
        Point B = in[1];
        Point C = out[0];

        Point AC = intersect(A,C,near);
        Point BC = intersect(B,C,near);

        res.push_back({A,B,AC});
        res.push_back({B,BC,AC});
    }
    return res;
}
// Rotação de um ponto
void global_rotate(Point &p, double ax, double ay, double az) {
    // Rotação em Y
    double x = p.x * cos(ay) + p.z * sin(ay);
    double z = -p.x * sin(ay) + p.z * cos(ay);
    p.x = x; p.z = z;
    // Rotação em X
    double y = p.y * cos(ax) - p.z * sin(ax);
    z = p.y * sin(ax) + p.z * cos(ax);
    p.y = y; p.z = z;
    // Rotação em Z
    x = p.x * cos(az) - p.y * sin(az);
    y = p.x * sin(az) + p.y * cos(az);
    p.x = x; p.y = y;
}

/* ******************************************************** */

};