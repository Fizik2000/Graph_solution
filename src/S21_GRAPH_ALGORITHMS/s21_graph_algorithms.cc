#include "../S21_GRAPH/s21_graph.h"
#include "ant_algorithm.h"
#include "queue.h"
#include "stack.h"

#include <algorithm>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>  // delete later
#include <iostream> // delete later
#include <vector>

void initialize_pheromon_matrix(
    std::vector<std::vector<double>> &pheromone_matrix, int size) {
  pheromone_matrix.resize(size);
  double t = size / 100.0;
  for (int i = 0; i < size; ++i) {
    pheromone_matrix[i].resize(size);
    for (int j = 0; j < size; ++j) {
      if (i == j)
        pheromone_matrix[i][j] = 0;
      else
        pheromone_matrix[i][j] = t;
    }
  }
}

struct Ant {
  int vertex_number;
  int vertex;
  std::vector<int> visited_vertex;
  int path_cost;
  void visit_new_vertex(Graph &graph,
                        std::vector<std::vector<double>> &pheromone_matrix,
                        double &pheromones_influence,
                        double &heuristic_influence) {
    std::vector<double> probability_to_each_vertex(vertex_number, 0.0);
    double vertex_cost_sum = 0.0;
    for (int i = 0; i < vertex_number; ++i) {
      if (std::count(visited_vertex.begin(), visited_vertex.end(), i)) {
      } else {
        probability_to_each_vertex[i] =
            std::pow(pheromone_matrix[vertex][i], pheromones_influence) *
            std::pow(1.0 / ((double)(graph.get_graph_value(vertex, i))),
                     heuristic_influence);
        vertex_cost_sum += probability_to_each_vertex[i];
      }
    }

    double for_add = 0;
    for (int i = 0; i < vertex_number; ++i) {
      if (std::count(visited_vertex.begin(), visited_vertex.end(), i)) {
      } else {
        probability_to_each_vertex[i] =
            for_add + probability_to_each_vertex[i] / vertex_cost_sum;
        for_add = probability_to_each_vertex[i];
      }
    }
    double probability = rand() % 1000 / 1000.0;
    int new_vertex = 0;
    while (probability >= probability_to_each_vertex[new_vertex])
      ++new_vertex;
    path_cost += graph.get_graph_value(vertex, new_vertex);
    visited_vertex.push_back(new_vertex);
    vertex = new_vertex;
  }

  Ant(int vertex1, int number) {
    path_cost = 0;
    vertex_number = number;
    vertex = vertex1;
    visited_vertex.push_back(vertex);
  }
};

struct TsmResult {
  std::vector<int>
      vertices; // массив с искомым маршрутом (с порядком обхода вершин). Вместо
                // int* можно использовать std::vector<int>
  double distance;
};

class GraphAlgorithms {
private:
public:
  std::vector<int> DepthFirstSearch(Graph &graph, int start_vertex);
  std::vector<int> BreadthFirstSearch(Graph &graph, int start_vertex);
  int GetShortestPathBetweenVertices(Graph &graph, int vertex1, int vertex2);
  std::vector<std::vector<int>>
  GetShortestPathsBetweenAllVertices(Graph &graph);
  std::vector<std::vector<int>> GetLeastSpanningTree(Graph &graph);
  TsmResult SolveTravelingSalesmanProblem(Graph &graph, int N);
  TsmResult SolveTravelingSalesmanProblemGreedyAlgorithm(Graph &graph);
  TsmResult SolveTravelingSalesmanProblemBruteForce(Graph &graph);
};

