#include "s21_graph.h"

void Graph::LoadGraphFromFile(std::string filename) {
  std::ifstream file(filename);
  file >> dimension;

  graph.resize(dimension);
  for (int i = 0; i < dimension; ++i) {
    graph[i].resize(dimension);
    for (int j = 0; j < dimension; ++j) {
      file >> graph[i][j];
    }
  }
  file.close();
}

void Graph::ExportGraphToDot(std::string filename) {
  std::ofstream file(filename);
  file << "graph " << filename.substr(0, filename.length() - 4) << " {\n";
  char graph_element = 'a';
  for (int i = 0; i < dimension; ++i) {
    file << graph_element++ << ";\n";
  }
  graph_element = 'a';
  for (int i = 0; i < dimension; ++i) {
    for (int j = i; j < dimension; ++j) {
      if (graph[i][j])
        file << graph_element << " -- " << (char)(graph_element + j - i)
             << ";\n";
    }
    ++graph_element;
  }
  file << "}";
  file.close();
}

void Graph::ShowGraph() {
  for (int i = 0; i < dimension; ++i) {
    for (int j = 0; j < dimension; ++j)
      std::cout << graph[i][j] << " ";
    std::cout << std::endl;
  }
} // to delete