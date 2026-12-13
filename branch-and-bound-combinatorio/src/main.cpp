#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <list>
#include <algorithm>
#include <iterator>
#include "Data.h"
#include "hungarian.h"
#include <chrono>

using namespace std;

vector<vector<int>> get_cycles(hungarian_problem_t* p) {
	int n = p->num_rows;
	vector<bool> visited(n, false); // Cria uma lista de marcação dos vértices visitados
	vector<vector<int>> cycles;   // Lista de ciclos

	for (int i = 0; i < n; i++) {
		// Visita todos os vértices
		if (!visited[i]) {
			// Para cada vértice não visitado, procura o seu vizinho.
			vector<int> current_cycle;
			int current_node = i;

			while (!visited[current_node]) {
				visited[current_node] = true;
				current_cycle.push_back(current_node);

				int next_node = -1;
				for (int j = 0; j < n; j++) {
					if (p->assignment[current_node][j] == HUNGARIAN_ASSIGNED) {
						// Como estamos lidando com uma solução para o Assignement  Problem, cada vértice só possui um único vizinho
						next_node = j;
						break;
					}
				}

				if (next_node != -1) {
					current_node = next_node;
				} else {
					break;
				}
			}
			cycles.push_back(current_cycle);
		}
	}
	return cycles;
}

struct Node {
    vector<pair<int, int>> forbidden_arcs; // Lista com todas as arestas que formam um ciclo não hamiltoniano 
    vector<vector<int>> subtour; // Lista de ciclos da solução. Se possuir mais de um, não é uma solução válida
    double lower_bound; // Custo da Solução
    int chosen; // Índice do ciclo escolhido
    bool feasible; // Variável booleana que checa se a solução é viável

    bool operator<(const Node& other) const {
        return lower_bound > other.lower_bound;
    }
};




void updateNode(Node* node, double** cost, int n, Data &data){

    
    for (auto aresta : node->forbidden_arcs) {
		// Proibe cada aresta do ciclo
        cost[aresta.first][aresta.second] = 99999999;
    }

    
    hungarian_problem_t p;
    int mode = HUNGARIAN_MODE_MINIMIZE_COST;
	
    hungarian_init(&p, cost, n, n, mode);
	// Resolve a instância utilizando o algoritmo húngaro
    node->lower_bound = hungarian_solve(&p);
    node->subtour = get_cycles(&p);
	// Dada a dinâmica do Assignement Problem, se só há um ciclo, necessariamente ele contém todos os vértices e a solução é viável
    node->feasible = (node->subtour.size() == 1);

    // Seleciona o menor ciclo para para efetuar o branching
    node->chosen = 0;
    if (!node->feasible) {
        int min_cycle = node->subtour[0].size();
        for (int i = 1; i < node->subtour.size(); i++) {
            if (node->subtour[i].size() < min_cycle) {
                min_cycle = node->subtour[i].size();
                node->chosen = i;
            }
        }
    }

    hungarian_free(&p);

    // Retira a probição das arestas do ciclo
    for (auto arc : node->forbidden_arcs) {
        cost[arc.first][arc.second] = data.getDistance(arc.first + 1, arc.second + 1);
    }
}

// Utilizando uma DFS para selecionar o próximo nó
list<Node>::iterator branchingStrategy(list<Node>& tree, string strategy) {
    if (strategy=="dfs")
        return prev(tree.end());
    
    return tree.begin();

}

void branching(Node &node, list<Node> &tree,  priority_queue<Node> &p_tree,double &upper_bound, Node &solucao, double **cost, int n, Data &data){
    if (node.feasible) {
        if (node.lower_bound < upper_bound) {
            upper_bound = node.lower_bound;
            solucao = node; // Salva o nó apenas quando uma solução viável é encontrada
        }
    } 
    else {
        // Utiliza a escolha do nó atual (node->chosen)
        int sub_idx = node.chosen;
        const auto& selected_subtour = node.subtour[sub_idx];
        size_t sub_size = selected_subtour.size();

        // Ramifica sobre todos os arcos do ciclo
        for (size_t i = 0; i < sub_size; i++) {
            Node child;
            child.forbidden_arcs = node.forbidden_arcs;

            pair<int,int> forbidden_arc = {
                selected_subtour[i],
                selected_subtour[(i + 1) % sub_size]
            };

            child.forbidden_arcs.push_back(forbidden_arc);
            updateNode(&child, cost, n, data);

            if (child.lower_bound < upper_bound) {
                if(!tree.empty())
                    tree.push_back(child);
                else
                    p_tree.push(child);
            }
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
	Data data = Data(argc, argv[1]);
	data.read();
	data.printMatrixDist();
	size_t n = data.getDimension();
	cout << n << endl;

	double **cost = new double*[n];
	for (size_t i = 0; i < n; i++){
		cost[i] = new double[n];
		for (size_t j = 0; j < n; j++){
			cost[i][j] = data.getDistance(i + 1, j + 1);
		}
	}

    Node root, solucao; 
    updateNode(&root, cost, n, data);      
    
    double upper_bound = (argc > 2) ? stod(argv[2]) + 1 : 99999999;
    string strategy = (argc > 3) ? argv[3] : "dfs";

    auto start = chrono::high_resolution_clock::now();
    if(strategy=="best")
        best(root, upper_bound, solucao, cost, n, data);
    else
        not_best(root, upper_bound, solucao, cost, n, data, strategy);
    
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, std::milli> duration = end - start;
    cout << "Solution: " << upper_bound << endl;
    
    cout << "Path: ";
    for (auto i : solucao.subtour[0]) {
        cout << i << " ";
    }
    cout << endl; 
	
    cout << "Time: " << duration.count() << " ms" << std::endl;
	for (size_t i = 0; i < n; i++) delete [] cost[i];
	delete [] cost;

	return 0;
}