std::vector<int> GraphAlgorithms::DepthFirstSearch(Graph &graph,
                                                   int start_vertex) {
  std::vector<int> visited;
  stack<int> st;
  st.push(start_vertex);
  while (!st.empty()) {
    int p = st.pop();
    if (!(std::count(visited.begin(), visited.end(), p)))
      visited.push_back(p);
    for (int i = graph.get_graph_size() - 1; i >= 0; --i) {
      if (graph.get_graph_value(p - 1, i)) {
        if (!(std::count(visited.begin(), visited.end(), i + 1))) {
          st.push(i + 1);
        }
      }
    }
  }
  return visited;
}
std::vector<int> GraphAlgorithms::BreadthFirstSearch(Graph &graph,
                                                     int start_vertex) {
  std::vector<int> visited;
  queue<int> q;
  visited.push_back(start_vertex);
  q.push(start_vertex);

  while (!(q.empty())) {
    int p = q.pop();
    for (int i = 0; i < graph.get_graph_size(); ++i) {
      if (graph.get_graph_value(p - 1, i)) {
        if (!(std::count(visited.begin(), visited.end(), i + 1))) {
          visited.push_back(i + 1);
          q.push(i + 1);
        }
      }
    }
  }

  return visited;
}

int GraphAlgorithms::GetShortestPathBetweenVertices(Graph &graph, int vertex1,
                                                    int vertex2) {
  std::vector<int> visited(graph.get_graph_size(), 0);
  std::vector<int> time_to_each_vertices(graph.get_graph_size(), INT_MAX);
  time_to_each_vertices[vertex1 - 1] = 0;
  int vertex = vertex1 - 1;
  while (std::count(visited.begin(), visited.end(), 0)) {
    for (int i = 0; i < graph.get_graph_size(); ++i) {
      if (graph.get_graph_value(vertex, i)) {
        if (time_to_each_vertices[vertex] + graph.get_graph_value(vertex, i) <
            time_to_each_vertices[i])
          time_to_each_vertices[i] =
              time_to_each_vertices[vertex] + graph.get_graph_value(vertex, i);
      }
    }
    visited[vertex] = 1;

    for (int i = 0, min = INT_MAX; i < visited.size(); ++i) {
      if (!visited[i] && time_to_each_vertices[i] < min) {
        vertex = i;
        min = time_to_each_vertices[i];
      }
    }
  }
  return time_to_each_vertices[vertex2 - 1];
}

std::vector<std::vector<int>>
GraphAlgorithms::GetShortestPathsBetweenAllVertices(Graph &graph) {
  std::vector<std::vector<int>> shortest_paths;
  shortest_paths.resize(graph.get_graph_size());
  for (int i = 0; i < graph.get_graph_size(); ++i) {
    shortest_paths[i].resize(graph.get_graph_size());
    for (int j = 0; j < graph.get_graph_size(); ++j) {
      if (graph.get_graph_value(i, j) == 0 && i != j)
        shortest_paths[i][j] = INT_MAX / 2;
      else
        shortest_paths[i][j] = graph.get_graph_value(i, j);
    }
  }

  for (int k = 0; k < shortest_paths.size(); ++k) {
    for (int i = 0; i < shortest_paths.size(); ++i) {
      for (int j = 0; j < shortest_paths.size(); ++j) {
        if (shortest_paths[i][k] + shortest_paths[j][k] <
            shortest_paths[i][j]) {
          shortest_paths[i][j] = shortest_paths[i][k] + shortest_paths[j][k];
          shortest_paths[j][i] = shortest_paths[i][k] + shortest_paths[j][k];
        }
      }
    }
  }
  return shortest_paths;
}

