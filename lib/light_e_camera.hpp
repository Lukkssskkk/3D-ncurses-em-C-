#pragma once
#include"window.hpp"

namespace camera{
    using namespace mini_lib;
    // Camera de um contexto ncurses 3d
    class Camera{
    private:
        Wind& w;
        double ax,ay,az;
        double d;
    public:
        Point pos;
        //Movimentação em x,y,z da camera
        void move(int x,int y,int z){
            pos.x+=x;
            pos.y+=y;
            pos.z+=z;
        }
        //Rotaciona o objeto em x,y,z da camera
        void angle(double x,double y,double z){
            ax+=x;
            ay+=y;
            az+=z;
        }
        //Construtor da camera, necessita de uma classe Wind, posição, angulação e distancia
        Camera(Wind& win,Point position={0,0,-60},Point angle={0.f,0.f,0.f},double distance=80.0):w(win){
            d = distance;
            pos = position;
            ax = angle.x;
            ay = angle.y;
            az = angle.z;
        }
        
        //  Movimentação 3D baseeada na câmera:

        //Movimentação para frente e trás.
        Point forward(){
            double cx = cos(ax), sx = sin(ax);
            double cy = cos(ay), sy = sin(ay);

            return normalize({ cx*sy, -sx, cx*cy });
        }
        //Movimentação para os lados.
        Point right(){
            Point f = forward();
            Point worldUp = (fabs(f.y) > 0.999f) ? Point{0,0,1} : Point{0,1,0};
            return normalize(cross(f, worldUp));
        }
        //Movimentação para cima e baixo.
        Point up(){
            return normalize(cross(right(), forward()));
        }
        //Função acumulativa do forward,right e up.
        void moveRelative(double f, double r, double u){
            Point F = forward();
            Point R = right();
            Point U = up();

            pos.x += F.x*f + R.x*r + U.x*u;
            pos.y += F.y*f + R.y*r + U.y*u;
            pos.z += F.z*f + R.z*r + U.z*u;
        }
        
        /*  ********************************************    */
        
        //Projeção
        std::pair<double,double> project(Point p){
            double sx = (p.x*d / p.z+w.width/2),
            sy = (p.y*d / p.z+w.height/2);
            if(p.z <= 0.1f) return {-1.0,-1.0};
            return {sx,sy};
        }
        //Distancia da camera
        double dist(Point p){
            return sqrt(dot(p,p));
        }
        //Aplica a câmera para um ponto individual
        Point apply(Point p){
            // Translação pela câmera
            p.x -= pos.x;
            p.y -= pos.y;
            p.z -= pos.z;
            global_rotate(p, ax, ay, az);
            return p;
        }
};
    //Compute a luminosidade:
    inline double computeLighting(Point p, Point normal, Point light, Camera &cam, Wind &w){
    Point ld = normalize({
        light.x - p.x,
        light.y - p.y,
        light.z - p.z
    });
    double diff=std::max(0.0, dot(normal, ld));
    double intensity=w.amb+diff;
    double fog = exp(-cam.dist(p)/w.ilum_max);
    return intensity * fog;
}
};