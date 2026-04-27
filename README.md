# 3D ncurses em C++ 🎮

Uma biblioteca completa de renderização 3D em tempo real usando ncurses para terminal. Combine com um editor de cenas integrado para criar e manipular objetos 3D diretamente no seu terminal!

## 📋 Sumário

- [Características](#características)
- [Requisitos](#requisitos)
- [Instalação](#instalação)
- [Como Compilar](#como-compilar)
- [Como Usar](#como-usar)
- [Controles](#controles)
- [API da Biblioteca](#api-da-biblioteca)
- [Exemplos](#exemplos)
- [Estrutura do Projeto](#estrutura-do-projeto)
- [Arquitetura](#arquitetura)
- [Licença](#licença)

## ✨ Características

### Renderização 3D
- ✅ Motor de renderização completo com z-buffer
- ✅ Suporte a poliedros (cubos, pirâmides, etc)
- ✅ Superfícies paramétricas (esferas, toros, ondas)
- ✅ Iluminação realista com modelo de Phong
- ✅ Câmera 3D com controle completo
- ✅ Projeção perspectiva

### Formas Geométricas
- Formas 2D: Triângulos, Quadriláteros, Polígonos regulares
- Formas 3D: Cubos, Cilindros, Cones, Prismas
- Superfícies: Esferas, Toros, Planos, Superfícies de revolução, Ondas

### Editor Visual
- 🎨 Modo editor integrado
- 📦 Spawn de objetos em tempo real
- 🔄 Rotação e translação de objetos
- 👁️ Visualização em tempo real das modificações

### Interface
- 🖥️ Sistema de UI com widgets (TextInput, Checkbox, etc)
- 🎯 Gerenciador de janelas multi-contexto
- ⌨️ Entrada de teclado responsiva

## 📦 Requisitos

- **Compilador**: C++17 ou superior (GCC, Clang, etc)
- **CMake**: 3.10 ou superior
- **ncurses**: Biblioteca de desenvolvimento
  - Ubuntu/Debian: `libncurses-dev`
  - Fedora/RHEL: `ncurses-devel`
  - macOS: `brew install ncurses`

## 🚀 Instalação

### 1. Clone o repositório
```bash
git clone https://github.com/Lukkssskkk/3D-ncurses-em-C-.git
cd 3D-ncurses-em-C-
```

### 2. Instale as dependências

**Ubuntu/Debian:**
```bash
sudo apt-get install libncurses-dev cmake build-essential
```

**Fedora/RHEL:**
```bash
sudo dnf install ncurses-devel cmake gcc-c++
```

**macOS:**
```bash
brew install ncurses cmake
```

## 🔨 Como Compilar

### Opção 1: Compilação Padrão

```bash
mkdir build
cd build
cmake ..
make
```

### Opção 2: Com targets personalizados

```bash
mkdir build
cd build
cmake ..
make                    # Compila o projeto
make clean              # Remove arquivos compilados
make progect-help       # Mostra ajuda de compilação
make install_lib        # Instala apenas a biblioteca
make install_all        # Instala tudo
```

### Opção 3: Compilação e Execução Rápida

```bash
cd build
cmake ..
make
./3d-cpp
```

## 🎮 Como Usar

### Executar o programa

```bash
./build/3d-cpp
```

### Modos de Operação

O programa tem dois modos:

#### 🎯 Modo GAME (Padrão)
- Navegação livre da câmera
- Apenas visualização dos objetos
- Ótimo para explorar cenas criadas

#### ✏️ Modo EDITOR
- Manipulação de objetos
- Criação e spawn de novos objetos
- Edição e teste de cenas

## ⌨️ Controles

### Câmera (Sempre Ativa)

```
W/S        - Mover para frente/trás
A/D        - Mover para esquerda/direita
Q/E        - Mover para cima/baixo
↑/↓        - Rotacionar câmera para cima/baixo
←/→        - Rotacionar câmera para esquerda/direita
M          - Alternar entre modo GAME e EDITOR
Q          - Sair do programa
```

### Modo Editor (Ativo quando Mode = EDITOR)

```
I/K        - Selecionar objeto anterior/próximo
T/G        - Mover objeto para cima/baixo
F/H        - Mover objeto para esquerda/direita
J/L        - Rotacionar objeto em Y/X
1          - Spawn de Cubo
2          - Spawn de Esfera
3          - Spawn de Torus
```

## 📚 API da Biblioteca

### Inicialização

```cpp
#include "window.hpp"
using namespace mini_lib;

// Inicializar ncurses
Init();

// Criar janela com renderizador 3D
Wind w(width, height, 
        palette,           // std::vector<char> com caracteres de preenchimento
        border_char,       // char para desenhar arestas
        illumination_max,  // double - distância máxima de iluminação
        light_position,    // Point - posição da luz
        ambient);          // double - iluminação ambiente (0.0-1.0)
```

### Câmera

```cpp
#include "light_e_camera.hpp"
using namespace camera;

// Criar câmera
Camera cam(w, 
          position,        // Point: posição inicial
          angle,           // Point: ângulos de rotação (x,y,z)
          distance);       // double: distância de projeção

// Movimento
cam.moveRelative(forward, right, up);  // Movimento relativo à câmera
cam.move(x, y, z);                     // Movimento absoluto
cam.angle(ax, ay, az);                 // Rotação

// Funções utilitárias
Point fwd = cam.forward();              // Direção para frente
Point rgt = cam.right();                // Direção para direita
Point up_vec = cam.up();                // Direção para cima
double distance = cam.dist(point);      // Distância até um ponto
```

### Criação de Formas Geométricas

```cpp
#include "geometry.hpp"
using namespace form;

// Formas 2D
Poliedro tri = makeTriangle(p1, p2, p3);           // Triângulo
Poliedro quad = makeQuad(p1, p2, p3, p4);          // Quadrilátero
Poliedro poly = makePolygon(sides, radius);        // Polígono regular

// Formas 3D
Poliedro cube = makeCube(size);                     // Cubo
Poliedro cylinder = makeCylinder(radius, height);  // Cilindro
Poliedro cone = makeCone(radius, height);          // Cone
Poliedro prism = makePrism(base_polygon, height);  // Prisma genérico

// Superfícies Paramétricas
ParametricSurface sphere = makeSphere(radius, resolution);
ParametricSurface torus = makeTorus(major_r, minor_r, resolution);
ParametricSurface plane = makePlane(width, height, resolution);
ParametricSurface wave = makeWave(width, height, amplitude, resolution);
ParametricSurface revolution = makeRevolution(profile_func, resU, resV);
ParametricSurface ellipse = makeEllipse(rx, ry, resolution);
```

### Manipulação de Objetos

```cpp
#include "render.hpp"
using namespace objects;

// Movimento
mesh->move(dx, dy, dz);

// Rotação (em radianos)
mesh->rotate(angle_x, angle_y, angle_z);

// Desenho
bool draw_borders = true;  // Desenhar arestas?
mesh->draw(wind, camera, draw_borders);
```

### Sistema de UI

```cpp
#include "ui.hpp"
using namespace ui;

// Criar janela da UI
auto window = std::make_unique<UISubWindow>(
    x, y,              // Posição
    width, height,     // Dimensões
    "Título"           // Nome da janela
);

// Adicionar widgets
window->add(std::make_unique<UIText>("Hello World"));
window->add(std::make_unique<UIInput>());
window->add(std::make_unique<UICheckbox>("Opção", false));

// Gerenciador de UI
UIManager ui_manager;
ui_manager.addWindow(std::move(window));
ui_manager.setGlobalHandler([](int ch){
    // Trata input global
});

// Loop
while(true){
    ui_manager.handleInput();
    ui_manager.draw();
}
```

### Funções Utilitárias

```cpp
// Produto escalar
double dot_product = dot(p1, p2);

// Produto vetorial
Point cross_product = cross(v1, v2);

// Normalização
Point normalized = normalize(v);

// Iluminação
double lighting = computeLighting(point, normal, light_pos, camera, window);

// Rotação de ponto
Point p;
global_rotate(p, angle_x, angle_y, angle_z);
```

## 💡 Exemplos

### Exemplo 1: Renderizar uma Esfera

```cpp
#include "lib/ui.hpp"
#include "lib/geometry.hpp"

using namespace objects;
using namespace form;
using namespace camera;
using namespace mini_lib;

int main(){
    Init();
    
    Wind w(100, 30, {' ','.',':','=','#','@'}, '#', 100, {20,20,-20}, 0.3);
    Camera cam(w, {0,0,-60});
    
    auto sphere = std::make_unique<ParametricSurface>(makeSphere(15, 40));
    
    while(true){
        wclear(w.win);
        int ch = getch();
        if(ch == 'q') break;
        
        // Câmera
        if(ch == 'w') cam.moveRelative(1,0,0);
        if(ch == 's') cam.moveRelative(-1,0,0);
        if(ch == 'a') cam.moveRelative(0,-1,0);
        if(ch == 'd') cam.moveRelative(0,1,0);
        
        // Renderizar
        sphere->draw(w, cam);
        
        w.clearBuffer();
    }
    
    endwin();
    return 0;
}
```

### Exemplo 2: Múltiplos Objetos

```cpp
#include "lib/ui.hpp"
#include "lib/geometry.hpp"

using namespace objects;
using namespace form;
using namespace camera;
using namespace mini_lib;

int main(){
    Init();
    
    Wind w(100, 40);
    Camera cam(w, {0,0,-100});
    
    std::vector<std::unique_ptr<Surface>> objects;
    
    auto cube = std::make_unique<Poliedro>(makeCube(10));
    cube->move(-30, 0, 0);
    objects.push_back(std::move(cube));
    
    auto sphere = std::make_unique<ParametricSurface>(makeSphere(10, 30));
    sphere->move(30, 0, 0);
    objects.push_back(std::move(sphere));
    
    auto torus = std::make_unique<ParametricSurface>(makeTorus(12, 4, 25));
    torus->move(0, 0, 20);
    objects.push_back(std::move(torus));
    
    while(true){
        wclear(w.win);
        int ch = getch();
        if(ch == 'q') break;
        
        // Controles câmera
        if(ch == 'w') cam.moveRelative(1,0,0);
        if(ch == 's') cam.moveRelative(-1,0,0);
        if(ch == KEY_LEFT) cam.angle(0,-0.05,0);
        if(ch == KEY_RIGHT) cam.angle(0,0.05,0);
        
        // Renderizar todos
        for(auto& obj : objects){
            obj->draw(w, cam);
        }
        
        w.clearBuffer();
    }
    
    endwin();
    return 0;
}
```

## 📁 Estrutura do Projeto

```
3D-ncurses-em-C-/
├── lib/
│   ├── window.hpp          # Classes base e funções utilitárias
│   ├── light_e_camera.hpp  # Câmera 3D e iluminação
│   ├── render.hpp          # Engine de renderização
│   ├── geometry.hpp        # Gerador de formas geométricas
│   └── ui.hpp              # Sistema de UI
├── src/
│   └── main.cpp            # Aplicação principal com editor
├── CMakeLists.txt          # Configuração CMake
├── LICENSE                 # Licença MIT
└── README.md               # Este arquivo
```

## 🏗️ Arquitetura

### Fluxo de Renderização

```
Input (teclado)
    ↓
Atualizar Câmera e Objetos
    ↓
Para cada objeto:
    ├─ Aplicar transformações (câmera)
    ├─ Projetar para 2D
    ├─ Calcular iluminação
    └─ Rasterizar (triângulos)
    ↓
Z-Buffer (teste de profundidade)
    ↓
Desenho de pixels (caracteres)
    ↓
Atualizar tela (ncurses)
```

### Classes Principais

| Classe | Propósito |
|--------|-----------|
| `Wind` | Contexto de renderização e z-buffer |
| `Camera` | Câmera 3D e projeção perspectiva |
| `Surface` | Classe base para objetos renderizáveis |
| `Poliedro` | Objetos compostos por faces poligonais |
| `ParametricSurface` | Superfícies definidas parametricamente |
| `UIManager` | Gerenciador de interface gráfica |

## 🐛 Troubleshooting

### ncurses não encontrado
```bash
# Ubuntu/Debian
sudo apt-get install libncurses-dev

# Fedora/RHEL
sudo dnf install ncurses-devel

# macOS
brew install ncurses
```

### Erro de compilação C++17
Verifique se seu compilador suporta C++17:
```bash
g++ --version  # Deve ser GCC 5.0+
clang --version  # Deve ser Clang 3.5+
```

### Renderização lenta
Reduza a resolução das superfícies:
```cpp
auto sphere = makeSphere(radius, 15);  // Em vez de 30
```

## 🔄 Estrutura do Código Principal

O `src/main.cpp` implementa:
- **Modo GAME**: Exploração visual
- **Modo EDITOR**: Criação e manipulação de cenas
- **HUD**: Interface visual com informações
- **Sistema de entidades**: Gerenciamento de objetos

## 📈 Futuras Melhorias

- [ ] Suporte a texturas ASCII
- [ ] Sistema de física
- [ ] Serialização de cenas (salvar/carregar)
- [ ] Mais primitivas geométricas
- [ ] Animações de keyframe
- [ ] Shaders customizáveis

## 📄 Licença

Este projeto está licenciado sob a [Licença MIT](LICENSE).

```
MIT License
Copyright (c) 2026 Lukkssskkk
```

## 🙋 Contribuições

Contribuições são bem-vindas! Sinta-se livre para:
- Reportar bugs
- Sugerir novas funcionalidades
- Submeter pull requests

## 📧 Contato

Para dúvidas ou sugestões, abra uma issue no repositório GitHub.

---

**Divirta-se renderizando 3D no terminal!** 🎨✨