std::vector<std::vector<int>>
GraphAlgorithms::GetLeastSpanningTree(Graph &graph) {
  std::vector<std::vector<int>> least_spanning_tree;
  least_spanning_tree.resize(graph.get_graph_size());
  for (int i = 0; i < graph.get_graph_size(); ++i) {
    least_spanning_tree[i].resize(graph.get_graph_size());
    for (int j = 0; j < graph.get_graph_size(); ++j) {
      least_spanning_tree[i][j] = 0;
    }
  }

  std::vector<int> vertexes_for_search_neighbors;
  vertexes_for_search_neighbors.push_back(0);
  while (vertexes_for_search_neighbors.size() != graph.get_graph_size()) {
    int vertex_with_min_edge = INT_MAX;
    int neighbor_vertex_with_min_edge = INT_MAX;
    int min_edge = INT_MAX;
    for (int i = 0; i < vertexes_for_search_neighbors.size(); ++i) {
      for (int j = 0; j < graph.get_graph_size(); ++j) {
        if (graph.get_graph_value(vertexes_for_search_neighbors[i], j)) {
          if (!(std::count(vertexes_for_search_neighbors.begin(),
                           vertexes_for_search_neighbors.end(), j)) &&
              graph.get_graph_value(vertexes_for_search_neighbors[i], j) <
                  min_edge) {
            vertex_with_min_edge = vertexes_for_search_neighbors[i];
            neighbor_vertex_with_min_edge = j;
            min_edge =
                graph.get_graph_value(vertexes_for_search_neighbors[i], j);
          }
        }
      }
    }
    vertexes_for_search_neighbors.push_back(neighbor_vertex_with_min_edge);
    least_spanning_tree[neighbor_vertex_with_min_edge][vertex_with_min_edge] =
        graph.get_graph_value(neighbor_vertex_with_min_edge,
                              vertex_with_min_edge);
    least_spanning_tree[vertex_with_min_edge][neighbor_vertex_with_min_edge] =
        graph.get_graph_value(neighbor_vertex_with_min_edge,
                              vertex_with_min_edge);
  }
  return least_spanning_tree;
}

TsmResult GraphAlgorithms::SolveTravelingSalesmanProblem(Graph &graph, int N) {
  TsmResult salesman_path;
  bool is_graph_full = 1;

  for (int i = 0; i < graph.get_graph_size(); ++i) {
    for (int j = 0; j < graph.get_graph_size(); ++j) {
      if (i != j && !graph.get_graph_value(i, j))
        is_graph_full = 0;
    }
  }

  if (!is_graph_full) {
    salesman_path.distance = 0;
    salesman_path.vertices.push_back(0);
    std::cout << "salesman solution for this graph is impossible\n";
  } else {
    srand(time(0));
    salesman_path.distance = INT_MAX;
    int ants_count = graph.get_graph_size();           // m
    double pheromones_influence = 1.0;                 // α
    double heuristic_influence = 2.0;                  // β
    double evaporation_coefficient = 0.5;              // ρ
    double pheromone_deposition = 100.0;               // Q
    std::vector<std::vector<double>> pheromone_matrix; // τ₀
    initialize_pheromon_matrix(pheromone_matrix, graph.get_graph_size());
    std::vector<Ant> ants;
    for (int i = 0; i < ants_count; ++i) {
      Ant ant(rand() % graph.get_graph_size(), ants_count);
      ants.push_back(ant);
    }

    for (int i = 0; i < N; ++i) {
      // ants make your own pathes
      for (int i = 0; i < ants_count; ++i) {
        while (ants[i].visited_vertex.size() != graph.get_graph_size())
          ants[i].visit_new_vertex(graph, pheromone_matrix,
                                   pheromones_influence, heuristic_influence);
      }

      // evaporation of pheromes
      for (int i = 0; i < pheromone_matrix.size(); ++i) {
        for (int j = 0; j < pheromone_matrix[i].size(); ++j) {
          if (i == j) {
          } else
            pheromone_matrix[i][j] =
                (1 - evaporation_coefficient) * pheromone_matrix[i][j];
        }
      }

      // each ant leaves a pheromone trail
      for (int m = 0; m < ants_count; ++m) {
        for (int v = 0; v < ants[m].visited_vertex.size() - 1; ++v) {
          pheromone_matrix[ants[m].visited_vertex[v]]
                          [ants[m].visited_vertex[v + 1]] +=
              pheromone_deposition / ants[m].path_cost;
          pheromone_matrix[ants[m].visited_vertex[v + 1]]
                          [ants[m].visited_vertex[v]] +=
              pheromone_deposition / ants[m].path_cost;
          ;
        }
      }

      // checking is the new path shorter
      for (int m = 0; m < ants_count; ++m) {
        if (ants[m].path_cost < salesman_path.distance) {
          salesman_path.distance = ants[m].path_cost;
          salesman_path.vertices = ants[m].visited_vertex;
        }
      }

      // Resetting the required parameters to proceed to the next iteration
      for (int i = 0; i < ants_count; ++i) {
        ants[i].path_cost = 0;
        ants[i].visited_vertex.clear();
        ants[i].vertex = rand() % graph.get_graph_size();
        ants[i].visited_vertex.push_back(ants[i].vertex);
      }
    }
    for (int i = 0; i < salesman_path.vertices.size(); ++i)
      ++salesman_path.vertices[i];
  }
  return salesman_path;
}

