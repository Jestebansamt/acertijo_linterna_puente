
#include <bits/stdc++.h>
using namespace std;
 
vector<int> t = {1,2,5,10};

/* 
Los estados del problema se determinan como las 2^5 posibilidades junto con el costo que llevó llegar a ese estado.  
No es lo mismo tener el estado 10011 en 5 minutos que tenerlo en 50 minutos, es necesario diferenciarlos.  
Restringimos el tiempo máximo a 100 minutos para reducir el espacio de estados.
*/
vector<vector<int>> memo(32, vector<int>(100,-1));

int dp(int mask, int acum){

    if(acum >= 100) return 1e8;
    if(memo[mask][acum] != -1) return memo[mask][acum];

    // Caso base - todos los bits encendidos (todas las personas cruzaron)
    if(mask == 31) return 0;
    
    int r = 1e9;
    memo[mask][acum] = 0;

    for(int i=0;i<4;++i){

        int currMask = mask;
        /* 
           Si la linterna y la persona i están del mismo lado (ambos encendidos o ambos apagados),  
           entonces se prueba mandar 1 persona o 2 personas (acciones posibles del problema).  
           El costo de la acción se determina como el máximo tiempo del conjunto de personas que cruzaron el puente.
        */

        if( ((currMask >> 4) & 1 ) == ((currMask >> i) & 1) ){

            // Se cambia la linterna de lado
            currMask ^= (1 << 4); 
            
            // 1 persona - se representa cambiando el bit i
            currMask ^= (1 << i);   
            r = min(dp(currMask, acum + t[i]) + t[i], r) ;
            
            for(int j = i+1; j < 4; ++j){

                int mask2 = currMask;
                if(!(mask2 & (1 << j))){

                    // 2 personas - se representa cambiando el bit i y j
                    mask2 ^= (1 << j);
                    int val = max(t[i], t[j]); 
                    r = min(dp(mask2, acum + val) + val, r);
                }
            }
        }   
    }

    memo[mask][acum] += r;
    return memo[mask][acum];

}

void solve() {
    
    int n = 4;
    int ans = 1e9;
    for(int i=0;i<n;++i){
        int mask = 0;
        mask |= (1 << 4);
        mask |= (1 << i);
        ans = min(dp(mask, 0) + t[i], ans);
        
        for(int j = i+1; j < n; ++j){
           int curMask = mask;
            curMask |= (1 << j);
            int val = max(t[i], t[j]);
            ans = min(dp(curMask, val) + val, ans);
        }
    }
    
    cout << ans << " ";
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
 
    solve();
    return 0;
}
