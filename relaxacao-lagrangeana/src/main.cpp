#include <iostream>
#include <vector>
#include <list>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include "Data.h"
#include "Kruskal.h"


using namespace std;


double INF_LB = numeric_limits<double>::infinity();
double EPS = 1e-5;

    

pair<int, int> normalized_edge(int u, int v) { // Função para garantir que a aresta (1, 2) seja tratada como a aresta (2, 1) e vice versa
    return (u < v) ? pair<int, int>{u, v} : pair<int, int>{v, u};
}


struct Node {
    vector<pair<int, int>> forbidden_arcs; // lista com todas as arestas que formam um ciclo não hamiltoniano
    vector<double> lambda; // vetor de penalizadores
    double lower_bound; // Melhor lower bound encontrado para aquele nó
    vector<pair<int, int>> best_1tree; // Árvore geradora mínima com a inclusão de duas arestas com o vértice 0
    vector<int> degrees; // Vetor com o grau de cada vértice
    bool feasible; // Variável booleana que checa se a solução é viável
    double tour_cost=INF_LB; // Custo do ciclo hamiltoniano

    bool operator<(const Node& other) const {
        return lower_bound > other.lower_bound;
    }
};

// Resolve o dual lagrangeano usando uma 1-tree.
// Arestas proibidas são detectadas após o Kruskal.
void solveLagrangianDual(Node& node, double** cost, int n, double upper_bound, Node& solucao) {
    // Inicializando os parâmetros vazios
    node.feasible = false;
    node.tour_cost = INF_LB;
    node.lower_bound = -INF_LB;
    node.best_1tree.clear();
    node.degrees.assign(n, 0);

    if (node.lambda.empty()){ 
        // Inicializa o vetor de penalizadores com zero
        node.lambda.assign(n, 0.0);
    }
    vector<vector<bool>> forbidden(n, vector<bool>(n, false));
    for (const auto& e : node.forbidden_arcs) {
        // verifica a existência de arcos proibidos
        forbidden[e.first][e.second] = true;
        forbidden[e.second][e.first] = true;
    }

    double max_abs_cost = 0.0, max_abs_lambda = 0.0;
    for (int i = 0; i < n; ++i) {
        max_abs_lambda = max(max_abs_lambda, abs(node.lambda[i]));
        for (int j = 0; j < n; ++j)
            max_abs_cost = max(max_abs_cost, abs(cost[i][j]));
    }
        
    const double forbidden_cost = max(1e12, max_abs_cost + 4.0 * max_abs_lambda + 1e6);

    double best_dual = -INF_LB;
    vector<double> best_lambda = node.lambda;
    vector<pair<int, int>> best_tree;
    vector<int> best_degrees(n, 0);
    bool found_tour = false;
    vector<pair<int, int>> best_tour;
    double best_tour_cost = INF_LB;

    double epsilon = 1.0;
    const double epsilon_min = 1e-5;
    // int no_improvement = 0;
    int k=0;
    //const int max_no_improvement = 15;
    const int k_max = 30;

    while (true) {
            
        // Kruskal recebe uma matriz de custos modificados para os vértices 1..n-1.
        vvi modified(n - 1, vector<double>(n - 1, 0.0));
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < n; j++) {
                if (i == j) {
                    // Proibindo autoarestas
                    modified[i - 1][j - 1] = forbidden_cost;
                } 
                else if (forbidden[i][j]) {
                    // Colocando um peso infinito nas arestas proibidas para que o Kruskal as ignore
                    modified[i - 1][j - 1] = forbidden_cost;
                } 
                else {
                    // Aplicando o vetor de penalizadores ao custo da aresta
                    modified[i - 1][j - 1] = cost[i][j] - node.lambda[i] - node.lambda[j];
                    
                }
            }
        }

        Kruskal kruskal(modified);
        
        double mst_cost = kruskal.MST(n - 1);
        vii mst_edges = kruskal.getEdges();

        // A MST deve possuir exatamente n-2 arestas
        bool valid_tree = (mst_edges.size() == n - 2);
        vector<pair<int, int>> current_edges; // Vetor que salva as arestas utilizadas
        current_edges.reserve(n); 
        vector<int> degrees(n, 0);  // Vetor que salva o grau de cada vértice
        double modified_tree_cost = 0.0; // Variável com o custo total da árvore

        // Checando se a árvore gerada não possui arestas proibidas
        if (valid_tree) {
            for (const auto& e : mst_edges) {
                int u = e.first + 1;
                int v = e.second + 1;
                if (forbidden[u][v]) {
                    valid_tree = false;
                    break;
                }
                // Atualizar as arestas utilizadas na solução e o seu custo e incrementa os graus dos respectivos vértices
                current_edges.push_back(normalized_edge(u, v));
                degrees[u]++;
                degrees[v]++;
                modified_tree_cost += cost[u][v] - node.lambda[u] - node.lambda[v];
            }
        }
        if (!valid_tree) break; // Se a MST não é válida, o nó deve ser descartada

        // Escolhe as duas arestas permitidas mais baratas conectadas ao vértice 0.
        double min1 = INF_LB, min2 = INF_LB;
        int v1 = -1, v2 = -1;
        for (int j = 1; j < n; ++j) {
            if (forbidden[0][j]) 
                continue;
            double cmod = cost[0][j] - node.lambda[0] - node.lambda[j];
            if (cmod < min1) {
                min2 = min1; v2 = v1;
                min1 = cmod; v1 = j;
            } 
            else if (cmod < min2) {
                min2 = cmod; v2 = j;
            }
        }
        // Caso não haja arestas válidas partindo do vértice zero, a solução não é válida
        if (v1 < 0 || v2 < 0) 
            break;
        // Inserindo as arestas do vértice zero na solução
        current_edges.push_back(normalized_edge(0, v1));
        current_edges.push_back(normalized_edge(v2, 0));

        // Atualizando grau dos vértices
        degrees[0]++;
        degrees[v1]++;
        degrees[0]++; 
        degrees[v2]++;

        // Atualizando custo total da solução
        double modified_1tree_cost = modified_tree_cost + min1 + min2;


        // Removendo o efeito dos penalizadores para calcular o custo do problema original
        double w = modified_1tree_cost;
        for (double lambda_i : node.lambda){ 
            w += 2.0 * lambda_i;
        }

        // Checa se todos os vértices possuem grau dois, caso contrário não se trata de um ciclo hamiltoniano
        bool tour = true;
        for (int d : degrees) {
            if (d != 2) { tour = false; break; }
        }

        // Caso uma solução válida tenha sido encontrada e se essa solução for melhor que a atual, atualiza a solução

        if (tour && w < best_tour_cost) {
            best_tour_cost = w;
            best_tour = current_edges;
                
            found_tour = true;
        }

        // Verifica se foi encontrado um novo LB e o atualiza
        if (w > best_dual) {
            best_dual = w;
            best_lambda = node.lambda;
            best_tree = current_edges;
            best_degrees = degrees;
            k = 0;
        } 
            
        // Caso não tenha sido encontrado um novo LB, incrementa a variável que conta o número de passos
        // na direção do subgradiente
        else {
            k++;
            // Caso o número de passos na direção do subgradiente seja superior a x, diminui o tamanho do passo    
            if (k >= k_max) {
                epsilon = epsilon/2;
                k = 0;
            }                
        }

        // Se uma solução viável é encontrada, encerra o loop
        if (tour) 
            break;

            
        double somat = 0, diff = upper_bound - w;
        // Se o novo upper bound não representa uma melhora, encerra o loop
        if (diff <= EPS)
            break;
        // Efetua passo na direção do subgradiente
        for(auto i:degrees){
            somat+=(2-i)*(2-i);
                
        }

        double mu = epsilon*(diff/somat); 

        if (!isfinite(mu) || mu <= 0.0) 
            break;

        // Atualiza os penalizadores
        for(int i=0; i<n; i++){
            node.lambda[i] += mu*(2-degrees[i]); 
        }

            
            
    }
    // Atualiza o nó com a melhor solução encontrada
    node.lower_bound = best_dual;
    node.lambda = best_lambda;
    node.best_1tree = best_tree;
    node.degrees = best_degrees;
    node.feasible = found_tour;
    node.tour_cost = best_tour_cost;
    if (found_tour) 
        node.best_1tree = best_tour;
    if(node.tour_cost<solucao.tour_cost)
        solucao = node;
}