TsmResult
GraphAlgorithms::SolveTravelingSalesmanProblemGreedyAlgorithm(Graph &graph) {
  TsmResult salesman_path;
  bool is_graph_full = 1;

  for (int i = 0; i < graph.get_graph_size(); ++i) {
    for (int j = 0; j < graph.get_graph_size(); ++j) {
      if (i != j && !graph.get_graph_value(i, j))
        is_graph_full = 0;
    }
  }

  if (!is_graph_full) {
    salesman_path.distance = 0;
    salesman_path.vertices.push_back(0);
    std::cout << "salesman solution for this graph is impossible\n";
  } else {
    salesman_path.distance = INT_MAX;
    for (int i = 0; i < graph.get_graph_size(); ++i) {
      std::vector<int> path;
      path.push_back(i);
      int path_distance = 0;
      while (path.size() != graph.get_graph_size()) {
        int nearest_distance_between_vertex = INT_MAX;
        int nearest_vertex;
        for (int i = 0; i < graph.get_graph_size(); ++i) {
          if (!std::count(path.begin(), path.end(), i)) {
            if (graph.get_graph_value(path[path.size() - 1], i) <
                nearest_distance_between_vertex) {
              nearest_distance_between_vertex =
                  graph.get_graph_value(path[path.size() - 1], i);
              nearest_vertex = i;
            }
          }
        }
        path.push_back(nearest_vertex);
        path_distance += nearest_distance_between_vertex;
      }
      if (path_distance < salesman_path.distance) {
        salesman_path.distance = path_distance;
        salesman_path.vertices = path;
      }
    }
  }
  for (int i = 0; i < salesman_path.vertices.size(); ++i)
    ++salesman_path.vertices[i];
  return salesman_path;
}

TsmResult
GraphAlgorithms::SolveTravelingSalesmanProblemBruteForce(Graph &graph) {
  TsmResult salesman_path;
  bool is_graph_full = 1;

  for (int i = 0; i < graph.get_graph_size(); ++i) {
    for (int j = 0; j < graph.get_graph_size(); ++j) {
      if (i != j && !graph.get_graph_value(i, j))
        is_graph_full = 0;
    }
  }

  if (!is_graph_full) {
    salesman_path.distance = 0;
    salesman_path.vertices.push_back(0);
    std::cout << "salesman solution for this graph is impossible\n";
  } else {
    salesman_path.distance = INT_MAX;
    std::vector<int> vertexes(graph.get_graph_size(), 0);
    for (int i = 0; i < vertexes.size(); ++i)
      vertexes[i] = i;
    do {
      int distance = 0;
      for (int i = 0; i < vertexes.size() - 1; ++i) {
        distance += graph.get_graph_value(vertexes[i], vertexes[i + 1]);
      }
      if (distance < salesman_path.distance) {
        salesman_path.distance = distance;
        salesman_path.vertices = vertexes;
      }
    } while (next_permutation(vertexes.begin(), vertexes.end()));
  }
  for (int i = 0; i < salesman_path.vertices.size(); ++i)
    ++salesman_path.vertices[i];
  return salesman_path;
}
