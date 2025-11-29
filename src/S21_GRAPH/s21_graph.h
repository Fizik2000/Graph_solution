#ifndef S21_GRAPH_H
#define S21_GRAPH_H

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

class Graph {
private:
  int dimension;
  std::vector<std::vector<int>> graph;

public:
  Graph() noexcept { dimension = 0; }
  // ~Graph() default;

  void LoadGraphFromFile(std::string filename);
  void ExportGraphToDot(std::string filename);

  void ShowGraph(); // to delete

  int get_graph_size() { return graph.size(); }

  int get_graph_value(int i, int j) { return graph[i][j]; }
};

#endif