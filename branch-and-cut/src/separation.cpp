#include "separation.h"
#include <limits>

// Função auxiliar para obter o valor da aresta, considerando que estamos trabalhando com uma
// matriz triangular
double get_valor(int i, int j, double **x) {
    if (i == j)
        return 0;
    if (i < j)
        return x[i][j];
    return x[j][i];
}

vector <vector<int> > MaxBack(double** x, int n)
{
    vector <vector<int> > violadas;

    // Calculando vetor delta
    vector<double> delta(n, 0.0);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            delta[i] += x[i][j];
            delta[j] += x[i][j];
        }
    }

    // Executando a heurística Max-Back para cada vértice
    for (int v = 0; v < n; v++) {
        vector<bool> check_S(n, false);
        vector<int> Sk;

        // Inserindo o vértice v no conjunto S0
        check_S[v] = true;
        Sk.push_back(v);

        // Armazenando o peso para cada aresta que liga j a S0
        vector<double> maxback_val(n, 0.0);
        for (int j = 0; j < n; ++j) {
            if (j != v) {
                maxback_val[j] = get_valor(v, j, x);
            }
        }

        // Armazenando corte atual como o menor corte até o momento
        double cut_val = delta[v];
        double mincut_val = cut_val;
        vector<int> S = Sk;

        // Iterando enquanto S não for igual a V
        for (int k = 1; k < n - 1; ++k) {
            int best_v = -1;
            double best_mb = -numeric_limits<double>::infinity();

            // Procurando vértice que possui mais ligações com Sk-1
            for (int j = 0; j < n; ++j) {
                if (!check_S[j] && maxback_val[j] > best_mb) {
                    best_mb = maxback_val[j];
                    best_v = j;
                }
            }

            
            // Inserindo o vértice encontrado
            check_S[best_v] = true;
            Sk.push_back(best_v);

            // Atualizando o valor do corte atual
            cut_val = cut_val + delta[best_v] - 2.0 * maxback_val[best_v];

            // Atualizando maxback para todos os vértices de fora do corte
            for (int j = 0; j < n; j++) {
                if (!check_S[j]) {
                    maxback_val[j] += get_valor(best_v, j, x);
                }
            }

            // Verifica se corte atual é melhor que o anterior
            if (cut_val < mincut_val) {
                mincut_val = cut_val;
                S = Sk;
            }
        }

        // Adiciona o corte se violar alguma restrição
        if (mincut_val < 2.0 - EPSILON && S.size() >= 2 && S.size() <= static_cast<size_t>(n - 2)) {
            sort(S.begin(), S.end());

            if (find(violadas.begin(), violadas.end(), S) == violadas.end()) {
                violadas.push_back(S);
            }
        }
    }

    // Retorna todos os cortes que violam restrições
    return violadas;
}



vector <vector<int> > MinCut(double** x, int n) {

    vector <vector<int> > violadas;

    // Criando matriz para alocar o peso das arestas. A matriz vai ser modificada durante a execução
    vector<vector<double> > w(n, vector<double>(n));

    
    for (int i=0; i<n; i++) {
        for (int j = 0; j<n; j++) {
            w[i][j] = get_valor(i, j, x);
        }
    }

    // Criando vetor para verificar se o vértice ainda existe na versão diminuída do grafo
    vector<bool> active(n, true);

    // Criando um vetor para armazenar quais vértices originais pertencem a cada vértice contraído
    vector<vector<int> > clusters(n);

    // Inicialmente, cada vértice contém apenas a ele mesmo
    for (int i = 0; i < n; ++i) {
        clusters[i].push_back(i);
    }

    
    double mincut_val = numeric_limits<double>::infinity();
    vector<int> S;

    // Iterando para contrair um par de vértices em um único por vez
    for (int k=0; k<n-1; k++) {
        
        int ativos = 0;
        int v_inicial=-1;

        for (int i=0; i<n; i++) {
            // Verificando se o vértice i ainda está ativo
            if (active[i]) {
                // Incrementando a quantidade de vértices ativos restantes
                ativos++;
                // Se ainda não foi escolhido um nó inicial para esta iteração
                // Define i como o vértice inicial
                if (v_inicial == -1)                 
                    v_inicial = i;
            }
        }    

        
        vector<bool> check_S(n, false);
        vector<double> maxback_val(n, 0.0);

        // Marca o vértice inicial como pertencente ao conjunto
        check_S[v_inicial] = true;

        for (int j=0; j<n; j++) {
            // Armazenando o peso para cada aresta que liga j ativo a S0
            if (active[j] && !check_S[j])
                maxback_val[j] = w[v_inicial][j];
            
        }

        
        int prev_added = v_inicial;
        int last_added = v_inicial;
        double last_mb = 0.0;

        
        for (int step=1; step<ativos; step++) {
            int best_u;
            double best_mb = -numeric_limits<double>::infinity();

            // Procurando vértice ainda ativo com mais conexões
            for (int j=0; j<n; j++) {
                
                if (active[j] && !check_S[j] && maxback_val[j] > best_mb) {
                    best_mb = maxback_val[j];
                    best_u = j;
                }
            }            

            // Incluindo vértice com mais ligações no conjunto
            check_S[best_u] = true;
            // Atualizando o penúltimo vértice adicionado com o antigo último vértice
            prev_added = last_added;
            // Atualizando o último vértice adicionado com best_u
            last_added = best_u;
            // Atualizando last_mb com o valor de conexão de best_u
            last_mb = best_mb;

            // Percorre todos os vértices j de 0 até n - 1 para atualizar suas conexões acumuladas
            for (int j=0; j<n; j++) {
                if (active[j] && !check_S[j]) 
                    maxback_val[j] += w[best_u][j];
                
            }
        }

        
        int s=prev_added;
        int t=last_added;

        // Calculando o valor do corte atual
        double cut_val = 0;

        for (int j = 0; j < n; ++j){
            
            if (active[j] && j != t)
                cut_val += w[t][j];
            
        }
        

        // Atualizando menor corte encontrado
        if (cut_val < mincut_val) {
            mincut_val = cut_val;
            S = clusters[t];
        }

        // Contraindo t em s
        for (int j = 0; j < n; ++j) {
            if (active[j] && j != s && j != t) {
                w[s][j] += w[t][j];
                w[j][s] = w[s][j];
            }
        }

        
        for (int idx:clusters[t]) {
            clusters[s].push_back(idx);
        }
        active[t] = false;
    }

    // Adiciona o corte se violar alguma restrição
    if (n >= 2 && mincut_val < 2.0 - EPSILON && S.size() >= 2 && S.size() <= (n - 2)){
        sort(S.begin(), S.end());
        violadas.push_back(S);
    }

    return violadas;
}