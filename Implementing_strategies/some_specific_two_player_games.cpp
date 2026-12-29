#include <bits/stdc++.h>
#include <kactl/Simplex.h>
using namespace std;
using vvi = vector<vi>;
using vvvi = vector<vvi>;
using vvvvi = vector<vvvi>;
using vvvd = vector<vvd>;
using vvvvd = vector<vvvd>;

double ExpectedReturnP1(double& discount, vvvd& soln1,vvvd& soln2,vvd& memo,int& numstates,int time,vvi& numactions,vvvvd& probTransn,vvvvd& rewards,int curr){
    if(time == 0) return memo[curr][time]=0;
    if(!isnan(memo[curr][time])) return memo[curr][time];
    vvd Expect(numactions[curr][0],vd(numactions[curr][1],0));
    for(int a1=0;a1<numactions[curr][0];a1++){
        for(int a2=0;a2<numactions[curr][1];a2++){
            for(int s=0;s<numstates;s++){
                Expect[a1][a2]+=(probTransn[curr][s][a1][a2]*(rewards[curr][s][a1][a2]+discount*ExpectedReturnP1(discount,soln1,soln2,memo,numstates,time-1,numactions,probTransn,rewards,s)));
                
                }
            }
        }
    vvd A1(numactions[curr][1]+2,vd(numactions[curr][0]+2)),A2(numactions[curr][0]+2,vd(numactions[curr][1]+2));
    int m=numactions[curr][0],n=numactions[curr][1];
    vd B1(n+2,0), C1(m+2,0),X1(m+2),X2(n+2);
    for(int a2=0;a2<numactions[curr][1];a2++){
        for(int a1=0;a1<numactions[curr][0];a1++){
            A1[a2][a1] = -1*Expect[a1][a2];
            
            }
        A1[a2][numactions[curr][0]] = 1;
        A1[a2][numactions[curr][0]+1] = -1;

        }
    for(int a1=0;a1<m;a1++){
        A1[n][a1] = 1;
        A1[n+1][a1] = -1;
        }

    A1[n][m]=0;
    A1[n+1][m]=0;
    A1[n][m+1]=0;
    A1[n+1][m+1]=0;
    B1[n]++;
    B1[n+1]--;
    C1[m]++;
    C1[m+1]--;
    
    double Optimalans = LPSolver(A1,B1,C1).solve(X1);

    for(int a1=0;a1<m+2;a1++){
        for(int a2=0;a2<n+2;a2++){
            A2[a1][a2] = -1*A1[a2][a1];
            }
        }
    B1[n]*=-1;
    B1[n+1]*=-1;
    C1[m]=-1;
    C1[m+1]=1;
    double poss = LPSolver(A2,C1,B1).solve(X2);
    for(int a1=0;a1<m;a1++){
        soln1[curr][time][a1]=X1[a1];
        }
    for(int a2=0;a2<n;a2++){
        soln2[curr][time][a2]=X2[a2];
        }
    
    return memo[curr][time]=Optimalans;
    }

void Playing_Game(double& discount,vvvd& soln1,vvvd& soln2,vvd& memo,int& numstates,int time,vvi& numactions,vvvvd& probTransn,vvvvd& rewards,
                  const vector<string>& stateNames, const vector<vector<string>>& p1ActionNames, const vector<vector<string>>& p2ActionNames){
    if(time == 0) return;
    cout<<"\n--- Stages remaining: "<<time<<" ---"<<endl;
    cout<<"States: ";
    for(int s=0;s<numstates;s++){
        cout<<"["<<s<<": "<<stateNames[s]<<"]";
        if(s+1<numstates) cout<<"  ";
    }
    cout<<endl;

    int curr;
    while(true){
        cout<<"Give Index of current state (0-"<<(numstates-1)<<"): ";
        if(!(cin>>curr)) return;
        cout<<endl;
        if(curr >= 0 && curr < numstates) break;
        cout<<"Invalid state index. Please enter a number between 0 and "<<(numstates-1)<<"."<<endl;
    }

    double ans = ExpectedReturnP1(discount,soln1,soln2,memo,numstates,time,numactions,probTransn,rewards,curr);
    cout<<"State "<<curr<<" ("<<stateNames[curr]<<") -> Expected winning of player 1 under optimal play: "<< ans<<endl;
    for(int i=0;i<numactions[curr][0];i++){
        cout<<"  Player 1 uses probability "<<soln1[curr][time][i]<<" to action "<<i<<" ("<<p1ActionNames[curr][i]<<")"<<endl;
    }
    for(int i=0;i<numactions[curr][1];i++){
        cout<<"  Player 2 uses probability "<<soln2[curr][time][i]<<" to action "<<i<<" ("<<p2ActionNames[curr][i]<<")"<<endl;
    }
    Playing_Game(discount,soln1,soln2,memo,numstates,time-1,numactions,probTransn,rewards,stateNames,p1ActionNames,p2ActionNames);
}

