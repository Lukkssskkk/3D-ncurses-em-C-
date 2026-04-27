#pragma once
#include "render.hpp"

namespace form{
    using namespace objects;

    inline std::vector<int> range(int n){
        std::vector<int> r;
        r.reserve(n);
        for(int i=0;i<n;i++) r.push_back(i);
        return r;
    }

    //Formas bidimencionais

    // Triângulo qualquer dados 3 pontos para determinar triangulo
    inline Poliedro makeTriangle(Point a, Point b, Point c){
        std::vector<Point> v = {a,b,c};
        std::vector<std::vector<int>> f = {{0,1,2}};
        return Poliedro(v,f);
    }
    // Quadrilátero qualquer, necessita dos 4 pontos básicos
    inline Poliedro makeQuad(Point a, Point b, Point c, Point d){
        std::vector<Point> v = {a,b,c,d};
        std::vector<std::vector<int>> f = {{0,1,2,3}};
        return Poliedro(v,f);
    }
    // Polígono regular dado numero de lados e "raio" do poligono
    inline std::vector<Point> makePolygonBase(int n, double r){
        std::vector<Point> v;
        for(int i=0;i<n;i++){
            double ang = 2*M_PI*i/n;
            v.push_back({r*cos(ang), r*sin(ang), 0});
        }
        return v;
    }

    // Formas tridimencionais

    // Prisma genérico por extrusão
    inline Poliedro makePrism(const std::vector<Point>& base, double h){
        int n = base.size();
        std::vector<Point> v;

        for(auto &p:base) v.push_back(p);
        for(auto &p:base) v.push_back({p.x,p.y,p.z+h});

        std::vector<std::vector<int>> f;

        f.push_back(range(n));

        std::vector<int> top;
        for(int i=0;i<n;i++) top.push_back(i+n);
        f.push_back(top);

        for(int i=0;i<n;i++){
            int j = (i+1)%n;
            f.push_back({i,j,j+n,i+n});
        }

        return Poliedro(v,f);
    }
    // Cubo, necessita do tamanho das arestas
    inline Poliedro makeCube(double s){
        return makePrism(makePolygonBase(4,s), s);
    }
    // Cilindro, via raio, altura e numero de faces
    inline Poliedro makeCylinder(double r, double h, int n=30){
        return makePrism(makePolygonBase(n,r), h);
    }
    // Cone, raio da base, altura e numero de faces
    inline Poliedro makeCone(double r, double h, int n=30){
        std::vector<Point> v;

        for(int i=0;i<n;i++){
            double ang = 2*M_PI*i/n;
            v.push_back({r*cos(ang), r*sin(ang), 0});
        }

        v.push_back({0,0,h});
        int top = n;

        std::vector<std::vector<int>> f;

        f.push_back(range(n));

        for(int i=0;i<n;i++){
            int j = (i+1)%n;
            f.push_back({i,j,top});
        }

        return Poliedro(v,f);
    }
    //Poliedro regular: Numeros de faces e "raio" do poliedro
    inline Poliedro makePolygon(int n, double r){
        auto v = makePolygonBase(n,r);
        std::vector<std::vector<int>> f = {range(n)};
        return Poliedro(v,f);
    }

    // Formas paramétricas

    // Plano, necessita de largura e altura e numero de faces do objeto final
    inline ParametricSurface makePlane(double w=20, double h=20, int res=30){
        return ParametricSurface(
            [=](double u, double v){
                return Point{
                    (u-0.5f)*w,
                    (v-0.5f)*h,
                    0
                };
            },
            0,1,
            0,1,
            res,res
        );
    }
    // Esfera feito por raio e quantidade de faces
    inline ParametricSurface makeSphere(double r=10, int res=30){
        return ParametricSurface(
            [=](double u, double v){
                double theta = u * M_PI;
                double phi   = v * 2*M_PI;

                return Point{
                    r*sin(theta)*cos(phi),
                    r*sin(theta)*sin(phi),
                    r*cos(theta)
                };
            },
            0,1,
            0,1,
            res,res
        );
    }
    // Toro feito por raio maior, raio do toro e quantidade de faces
    inline ParametricSurface makeTorus(double R=15, double r=5, int res=40){
        return ParametricSurface(
            [=](double u, double v){
                double theta = u * 2*M_PI;
                double phi   = v * 2*M_PI;

                return Point{
                    (R + r*cos(phi)) * cos(theta),
                    (R + r*cos(phi)) * sin(theta),
                    r*sin(phi)
                };
            },
            0,1,
            0,1,
            res,res
        );
    }
    // Elipse ou circulo generalizado por meio de raio em x,y e numero de faces
    inline ParametricSurface makeEllipse(double rx, double ry, int res=40){
        return ParametricSurface(
            [=](double u, double v){
                double ang = u * 2*M_PI;
                double rr = v;

                return Point{
                    rr * rx * cos(ang),
                    rr * ry * sin(ang),
                    0
                };
            },
            0,1,
            0,1,
            res,res
        );
    }
    // Onda, baseado em altura, largura, amplitude e quantidade de faces
    inline ParametricSurface makeWave(double w=20, double h=20, double amp=3, int res=40){
        return ParametricSurface(
            [=](double u, double v){
                double x = (u-0.5f)*w;
                double y = (v-0.5f)*h;

                return Point{
                    x,
                    y,
                    amp * sin(x*0.5f)*cos(y*0.5f)
                };
            },
            0,1,
            0,1,
            res,res
        );
    }
    /* Superficie para formação de superficie rotacionaria necessita de:
    raio (distância ao eixo);
    altura (eixo Z);
    resU: resolução angular (quantos cortes na rotação);
    resV: resolução do perfil;
    */
    inline ParametricSurface makeRevolution(std::function<std::pair<double,double>(double)> profile,int resU=40, int resV=40){
    return ParametricSurface(
        [=](double u, double v){
            auto [r, z] = profile(v);
            double theta = u * 2*M_PI;

            return Point{
                r*cos(theta),
                r*sin(theta),
                z
            };
        },
        0,1,
        0,1,
        resU,resV
    );
}
};