list<Node>::iterator branchingStrategy(list<Node>& tree, string strategy) {
    if (strategy=="dfs")
        return prev(tree.end());
    
    return tree.begin();

}

void branching(Node &node, list<Node> &tree,  priority_queue<Node> &p_tree,double &upper_bound, Node &solucao, double **cost, int n, Data &data){
    if (node.lower_bound >= upper_bound - EPS) 
        return;

    if (node.feasible) {
        if (node.tour_cost < upper_bound) 
            upper_bound = node.tour_cost;
        return;
    }

    // Para uma 1-tree conexa, se não é um ciclo hamiltoniano, algum vértice tem grau > 2.
    int branch_vertex = -1;
    int max_degree = 2;
    for (int i = 0; i < n; ++i) {
        if (node.degrees[i] > max_degree) {
            max_degree = node.degrees[i];
            branch_vertex = i;
        }
    }

    if (branch_vertex < 0) 
        return;

    // Proibindo arestas do vértice de maior grau
    vector<pair<int, int>> incident;
    for (const auto& e : node.best_1tree) {
        if (e.first == branch_vertex || e.second == branch_vertex)
            incident.push_back(e);
    }

    for (const auto& e : incident) {
        Node child;
        child.forbidden_arcs = node.forbidden_arcs;
        child.forbidden_arcs.push_back(normalized_edge(e.first, e.second));
        child.lambda = node.lambda;
        solveLagrangianDual(child, cost, n, upper_bound, solucao);
        if (isfinite(child.lower_bound) && child.lower_bound < upper_bound - EPS){
            if(!tree.empty())
                tree.push_back(child);
            else
                p_tree.push(child);
        }
    }
}