struct GameTemplate{
    string name;
    string description;
    int numstates;
    vvi numactions;
    vector<string> stateNames;
    vector<vector<string>> p1ActionNames;
    vector<vector<string>> p2ActionNames;
    vvvvd probTransn;
    vvvvd rewards;
    int defaultStages;
    double defaultDiscount;
};

void printGameGuide(const GameTemplate& tmpl){
    cout<<"\n========================================"<<endl;
    cout<<"TEMPLATE: "<<tmpl.name<<endl;
    cout<<"Summary : "<<tmpl.description<<endl;
    cout<<"----------------------------------------"<<endl;
    for(int s=0;s<tmpl.numstates;s++){
        cout<<"State "<<s<<": "<<tmpl.stateNames[s]<<endl;
        cout<<"  Player 1 actions: ";
        for(int a1=0;a1<tmpl.numactions[s][0];a1++){
            cout<<a1<<"="<<tmpl.p1ActionNames[s][a1];
            if(a1+1<tmpl.numactions[s][0]) cout<<", ";
        }
        cout<<endl;
        cout<<"  Player 2 actions: ";
        for(int a2=0;a2<tmpl.numactions[s][1];a2++){
            cout<<a2<<"="<<tmpl.p2ActionNames[s][a2];
            if(a2+1<tmpl.numactions[s][1]) cout<<", ";
        }
        cout<<endl;

        if(tmpl.numstates == 1){
            cout<<"  Payoff to Player 1 (row = P1 action, col = P2 action):"<<endl;
            for(int a1=0;a1<tmpl.numactions[s][0];a1++){
                cout<<"    "<<a1<<" ("<<tmpl.p1ActionNames[s][a1]<<"): [ ";
                for(int a2=0;a2<tmpl.numactions[s][1];a2++){
                    cout<<tmpl.rewards[0][0][a1][a2];
                    if(a2+1<tmpl.numactions[s][1]) cout<<", ";
                }
                cout<<" ]"<<endl;
            }
        } else {
            cout<<"  Transitions & rewards to Player 1 from State "<<s<<":"<<endl;
            for(int a1=0;a1<tmpl.numactions[s][0];a1++){
                for(int a2=0;a2<tmpl.numactions[s][1];a2++){
                    cout<<"    (P1:"<<a1<<" "<<tmpl.p1ActionNames[s][a1]
                        <<", P2:"<<a2<<" "<<tmpl.p2ActionNames[s][a2]<<") -> ";
                    bool first = true;
                    for(int s2=0;s2<tmpl.numstates;s2++){
                        double p = tmpl.probTransn[s][s2][a1][a2];
                        if(p == 0) continue;
                        if(!first) cout<<" | ";
                        first = false;
                        cout<<"State "<<s2<<" ("<<tmpl.stateNames[s2]<<"): prob="<<p
                            <<", rew="<<tmpl.rewards[s][s2][a1][a2];
                    }
                    cout<<endl;
                }
            }
        }
    }
    cout<<"========================================\n"<<endl;
}

