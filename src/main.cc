#include "S21_GRAPH/s21_graph.h"
#include "S21_GRAPH_ALGORITHMS/s21_graph_algorithms.cc"
#include <string>

bool fileExists(const std::string &filename) {
  std::ifstream file(filename);
  auto k = file.good();
  file.close();
  return k;
}

void printTimeAndValuesForEveryAlgorithm(Graph &graph, int N) {
  GraphAlgorithms GA;
  auto start1 = std::chrono::high_resolution_clock::now();
  TsmResult res1 = GA.SolveTravelingSalesmanProblem(graph, N);
  auto end1 = std::chrono::high_resolution_clock::now();
  auto duration1 =
      std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1);

  std::cout << "Ant algorithm:\n";
  std::cout << "salesman path: ";
  for (int i = 0; i < res1.vertices.size(); ++i)
    std::cout << res1.vertices[i] << " ";
  std::cout << "\n";
  std::cout << "salesman path distance: " << res1.distance << "\n";
  std::cout << "ant algorithm time: " << duration1.count() / N
            << " microseconds" << "\n\n";

  TsmResult res2 = GA.SolveTravelingSalesmanProblemGreedyAlgorithm(graph);
  auto start2 = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < N; ++i)
    GA.SolveTravelingSalesmanProblemGreedyAlgorithm(graph);
  auto end2 = std::chrono::high_resolution_clock::now();
  auto duration2 =
      std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2);

  std::cout << "Greedy algorithm:\n";
  std::cout << "salesman path: ";
  for (int i = 0; i < res2.vertices.size(); ++i)
    std::cout << res2.vertices[i] << " ";
  std::cout << "\n";
  std::cout << "salesman path distance: " << res2.distance << "\n";
  std::cout << "ant algorithm time: " << duration2.count() / N
            << " microseconds" << "\n\n";

  TsmResult res3 = GA.SolveTravelingSalesmanProblemBruteForce(graph);
  auto start3 = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < N; ++i)
    GA.SolveTravelingSalesmanProblemBruteForce(graph);
  auto end3 = std::chrono::high_resolution_clock::now();
  auto duration3 =
      std::chrono::duration_cast<std::chrono::microseconds>(end3 - start3);

  std::cout << "Brute Force algorithm:\n";
  std::cout << "salesman path: ";
  for (int i = 0; i < res3.vertices.size(); ++i)
    std::cout << res3.vertices[i] << " ";
  std::cout << "\n";
  std::cout << "salesman path distance: " << res3.distance << "\n";
  std::cout << "ant algorithm time: " << duration3.count() / N
            << " microseconds" << "\n\n";
}

void consoleOutput() {
  std::string graph_name;
  std::cout << "Enter the file name:\n";
  std::getline(std::cin, graph_name);

  while (!fileExists(graph_name)) {
    std::cout << "wrong file name, enter one else:\n";
    std::getline(std::cin, graph_name);
  }

  Graph graph;
  graph.LoadGraphFromFile(graph_name);
  GraphAlgorithms B;
  std::vector<int> vec = B.DepthFirstSearch(graph, 1);
  std ::cout << "Traverse the graph in breadth: ";
  for (int i = 0; i < graph.get_graph_size(); ++i)
    std::cout << vec[i] << " ";
  std::cout << "\n\n";

  vec = B.BreadthFirstSearch(graph, 1);
  std::cout << "Traverse the graph in depth: ";
  for (int i = 0; i < graph.get_graph_size(); ++i)
    std::cout << vec[i] << " ";
  std::cout << "\n\n";

  std::cout << "Enter two numbers between 1 and " << graph.get_graph_size()
            << "\n";
  int vertex1, vertex2;
  std::cin >> vertex1 >> vertex2;
  std::cout << "the shortest path between " << vertex1 << " and " << vertex2
            << ": " << B.GetShortestPathBetweenVertices(graph, vertex1, vertex2)
            << "\n\n";

  std::vector<std::vector<int>> shortest_paths =
      B.GetShortestPathsBetweenAllVertices(graph);
  std::cout << "the shortest path between all vertices:\n";
  for (int i = 0; i < shortest_paths.size(); ++i) {
    for (int j = 0; j < shortest_paths[i].size(); ++j)
      std::cout << shortest_paths[i][j] << " ";
    std::cout << "\n";
  }
  std::cout << "\n";

  shortest_paths = B.GetLeastSpanningTree(graph);
  std::cout << "the least spanning tree:\n";
  for (int i = 0; i < shortest_paths.size(); ++i) {
    for (int j = 0; j < shortest_paths[i].size(); ++j)
      std::cout << shortest_paths[i][j] << " ";
    std::cout << "\n";
  }
  std::cout << "\n";

  printTimeAndValuesForEveryAlgorithm(graph, 10);
}

int main(){
  Graph A;
  A.LoadGraphFromFile("graph2.txt");
  A.ExportGraphToDot("graph2.dot");
 }