void best(Node root, double &upper_bound, Node &solucao, double **cost, int n, Data &data){
    list<Node> tree;
    priority_queue<Node> p_tree;
    p_tree.push(root);
    while (!p_tree.empty()) {
        auto node = p_tree.top(); 
        if (node.lower_bound < upper_bound)
            branching(node, tree, p_tree, upper_bound, solucao, cost, n, data);
        
        
        p_tree.pop();
        
    }
}

void not_best(Node root, double &upper_bound, Node &solucao, double **cost, int n, Data &data, string strategy){
    list<Node> tree;
    priority_queue<Node> p_tree;
    tree.push_back(root);
    
    while (!tree.empty()) {
        auto node = branchingStrategy(tree, strategy);
        if (node->lower_bound < upper_bound)
            branching(*node, tree, p_tree, upper_bound, solucao, cost, n, data);
        
        
        
        tree.erase(node);
    }
}


int main(int argc, char** argv) {
    Data data(argc, argv[1]);
    data.read();
    data.printMatrixDist();
    size_t n = data.getDimension();

    double** cost = new double*[n];
    for (size_t i = 0; i < n; ++i){
        cost[i] = new double[n];
        for (size_t j = 0; j < n; ++j){ 
            cost[i][j] = data.getDistance(i + 1, j + 1);
        }
    }


    Node root, solucao;

    double upper_bound = (argc > 2) ? stod(argv[2]) + 1 : 99999999;
    string strategy = (argc > 3) ? argv[3] : "dfs";

    const auto start = chrono::high_resolution_clock::now();
    solveLagrangianDual(root, cost, n, upper_bound, solucao);

    
    if(strategy=="best")
        best(root, upper_bound, solucao, cost, n, data);
    else
        not_best(root, upper_bound, solucao, cost, n, data, strategy);
    const auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, std::milli> duration = end - start;

    
    cout << "Solution: " << solucao.tour_cost << endl;
    cout << "Path: ";
    vvi grafo (n);
    for(auto i:solucao.best_1tree){
        grafo[i.first].push_back(i.second);
        grafo[i.second].push_back(i.first);
    }
    vector<bool> marcacao (n, false);
    int visitados=0, davez=0;
    while(visitados<n){
        cout<<davez<<" ";
        visitados++;
        //cout<<visitados<<endl;
        marcacao[davez]=true;
        for(auto i:grafo[davez]){
            if(marcacao[i])
                continue;
            davez=i;
            break;
        }
    }
    cout << endl;
    cout << "Time: " << duration.count() << " ms" << std::endl;
    for (int i = 0; i < n; ++i) delete[] cost[i];
    delete[] cost;
    return 0;
}
