#include <bits/stdc++.h>
#include <kactl/Simplex.h>
using namespace std;

int main(){
    cout<<"Welcome User"<<endl;
    cout<<"Input us details of two player games and we'll give you optimal Probabilistic strategies of player 1 and 2"<<endl;
    int m,n;
    cout<<"Number of strategies Player 1 have: ";
    cin>>m;
    cout<<"Number of strategies Player 2 have: ";
    cin>>n;
    vvd Payoff(m,vd (n));
    cout<<endl;
    cout<<"Index strategies of player 1 and 2 from 0,1,2,..."<<endl;
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            cout<<"Give what Player 1 wins if 1 plays strategy "<<i<<" and 2 plays "<<j<<": ";
            cin>>Payoff[i][j];

            }
        }
    vvd A1(n+2,vd(m+2)),A2(m+2,vd(n+2));
    vd B1(n+2),C1(m+2,0),X1(m+2),X2(n+2);
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            A1[i][j] = -1*Payoff[j][i];

            }
        A1[i][m] = 1;
        A1[i][m+1] = -1;
        B1[i]=0;
        }
    
    for(int i=0;i<m;i++){
        A1[n][i]=1;
        A1[n+1][i]=-1;

        }
    A1[n][m]=0;
    A1[n+1][m]=0;
    A1[n][m+1]=0;
    A1[n+1][m+1]=0;
    B1[n]=1;
    B1[n+1]=-1;
    C1[m]=1;
    C1[m+1]=-1;
    
    double Optimalans = LPSolver(A1,B1,C1).solve(X1);

    for(int i=0;i<m+2;i++){
        for(int j=0;j<n+2;j++){
            A2[i][j] = -1*A1[j][i];
            }
        }
    B1[n]*=-1;
    B1[n+1]*=-1;
    C1[m]=-1;
    C1[m+1]=1;

    double poss = LPSolver(A2,C1,B1).solve(X2);

    cout<<"Optimal Expected Amount Player 1 gets = "<<Optimalans<<endl;;
    for(int i=0;i<m;i++){
        cout<<"Probability Player 1 uses for strategy "<<i<<": "<<X1[i]<<endl;
        }
    for(int i=0;i<n;i++){
        cout<<"Probability Player 2 uses for strategy "<<i<<": "<<X2[i]<<endl;
        }

    }