GameTemplate makeSingleStateTemplate(const string& name, const string& desc,
                                     const string& stateName,
                                     const vector<string>& p1Names,
                                     const vector<string>& p2Names,
                                     const vvd& payoff, int stages, double discount){
    int m = (int)payoff.size();
    int n = (int)payoff[0].size();
    GameTemplate t;
    t.name = name;
    t.description = desc;
    t.numstates = 1;
    t.numactions = {{m, n}};
    t.stateNames = {stateName};
    t.p1ActionNames = {p1Names};
    t.p2ActionNames = {p2Names};
    t.probTransn = vvvvd(1, vvvd(1, vvd(m, vd(n, 1.0))));
    t.rewards = vvvvd(1, vvvd(1, payoff));
    t.defaultStages = stages;
    t.defaultDiscount = discount;
    return t;
}

vector<GameTemplate> getTemplates(){
    vector<GameTemplate> templates;

    // 1. Matching Pennies
    templates.push_back(makeSingleStateTemplate(
        "Matching Pennies",
        "Classic 2x2 zero-sum game: P1 wins +1 on match, loses -1 on mismatch",
        "Coin Round",
        {"Heads", "Tails"},
        {"Heads", "Tails"},
        {{1, -1}, {-1, 1}},
        3, 0.9
    ));

    // 2. Rock-Paper-Scissors
    templates.push_back(makeSingleStateTemplate(
        "Rock-Paper-Scissors",
        "Symmetric 3x3 zero-sum game (+1 win, 0 draw, -1 loss)",
        "RPS Round",
        {"Rock", "Paper", "Scissors"},
        {"Rock", "Paper", "Scissors"},
        {{0, -1, 1}, {1, 0, -1}, {-1, 1, 0}},
        2, 1.0
    ));

    // 3. Asymmetric 1x3 All-Negative
    templates.push_back(makeSingleStateTemplate(
        "Asymmetric 1x3 (All-Negative)",
        "P1 has 1 forced move; P2 chooses among 3 negative payoffs for P1",
        "Forced Move",
        {"Only Move"},
        {"Mild (-5)", "Weak (-2)", "Punish (-10)"},
        {{-5, -2, -10}},
        2, 0.8
    ));

    // 4. Asymmetric 3x1 All-Negative
    templates.push_back(makeSingleStateTemplate(
        "Asymmetric 3x1 (All-Negative)",
        "P1 chooses among 3 negative payoffs; P2 has 1 forced move",
        "Escape Choice",
        {"Risky (-5)", "Best (-2)", "Worst (-10)"},
        {"Only Move"},
        {{-5}, {-2}, {-10}},
        2, 0.8
    ));

    // 5. Degenerate Duplicate Rows/Cols
    templates.push_back(makeSingleStateTemplate(
        "Degenerate Duplicate Rows/Cols (3x3)",
        "Matching Pennies with an extra duplicate Heads action for both players",
        "Redundant Pennies",
        {"Heads", "Tails", "Heads (Dup)"},
        {"Heads", "Tails", "Heads (Dup)"},
        {{1, -1, 1}, {-1, 1, -1}, {1, -1, 1}},
        2, 0.5
    ));

    // 6. Constant 1x1 Game
    templates.push_back(makeSingleStateTemplate(
        "Constant 1x1 Game",
        "Trivial 1x1 game where P1 always receives +5 each stage",
        "Fixed Payout",
        {"Play"},
        {"Play"},
        {{5}},
        3, 0.5
    ));

    // 7. 2-State Stochastic Markov Game (Low Stakes vs High Stakes)
    {
        GameTemplate t;
        t.name = "2-State Stochastic Markov Game";
        t.description = "2 states (Low Stakes / High Stakes), 2x2 actions with probabilistic state transitions";
        t.numstates = 2;
        t.numactions = {{2, 2}, {2, 2}};
        t.stateNames = {"Low Stakes", "High Stakes"};
        t.p1ActionNames = {{"Conservative", "Aggressive"}, {"Push", "Bluff"}};
        t.p2ActionNames = {{"Defend", "Counter"}, {"Call", "Fold"}};
        t.probTransn = vvvvd(2, vvvd(2));
        t.rewards = vvvvd(2, vvvd(2));
        // Transitions from state 0 -> state 0 and state 1
        t.probTransn[0][0] = {{0.8, 0.7}, {0.3, 0.5}};
        t.probTransn[0][1] = {{0.2, 0.3}, {0.7, 0.5}};
        t.rewards[0][0]    = {{1, -1}, {3, -2}};
        t.rewards[0][1]    = {{2,  0}, {-2, 4}};
        // Transitions from state 1 -> state 0 and state 1
        t.probTransn[1][0] = {{0.6, 0.9}, {0.4, 0.5}};
        t.probTransn[1][1] = {{0.4, 0.1}, {0.6, 0.5}};
        t.rewards[1][0]    = {{5,  2}, {-6, 4}};
        t.rewards[1][1]    = {{-3, 1}, {-1, 3}};
        t.defaultStages = 4;
        t.defaultDiscount = 0.9;
        templates.push_back(t);
    }

    // 8. 3-State Asymmetric Stochastic Game (2x3, 3x2, 2x2)
    {
        GameTemplate t;
        t.name = "3-State Asymmetric Stochastic Game";
        t.description = "3 states (Opening 2x3, Midgame 3x2, Endgame 2x2) with probabilistic transitions";
        t.numstates = 3;
        t.numactions = {{2, 3}, {3, 2}, {2, 2}};
        t.stateNames = {"Opening", "Midgame", "Endgame"};
        t.p1ActionNames = {{"Fast", "Slow"}, {"Attack", "Hold", "Flank"}, {"All-In", "Safe"}};
        t.p2ActionNames = {{"Guard", "Press", "Trap"}, {"Block", "Counter"}, {"Match", "Retreat"}};
        t.probTransn = vvvvd(3, vvvd(3));
        t.rewards = vvvvd(3, vvvd(3));
        // State 0 (2x3)
        t.probTransn[0][0] = {{0.5, 0.2, 0.4}, {0.1, 0.6, 0.3}};
        t.probTransn[0][1] = {{0.3, 0.6, 0.1}, {0.5, 0.2, 0.4}};
        t.probTransn[0][2] = {{0.2, 0.2, 0.5}, {0.4, 0.2, 0.3}};
        t.rewards[0][0]    = {{3, -2,  1}, {-4,  5, -1}};
        t.rewards[0][1]    = {{-1, 4, -3}, { 2, -2,  3}};
        t.rewards[0][2]    = {{2,  0,  5}, { 1, -1, -2}};
        // State 1 (3x2)
        t.probTransn[1][0] = {{0.4, 0.2}, {0.5, 0.3}, {0.1, 0.6}};
        t.probTransn[1][1] = {{0.4, 0.3}, {0.2, 0.5}, {0.3, 0.2}};
        t.probTransn[1][2] = {{0.2, 0.5}, {0.3, 0.2}, {0.6, 0.2}};
        t.rewards[1][0]    = {{2, -3}, {-1,  4}, { 3, -2}};
        t.rewards[1][1]    = {{-2, 1}, { 5, -1}, { 0,  2}};
        t.rewards[1][2]    = {{3,  4}, {-2,  0}, {-4,  1}};
        // State 2 (2x2)
        t.probTransn[2][0] = {{0.3, 0.5}, {0.2, 0.4}};
        t.probTransn[2][1] = {{0.3, 0.2}, {0.6, 0.1}};
        t.probTransn[2][2] = {{0.4, 0.3}, {0.2, 0.5}};
        t.rewards[2][0]    = {{4, -3}, {-1,  2}};
        t.rewards[2][1]    = {{-2, 3}, {-4,  4}};
        t.rewards[2][2]    = {{1, -1}, { 5, -3}};
        t.defaultStages = 4;
        t.defaultDiscount = 0.8;
        templates.push_back(t);
    }

    return templates;
}

