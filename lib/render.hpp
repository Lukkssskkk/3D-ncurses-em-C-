#pragma once
#include"light_e_camera.hpp"

namespace objects{
    using namespace camera;
    //Superficie, necessario para criação de objetos
    class Surface{
    public:
        std::vector<Point> pts;
        std::vector<std::array<Point,3>> tris;

        //Geração da superficie;
        virtual void generate() = 0;
        //Rotação da superficie segundo angulos em x,y e z;
        void rotate(double ax=0, double ay=0, double az=0){
            Point center = {0,0,0};
            int cnt = 0;

            for(auto &p:pts){
                center.x += p.x;
                center.y += p.y;
                center.z += p.z;
                cnt++;
            }
            if(cnt == 0) return;
            center.x /= cnt;
            center.y /= cnt;
            center.z /= cnt;

            auto rotatePoint = [&](Point &p){
                p.x -= center.x;
                p.y -= center.y;
                p.z -= center.z;
                global_rotate(p, ax, ay, az);
                p.x += center.x;
                p.y += center.y;
                p.z += center.z;
            };

            for(auto &p:pts) rotatePoint(p);
            for(auto &t:tris) for(auto &p:t) rotatePoint(p);
        }
        //Movimentação da superficie por x,y e z;
        virtual void move(double dx, double dy, double dz){
            for(auto &p:pts){
                p.x += dx;
                p.y += dy;
                p.z += dz;
            }
            for(auto &t:tris){
                for(auto &p:t){
                    p.x += dx;
                    p.y += dy;
                    p.z += dz;
                }
            }
        }
        //Desenho da superficie, necessita da janela,camera e se quer desenhar arestas;
        virtual void draw(Wind &w, Camera &cam, bool Draw_borders=false){
            Point light = w.light;
            for(auto &t:tris){
                Point p0w = t[0];
                Point p1w = t[1];
                Point p2w = t[2];

                Point n = normalize(cross(
                    {p1w.x-p0w.x,p1w.y-p0w.y,p1w.z-p0w.z},
                    {p2w.x-p0w.x,p2w.y-p0w.y,p2w.z-p0w.z}
                ));

                Point p0 = cam.apply(p0w);
                Point p1 = cam.apply(p1w);
                Point p2 = cam.apply(p2w);

                auto [x0,y0]=cam.project(p0);
                auto [x1,y1]=cam.project(p1);
                auto [x2,y2]=cam.project(p2);

                if(x0<0||x1<0||x2<0) continue;

                int minx = std::max(0, (int)std::floor(std::min(x0, std::min(x1, x2))));
                int maxx = std::min(w.width-1, (int)std::ceil (std::max(x0, std::max(x1, x2))));

                int miny = std::max(0, (int)std::floor(std::min(y0, std::min(y1, y2))));
                int maxy = std::min(w.height-1, (int)std::ceil (std::max(y0, std::max(y1, y2))));

                double area=edgeFunc(x0,y0,x1,y1,x2,y2);
                if(fabs(area) < 1e-6) continue;

                for(int y=miny;y<=maxy;y++){
                    for(int x=minx;x<=maxx;x++){

                        double w0=edgeFunc(x1,y1,x2,y2,x,y);
                        double w1=edgeFunc(x2,y2,x0,y0,x,y);
                        double w2=edgeFunc(x0,y0,x1,y1,x,y);

                        if((w0>=0&&w1>=0&&w2>=0)||(w0<=0&&w1<=0&&w2<=0)){

                            w0/=area; w1/=area; w2/=area;

                            double z = w0*p0.z + w1*p1.z + w2*p2.z;

                            if(z >= w.zbuffer[y][x]) continue;
                            w.zbuffer[y][x] = z;

                            Point p = {
                                w0*p0.x+w1*p1.x+w2*p2.x,
                                w0*p0.y+w1*p1.y+w2*p2.y,
                                z
                            };

                            double intensity = computeLighting(p, n, light, cam, w);
                            drawPixel(w,x,y,intensity);
                        }
                    }
                }
            }
            if(Draw_borders){
                for(auto &t:tris){
                    Point v[3] = {t[0], t[1], t[2]};
                    for(int i=0;i<3;i++){
                        Point a = v[i];
                        Point b = v[(i+1)%3];

                        int steps = 30;

                        for(int s=0;s<=steps;s++){
                            double tt = (double)s/steps;

                            Point p = {
                                a.x + tt*(b.x - a.x),
                                a.y + tt*(b.y - a.y),
                                a.z + tt*(b.z - a.z)
                            };

                            Point cp = cam.apply(p);
                            auto [sx, sy] = cam.project(cp);

                            if(sx < 0 || sy < 0 || sx >= w.width || sy >= w.height)
                                continue;

                            Point normal = normalize(cp);
                            double intensity = computeLighting(cp, normal, light, cam, w);

                            drawPixel(w, sx, sy, intensity, true);
                        }
                    }
                }
            }
        }
        //
        virtual ~Surface() = default;
    };
    //Definição de linha, util para construção das arestas dos poliedros;
    class Line : public Surface{
    private:
        Point a,b;
    public:
        //Construtor de linha, necessita de 2 pontos para definir uma linha
        Line(Point p1,Point p2){
            a=p1; b=p2;
            generate();
        }
        void generate() override{
            pts.clear();
            for(int i=0;i<=100;i++){
                double t=i/100.0;
                pts.push_back({
                    a.x+t*(b.x-a.x),
                    a.y+t*(b.y-a.y),
                    a.z+t*(b.z-a.z)
                });
            }
        }
    };
    //Definir um objeto 3d por vertices e ordem deles;
    class Poliedro : public Surface{
    private:
        std::vector<Point> v;
        std::vector<std::vector<int>> f;
    public:
        // Construtor de um poliedro, necessita de N pontos e a ligação entre eles
        Poliedro(std::vector<Point> V, std::vector<std::vector<int>> F){
            v=V; f=F;
            generate();
        }
        void generate() override{
            pts.clear();
            tris.clear();

            for(auto &face:f){
                //Prenchimento do objeto
                for(int i=1;i+1<face.size();i++){
                    tris.push_back({v[face[0]], v[face[i]], v[face[i+1]]});
                }
                //Arestas do objeto
                for(int i=0;i<face.size();i++){
                    Line l(v[face[i]], v[face[(i+1)%face.size()]]);
                    pts.insert(pts.end(), l.pts.begin(), l.pts.end());
                }
            }
        }
    };
    //Construção de figuras não tradicionais, como circulos, esferas entre outras;
    class ParametricSurface : public Surface {
        private:
            std::function<Point(double,double)> func;
            double u_min, u_max,
            v_min, v_max;
            int res_u, res_v;
        public:
            //Função para criar uma superficie parametrica
            ParametricSurface(std::function<Point(double,double)> f,double u0, double u1,double v0, double v1,int ru = 30,int rv = 30){
                func = f;
                u_min = u0; u_max = u1;
                v_min = v0; v_max = v1;
                res_u = ru; res_v = rv;
                generate();
            }

            void generate() override{
                pts.clear();
                tris.clear();
                std::vector<std::vector<Point>> grid(res_u+1, std::vector<Point>(res_v+1));

                for(int i=0;i<=res_u;i++){
                    double u = u_min + (u_max-u_min)*i/res_u;
                    for(int j=0;j<=res_v;j++){
                        double v = v_min + (v_max-v_min)*j/res_v;
                        grid[i][j] = func(u,v);
                    }
                }
                for(int i=0;i<res_u;i++){
                    for(int j=0;j<res_v;j++){
                        Point p0 = grid[i][j],
                        p1 = grid[i+1][j],
                        p2 = grid[i][j+1],
                        p3 = grid[i+1][j+1];
                        //Prenchimento do objeto
                        tris.push_back({p0,p1,p2});
                        tris.push_back({p1,p3,p2});
                        //Necessario para rotação e movimentação de objeto parametrico.
                        pts.push_back(p0);
                        pts.push_back(p1);
                        pts.push_back(p0);
                        pts.push_back(p2);
                    }
                }
            }
    };
};