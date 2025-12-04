#ifndef NPC_H
#define NPC_H
#include <string>
#include <vector>
#include <fstream>
using namespace std;

class Observer {
public:
    virtual void onKill(const string& killer, const string& victim) = 0;
    virtual ~Observer(){}
};

class NPC {
protected:
    string name;
    double x, y;
public:
    NPC(const string& n, double xx, double yy): name(n), x(xx), y(yy) {}
    virtual string getType() const = 0;
    virtual bool canKill(const NPC* other) const = 0;
    string getName() const { return name; }
    double getX() const { return x; }
    double getY() const { return y; }
    virtual ~NPC(){}
};

class Robber : public NPC {
public:
    Robber(const string& n, double x, double y);
    string getType() const;
    bool canKill(const NPC* other) const;
};

class Orc : public NPC {
public:
    Orc(const string& n, double x, double y);
    string getType() const;
    bool canKill(const NPC* other) const;
};

class Werewolf : public NPC {
public:
    Werewolf(const string& n, double x, double y);
    string getType() const;
    bool canKill(const NPC* other) const;
};

class NPCFactory{
public:
    static NPC* create(const string& type, const string& name, double x, double y);
};

class FightVisitor{
    vector<Observer*> observers;
    double dist;
public:
    FightVisitor(double d);
    void addObserver(Observer* obs);
    void process(vector<NPC*>& npcs);
};

class LogObserver : public Observer{
    ofstream log;
public:
    LogObserver();
    ~LogObserver();
    void onKill(const string& killer, const string& victim);
};

class ConsoleObserver : public Observer{
public:
    void onKill(const string& killer, const string& victim);
};

#endif
