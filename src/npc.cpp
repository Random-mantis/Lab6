#include "npc.h"
#include <cmath>
#include <iostream>

Robber::Robber(const string& n, double x, double y) : NPC(n, x, y) {}

string Robber::getType() const { 
    return "Разбойник"; 
}

bool Robber::canKill(const NPC* other) const { 
    return other->getType() == "Оборотень"; 
}

Orc::Orc(const string& n, double x, double y) : NPC(n, x, y) {}

string Orc::getType() const { 
    return "Орк"; 
}

bool Orc::canKill(const NPC* other) const { 
    return other->getType() == "Разбойник"; 
}

Werewolf::Werewolf(const string& n, double x, double y) : NPC(n, x, y) {}

string Werewolf::getType() const { 
    return "Оборотень"; 
}

bool Werewolf::canKill(const NPC* other) const { 
    return other->getType() == "Разбойник"; 
}

NPC* NPCFactory::create(const string& type, const string& name, double x, double y){
    if(type == "Разбойник") return new Robber(name, x, y);

    if(type == "Орк") return new Orc(name, x, y);

    if(type == "Оборотень") return new Werewolf(name, x, y);
    return nullptr;
}

FightVisitor::FightVisitor(double d) : dist(d) {}

void FightVisitor::addObserver(Observer* obs){ 
    observers.push_back(obs); 
}

void FightVisitor::process(vector<NPC*>& npcs){
    bool changed = true;
    while(changed){
        changed = false;
        for(size_t i = 0; i < npcs.size() && !changed; i++){
            for(size_t j = i + 1; j < npcs.size() && !changed; j++){
                NPC* a = npcs[i]; 
                NPC* b = npcs[j];
                double dx = a -> getX() - b -> getX();
                double dy = a -> getY() - b -> getY();
                if(sqrt(dx * dx + dy * dy) <= dist){
                    
                    bool a_k = a -> canKill(b);
                    bool b_k = b -> canKill(a);

                    if (a_k) {
                        for (auto o : observers) o->onKill(a->getName(), b->getName());
                        delete b;
                        npcs.erase(npcs.begin() + j);
                        changed = true;
                        break;
                    }

                    if (b_k) {
                        for (auto o : observers) o -> onKill(b -> getName(), a -> getName());
                        delete a;
                        npcs.erase(npcs.begin() + i);
                        changed = true;
                        break;
                    }
                }
            }
        }
    }
}

LogObserver::LogObserver(){ 
    log.open("log.txt", ios::app); 
}

LogObserver::~LogObserver(){ 
    log.close(); 
}

void LogObserver::onKill(const string& killer, const string& victim){ 
    log << killer << " убил " << victim << "\n"; 
}

void ConsoleObserver::onKill(const string& killer, const string& victim){ 
    std::cout << killer << " убил " << victim << "\n"; 
}
