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

void Playing_Game(double& discount,vvvd& soln1,vvvd& soln2,vvd& memo,int& numstates,int time,vvi& numactions,vvvvd& probTransn,vvvvd& rewards){
    if(time == 0) return;
    int curr;
    cout<<"Give Index of current state: ";
    cin>>curr;
    cout<<endl;
    
    double ans = ExpectedReturnP1(discount,soln1,soln2,memo,numstates,time,numactions,probTransn,rewards,curr);
    cout<<"Expected winning of player 1 under optimal play: "<< ans<<endl;
    for(int i=0;i<numactions[curr][0];i++){
        cout<<"Player 1 uses probability "<<soln1[curr][time][i]<<" to action "<<i<<endl;

        }
    for(int i=0;i<numactions[curr][1];i++){
        cout<<"Player 2 uses probability "<<soln2[curr][time][i]<<" to action "<<i<<endl;
        
        }
    Playing_Game(discount,soln1,soln2,memo,numstates,time-1,numactions,probTransn,rewards);
    
    }



int main(){
    cout<<"WELCOME USER"<<endl;
    cout<<"We are going to solve a general two player Markov game and play optimal nash equilibrias a each time"<<endl;
    int numstates;
    cout<<"Give number of total states possible: ";
    cin>>numstates;
    cout<<endl;
    vvi numactions(numstates,vi(2));
    cout<<"Index all states from 0,1... and always use these indices for further questions"<<endl;
    cout<<"*NOTE: No move available/playable is also considered action"<<endl;
    for(int i=0;i<numstates;i++){
        cout<<"Give number of actions available to player 1 for state "<<i<<": ";
        cin>>numactions[i][0];
        cout<<endl;
        cout<<"Give number of actions available to player 2 for state "<<i<<": ";
        cin>>numactions[i][1];
        cout<<endl;
        cout<<"Index all these actions also from 0,1,.... and use them for further questions"<<endl;
        
        }
    vvvvd probTransn(numstates,vvvd(numstates)), rewards(numstates,vvvd(numstates));
    for(int s1=0;s1<numstates;s1++){
        for(int s2=0;s2<numstates;s2++){
            probTransn[s1][s2] = vvd(numactions[s1][0],vd(numactions[s1][1]));
            rewards[s1][s2] = vvd(numactions[s1][0],vd(numactions[s1][1]));
            for(int a1=0;a1<numactions[s1][0];a1++){
                for(int a2=0;a2<numactions[s1][1];a2++){
                    cout<<"Give probability of transition from state "<<s1;
                    cout<<" to state "<<s2<<" given that 1 played "<<a1<<" and 2 played "<<a2<<": ";
                    cin>>probTransn[s1][s2][a1][a2];;
                    cout<<endl;
                    cout<<"Give amount rewarded to player 1(+ve or -ve) when these actions are played and this transn happens: ";
                    cin>>rewards[s1][s2][a1][a2];
                    cout<<endl;

                    }
                }
            }
        
        }
    int numStage;
    double discount;
    cout<<"Give number of Stages this game will be played: ";
    cin>>numStage;
    cout<<endl;
    cout<<"Give discount if any: ";
    cin>>discount;
    cout<<endl;
    vvd memo(numstates,vd(numStage+1, NAN));
    vvvd soln1(numstates),soln2(numstates);
    for(int i=0;i<numstates;i++){
        soln1[i] = vvd(numStage+1,vd(numactions[i][0]));
        soln2[i] = vvd(numStage+1,vd(numactions[i][1]));
        
        }
    cout<<"Now let us Play Our game Optimally"<<endl;
    Playing_Game(discount,soln1,soln2,memo,numstates,numStage,numactions,probTransn,rewards);
    
    return 0;
    }


