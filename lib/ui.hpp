#pragma once

#include "window.hpp"
#include <memory>
#include <vector>
#include <string>
#include <cctype>

// ================= BASE =================

class UIObject{
protected:
    bool focused = false;
public:
    virtual ~UIObject() = default;

    virtual void draw(WINDOW* win, int x, int y, bool selected) {}

    virtual void onKey(int ch) {}

    virtual bool isSelectable() { return false; }

    void setFocus(bool f){ focused = f; }
};

// Texto puro da subwindow
class UIText : public UIObject {
    std::string txt;

public:
    UIText(std::string t): txt(t){}

    void draw(WINDOW* win, int x, int y, bool selected) override{
        mvwprintw(win, y, x, "%s", txt.c_str());
    }
};

//Entrada de dados via teclado
class UIInput : public UIObject {
    std::string text;

public:
    bool isSelectable() override {return true;}

    void draw(WINDOW* win, int x, int y, bool selected) override{
        if(selected) wattron(win, A_REVERSE);

        mvwprintw(win, y, x, "Input: %s", text.c_str());

        if(selected) wattroff(win, A_REVERSE);
    }

    void onKey(int ch) override{
        if(ch == KEY_BACKSPACE || ch == 127){
            if(!text.empty()) text.pop_back();
        }
        else if(isprint(ch)){
            text.push_back((char)ch);
        }
    }
};

//Objeto que dentro de uma subwindow, crie um checkbox
class UICheckbox : public UIObject {
    bool checked;
    std::string info;
public:
    UICheckbox(std::string text="\0", bool padrao=false){
        info = text;
        checked = padrao;
    }
    bool isSelectable() override { return true; }

    void draw(WINDOW* win, int x, int y, bool selected) override{
        if(selected) wattron(win, A_REVERSE);

        mvwprintw(win, y, x, "%s[%c]", info.c_str(),checked ? 'X' : ' ');

        if(selected) wattroff(win, A_REVERSE);
    }

    void onKey(int ch) override{
        if(ch == '\n' || ch == KEY_ENTER){
            checked = !checked;
        }
    }
};

//Criar subjanela para fazer seleções,edições e outros tipos de coisas
class UISubWindow{
private:
    WINDOW* win;
    int x, y, w, h;
    std::string name;

    std::vector<std::unique_ptr<UIObject>> objs;

    int selected = 0;
    int scroll = 0;

    bool focused = false;

public:
    UISubWindow(int px, int py, int width, int height, std::string title){
        x = px; y = py;
        w = width; h = height;
        name = title;

        win = newwin(h, w, y, x);
        keypad(win, TRUE);
    }

    void add(std::unique_ptr<UIObject> obj){
        objs.push_back(std::move(obj));
    }

    void setFocus(bool f){
        focused = f;
    }

    void handleInput(){
        if(!focused) return;

        int ch = wgetch(win);
        if(ch == ERR) return;

        // navegação
        if(ch == KEY_UP){
            do{
                selected = (selected - 1 + objs.size()) % objs.size();
            } while(!objs[selected]->isSelectable());
        }
        else if(ch == KEY_DOWN){
            do{
                selected = (selected + 1) % objs.size();
            } while(!objs[selected]->isSelectable());
        }

        // scroll
        else if(ch == '+'){
            scroll++;
        }
        else if(ch == '-'){
            scroll = std::max(0, scroll-1);
        }

        // input no objeto
        else{
            if(objs[selected]->isSelectable())
                objs[selected]->onKey(ch);
        }
    }

    void draw(){
        werase(win);
        box(win, 0, 0);
        if(focused) wattron(win, A_BOLD);
        mvwprintw(win, 0, 2, "[ %s ]", name.c_str());
        if(focused) wattroff(win, A_BOLD);
        int visible = h - 2;
        int line = 0;
        for(int i = scroll; i < (int)objs.size(); i++){
            if(line >= visible) break;

            bool sel = (i == selected);
            objs[i]->draw(win, 2, line+1, sel);

            line++;
        }
        wrefresh(win);
    }
    ~UISubWindow(){
        delwin(win);
    }
};