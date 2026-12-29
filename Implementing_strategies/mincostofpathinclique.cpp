#include<bits/stdc++.h>
using namespace std;

/* 
    This program is for writing dp function calculating general deterministic problems.
    Problems which can be represented as a graph with n Nodes and each pair of nodes are connected by line.
    Each line is representing transition operation and has cost of performing it in time t,that cost id treated as length.
    Hence we are going to find min length/cost of path/sequence of transition from initial to final with time t. 
*/


long long int min_length(vector<vector<long long int>>& memo,int maxtime,vector<vector<vector<int>>>& cost,int& numState,int initial,int& last,int currtime){
    if(memo[initial][currtime] != -1) return memo[initial][currtime];
    if(initial == last) return memo[initial][currtime]=0;
    if(maxtime == 0) return memo[initial][currtime]=cost[initial][last][currtime];
    long long int a=-1;
    for(int i=0;i<numState;i++){
        if(i == initial) continue;
        long long int possans;
        possans = min_length(memo,maxtime-1,cost,numState,i,last,currtime+1);
        possans+=cost[initial][i][currtime];
        if(a == -1) a=possans;
        else a=min(a,possans);
        
        }
    return memo[initial][currtime]=a;

    }



int main(){
    cout<<"Welcome To our server, We here intend to answer your Problem, give us information and we'll give your transition minumum target cost"<<endl;
    int numStates;
    cout<<"Number of Total States possible: "<<endl;
    cin>>numStates;
    vector<vector<vector<int>>> cost(numStates,vector<vector<int>>(numStates,vector<int>(numStates,0)));
    map<int,int> index;
    cout<<"Index all states possible, if you want them in general 0,1,2... input YES else NO and give indexs"<<endl;
    string s;
    cin>>s;
    bool b;
    if(s == "YES") b=1;
    else b=0;
    for(int i=0;i<numStates;i++){
        if(b) index[i]=i;
        else{
            int k;
            cin>>k;
            index[k]=i;
            }
        
        }
    cout<<"Give Cost of transition from each pair of states with time t, time represents number of operations held previous initial state(0 if its first), input 1st initial state then final state and then time and then cost"<<endl;
    for(int i=0;i<numStates;i++){
        for(int k=0;k<numStates-1;k++){
            for(int j=0;j<numStates;j++){
                int s1,s2,t;
                cin>>s1>>s2>>t;
                cin>>cost[index[s1]][index[s2]][t];
                }
            }
        }
    cout<<"Give initial State and Final state"<<endl;
    int ini,fin;
    cin>>ini>>fin;
    
    vector<vector<long long int>> memo(numStates,vector<long long int>(numStates,-1));

    cout<<"Answer is: "<<min_length(memo,numStates-1,cost,numStates,index[ini],index[fin],0);

    }

/* Note just by removing time condn this works for general problems of transition and works even fast
 */
