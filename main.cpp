#include <iostream>
#include <vector>
#include "npc.h"


class Editor{
    vector<NPC*> npcs;
public:
    ~Editor(){ for(auto p:npcs) delete p; }

    void addNPC(const std::string& type, const std::string& name, double x, double y){
        if(x < 0 || x > 500 || y < 0 || y > 500) return;
        NPC* npc = NPCFactory::create(type, name, x, y);
        if (npc) npcs.push_back(npc);
    }

    void print(){
        for(auto n: npcs)
            std::cout << n -> getType() << " " << n -> getName() << " (" << n -> getX() << "," << n -> getY() << ")\n";
    }

    void save(const std::string& fn){
        ofstream f(fn);
        for(auto n:npcs)
            f << n -> getType() << " " << n -> getName() << " " << n -> getX() << " " << n -> getY() << "\n";
    }

    void load(const std::string& fn){
        for(auto p: npcs) delete p; npcs.clear();
        ifstream f(fn);
        std::string t, n; 
        double x, y;
        while(f >> t >> n >> x >> y)
            addNPC(t, n, x, y);
    }

    void fight(double d){
        FightVisitor fv(d);
        ConsoleObserver co;
        LogObserver lo;
        fv.addObserver(&co);
        fv.addObserver(&lo);
        fv.process(npcs);
    }
};

int main(){
    Editor e;
    e.addNPC("Разбойник", "R1", 10, 10);
    e.addNPC("Оборотень", "W1", 12, 10);
    e.addNPC("Орк", "O1", 300, 300);

    e.print();
    e.fight(5);
    std::cout << "После боя:\n";
    e.print();
    return 0;
}
