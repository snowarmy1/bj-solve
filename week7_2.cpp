#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int MOD=1000;

vector<vector<int>> A;
int N;

vector<vector<int>> multiply(const vector<vector<int>>&x,
                            const vector<vector<int>>&y){
    int n=x.size();
    vector<vector<int>> w(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {              
            int tik = x[i][k] % MOD;
            if (!tik) continue;
            for (int j = 0; j < n; ++j) {          
                w[i][j] = (w[i][j] + tik * (y[k][j] % MOD)) % MOD;
            }
        }
    }
    return w;
                            }

vector<vector<int>> pow_matrix(long long B){
    if (B==1){
        vector<vector<int>> base=A;
        for(int i=0; i<N; ++i){
            for(int j=0; j<N; ++j){
                base[i][j]%=MOD;
            }
        }
        return base;

        
    }
    vector<vector<int>> half=pow_matrix(B/2);
    vector<vector<int>> res=multiply(half,half);
    if(B%2==1) res=multiply(res,A);
    return res;
    
}

int main(){
    long long B;
    cin>>N>>B;
    A.assign(N, vector<int>(N));

    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            cin>>A[i][j];
        }
    }

    vector<vector<int>> ans=pow_matrix(B);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cout << ans[i][j] % MOD << (j + 1 == N ? '\n' : ' ');
        }
    }

    return 0;
}