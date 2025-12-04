#include "npc.h"
#include <gtest/gtest.h>
#include <vector>

TEST(NPCCreation, FactoryCreatesCorrectTypes){
    NPC* r = NPCFactory::create("Разбойник", "R1", 10, 10);
    NPC* o = NPCFactory::create("Орк", "O1", 20, 20);
    NPC* w = NPCFactory::create("Оборотень", "W1", 30, 30);

    ASSERT_NE(r, nullptr);
    ASSERT_NE(o, nullptr);
    ASSERT_NE(w, nullptr);

    EXPECT_EQ(r->getType(), "Разбойник");
    EXPECT_EQ(o->getType(), "Орк");
    EXPECT_EQ(w->getType(), "Оборотень");

    delete r;
    delete o;
    delete w;
}

TEST(NPCKillRules, KillLogic){
    Robber r("R", 0, 0);
    Orc o("O", 0, 0);
    Werewolf w("W", 0, 0);

    EXPECT_TRUE(r.canKill(&w));
    EXPECT_FALSE(r.canKill(&o));

    EXPECT_TRUE(o.canKill(&r));
    EXPECT_FALSE(o.canKill(&w));

    EXPECT_TRUE(w.canKill(&r));
    EXPECT_FALSE(w.canKill(&o));
}

TEST(FightTest, FightResolution){
    vector<NPC*> npcs;
    npcs.push_back(new Robber("R1", 0, 0));
    npcs.push_back(new Werewolf("W1", 1, 1));

    FightVisitor fv(5);
    ConsoleObserver co;
    fv.addObserver(&co);
    fv.process(npcs);

    ASSERT_EQ(npcs.size(), 1);
    EXPECT_EQ(npcs[0]->getType(), "Разбойник");

    delete npcs[0];
}

TEST(FightTest, OrcKillsRobber){
    vector<NPC*> npcs;
    npcs.push_back(new Orc("O1", 0, 0));
    npcs.push_back(new Robber("R1", 1, 1));

    FightVisitor fv(5);
    ConsoleObserver co;
    fv.addObserver(&co);
    fv.process(npcs);

    ASSERT_EQ(npcs.size(), 1);
    EXPECT_EQ(npcs[0]->getType(), "Орк");

    delete npcs[0];
}