int main(){
    cout<<"WELCOME USER"<<endl;
    cout<<"We are going to solve a general two player Markov game and play optimal nash equilibrias at each time"<<endl;

    vector<GameTemplate> templates = getTemplates();
    cout<<"\nChoose a game template (or 0 for custom manual input):"<<endl;
    cout<<"0. Custom Game (manual input)"<<endl;
    for(int i=0;i<(int)templates.size();i++){
        cout<<(i+1)<<". "<<templates[i].name<<" - "<<templates[i].description<<endl;
    }
    int choice;
    cout<<"Enter choice (0-"<<templates.size()<<"): ";
    cin>>choice;
    cout<<endl;

    int numstates;
    vvi numactions;
    vector<string> stateNames;
    vector<vector<string>> p1ActionNames, p2ActionNames;
    vvvvd probTransn, rewards;
    int numStage;
    double discount;

    if(choice >= 1 && choice <= (int)templates.size()){
        const GameTemplate& tmpl = templates[choice-1];
        numstates = tmpl.numstates;
        numactions = tmpl.numactions;
        stateNames = tmpl.stateNames;
        p1ActionNames = tmpl.p1ActionNames;
        p2ActionNames = tmpl.p2ActionNames;
        probTransn = tmpl.probTransn;
        rewards = tmpl.rewards;
        numStage = tmpl.defaultStages;
        discount = tmpl.defaultDiscount;

        printGameGuide(tmpl);
        cout<<"Use default stages ("<<numStage<<") and discount ("<<discount<<")? (1 = Yes, 0 = Custom): ";
        int useDefaults;
        cin>>useDefaults;
        cout<<endl;
        if(!useDefaults){
            cout<<"Give number of Stages this game will be played: ";
            cin>>numStage;
            cout<<endl;
            cout<<"Give discount factor (0 to 1, use 1 for no discount): ";
            cin>>discount;
            cout<<endl;
        }
    } else {
        cout<<"Give number of total states possible: ";
        cin>>numstates;
        cout<<endl;
        numactions = vvi(numstates,vi(2));
        stateNames.resize(numstates);
        p1ActionNames.resize(numstates);
        p2ActionNames.resize(numstates);
        cout<<"Index all states from 0,1... and always use these indices for further questions"<<endl;
        cout<<"*NOTE: No move available/playable is also considered action"<<endl;
        for(int i=0;i<numstates;i++){
            stateNames[i] = "State " + to_string(i);
            cout<<"Give number of actions available to player 1 for state "<<i<<": ";
            cin>>numactions[i][0];
            cout<<endl;
            cout<<"Give number of actions available to player 2 for state "<<i<<": ";
            cin>>numactions[i][1];
            cout<<endl;
            for(int a=0;a<numactions[i][0];a++) p1ActionNames[i].push_back("Action " + to_string(a));
            for(int a=0;a<numactions[i][1];a++) p2ActionNames[i].push_back("Action " + to_string(a));
            cout<<"Index all these actions also from 0,1,.... and use them for further questions"<<endl;
        }
        probTransn = vvvvd(numstates,vvvd(numstates));
        rewards = vvvvd(numstates,vvvd(numstates));
        for(int s1=0;s1<numstates;s1++){
            for(int s2=0;s2<numstates;s2++){
                probTransn[s1][s2] = vvd(numactions[s1][0],vd(numactions[s1][1]));
                rewards[s1][s2] = vvd(numactions[s1][0],vd(numactions[s1][1]));
                for(int a1=0;a1<numactions[s1][0];a1++){
                    for(int a2=0;a2<numactions[s1][1];a2++){
                        cout<<"Give probability of transition from state "<<s1;
                        cout<<" to state "<<s2<<" given that 1 played "<<a1<<" and 2 played "<<a2<<": ";
                        cin>>probTransn[s1][s2][a1][a2];
                        cout<<endl;
                        cout<<"Give amount rewarded to player 1(+ve or -ve) when these actions are played and this transn happens: ";
                        cin>>rewards[s1][s2][a1][a2];
                        cout<<endl;
                    }
                }
            }
        }
        cout<<"Give number of Stages this game will be played: ";
        cin>>numStage;
        cout<<endl;
        cout<<"Give discount factor (0 to 1, use 1 for no discount): ";
        cin>>discount;
        cout<<endl;
    }

    vvd memo(numstates,vd(numStage+1, NAN));
    vvvd soln1(numstates),soln2(numstates);
    for(int i=0;i<numstates;i++){
        soln1[i] = vvd(numStage+1,vd(numactions[i][0]));
        soln2[i] = vvd(numStage+1,vd(numactions[i][1]));
    }
    cout<<"Now let us Play Our game Optimally"<<endl;
    Playing_Game(discount,soln1,soln2,memo,numstates,numStage,numactions,probTransn,rewards,stateNames,p1ActionNames,p2ActionNames);
    
    return 0;
}
