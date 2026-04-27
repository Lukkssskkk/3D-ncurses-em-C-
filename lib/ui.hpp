#pragma once
#include"window.hpp"

namespace ui {

class UIObject{
protected:
    bool focused = false;

public:
    virtual ~UIObject() = default;

    virtual void draw(WINDOW* win, int x, int y, bool selected) {}
    virtual void onKey(int ch) {}
    virtual bool isSelectable(){ return false; }

    void setFocus(bool f){ focused = f; }
};

class UIText : public UIObject{
    std::string txt;

public:
    UIText(std::string t): txt(t){}

    void draw(WINDOW* win, int x, int y, bool selected) override{
        mvwprintw(win, y, x, "%s", txt.c_str());
    }
};

class UIInput : public UIObject{
    std::string text;

public:
    bool isSelectable() override { return true; }

    void draw(WINDOW* win, int x, int y, bool selected) override{
        if(selected) wattron(win, A_REVERSE);

        mvwprintw(win, y, x, "Input: %s_", text.c_str());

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

class UICheckbox : public UIObject{
    bool checked = false;
    std::string info;

public:
    UICheckbox(std::string txt="", bool def=false){
        info = txt;
        checked = def;
    }

    bool isSelectable() override { return true; }

    void draw(WINDOW* win, int x, int y, bool selected) override{
        if(selected) wattron(win, A_REVERSE);

        mvwprintw(win, y, x, "%s [%c]", info.c_str(), checked ? 'X':' ');

        if(selected) wattroff(win, A_REVERSE);
    }

    void onKey(int ch) override{
        if(ch == '\n' || ch == KEY_ENTER){
            checked = !checked;
        }
    }
};

class UISubWindow{
private:
    WINDOW* win;
    int x,y,w,h;
    std::string name;

    std::vector<std::unique_ptr<UIObject>> objs;

    int selected = 0;
    int scroll = 0;
    bool focused = false;

public:
    UISubWindow(int px,int py,int width,int height,std::string title){
        x=px; y=py; w=width; h=height;
        name = title;

        win = newwin(h,w,y,x);
        keypad(win, TRUE);
        nodelay(win, TRUE);
    }

    void add(std::unique_ptr<UIObject> obj){
        objs.push_back(std::move(obj));
    }

    void setFocus(bool f){ focused = f; }

    void handleInput(int ch){
        if(!focused || objs.empty()) return;

        if(ch == KEY_UP){
            int tries=0;
            do{
                selected = (selected - 1 + objs.size()) % objs.size();
                tries++;
            } while(!objs[selected]->isSelectable() && tries < objs.size());
        }
        else if(ch == KEY_DOWN){
            int tries=0;
            do{
                selected = (selected + 1) % objs.size();
                tries++;
            } while(!objs[selected]->isSelectable() && tries < objs.size());
        }
        else if(ch == '+'){
            scroll = std::min(scroll+1,(int)objs.size()-1);
        }
        else if(ch == '-'){
            scroll = std::max(0,scroll-1);
        }
        else{
            if(objs[selected]->isSelectable())
                objs[selected]->onKey(ch);
        }
    }

    void draw(){
        werase(win);
        box(win,0,0);

        if(focused) wattron(win,A_BOLD);
        mvwprintw(win,0,2,"[ %s ]",name.c_str());
        if(focused) wattroff(win,A_BOLD);

        int visible = h-2;
        int line=0;

        for(int i=scroll;i<objs.size();i++){
            if(line>=visible) break;

            bool sel = focused && (i==selected);
            objs[i]->draw(win,2,line+1,sel);

            line++;
        }

        wrefresh(win);
    }

    ~UISubWindow(){
        delwin(win);
    }
};

class UIManager{
private:
    std::vector<std::unique_ptr<UISubWindow>> windows;
    int focused = -1;
    std::function<void(int)> globalHandler;
public:

    void setGlobalHandler(std::function<void(int)> fn){
        globalHandler = fn;
    }
    void addWindow(std::unique_ptr<UISubWindow> w){
        if(windows.empty()) focused = 0;
        windows.push_back(std::move(w));
    }
    void nextFocus(){
        if(windows.empty()) return;
        focused = (focused + 1) % windows.size();
    }
    void handleInput(){
        int ch = getch();
        if(ch == ERR) return;

        // ESC sempre funciona
        if(ch == 'q'){
            endwin();
            exit(0);
        }

        // TAB troca UI
        if(ch == 27){
            nextFocus();
            return;
        }

        // ================= UI =================
        if(focused != -1){
            for(int i=0;i<windows.size();i++)
                windows[i]->setFocus(i==focused);

            windows[focused]->handleInput(ch);
        }

        // ================= GLOBAL (3D, etc) =================
        if(globalHandler){
            globalHandler(ch);
        }
    }

    void draw(){
        for(auto &w : windows)
            w->draw();
    }
};

}