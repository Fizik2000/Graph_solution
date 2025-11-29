#include <gtest/gtest.h>

#include "S21_GRAPH/s21_graph.h"
#include "S21_GRAPH_ALGORITHMS/s21_graph_algorithms.cc"

TEST(GraphAlgorithms, part1) {
  Graph A;
  A.LoadGraphFromFile("graph2.txt");
  A.ExportGraphToDot("graph2.dot");
  GraphAlgorithms B;
  std::vector v = B.DepthFirstSearch(A, 1);

  EXPECT_EQ(v.size(), 6);

  std::vector v2 = B.BreadthFirstSearch(A, 1);
  EXPECT_EQ(v2.size(), 6);
}

TEST(GraphAlgorithms, part2) {
  Graph A;
  A.LoadGraphFromFile("graph3.txt");
  GraphAlgorithms B;
  std::vector<std::vector<int>> vector_deixtra;
  vector_deixtra.resize(A.get_graph_size());

  for (int i = 0; i < A.get_graph_size(); ++i)
    (vector_deixtra[i]).resize(A.get_graph_size());
  for (int i = 0; i < A.get_graph_size(); ++i) {
    for (int j = 0; j < A.get_graph_size(); ++j)
      vector_deixtra[i][j] = B.GetShortestPathBetweenVertices(A, i + 1, j + 1);
  }

  std::vector<std::vector<int>> vector_floyd_warshall =
      B.GetShortestPathsBetweenAllVertices(A);
  for (int i = 0; i < vector_floyd_warshall.size(); ++i) {
    for (int j = 0; j < vector_floyd_warshall[i].size(); ++j) {
      EXPECT_EQ(vector_floyd_warshall[i][j], vector_deixtra[i][j]);
    }
  }
}

TEST(GraphAlgorithms, part3) {
  Graph A;
  A.LoadGraphFromFile("graph3.txt");
  GraphAlgorithms B;
  auto least_spanning_tree = B.GetLeastSpanningTree(A);
  EXPECT_EQ(least_spanning_tree.size(), 6);
}

TEST(GraphAlgorithms, part4) {
  Graph A;
  A.LoadGraphFromFile("graph3.txt");
  Graph B;
  B.LoadGraphFromFile("graph.txt");
  GraphAlgorithms C;
  auto TsmRes1 = C.SolveTravelingSalesmanProblem(A, 1000);
  auto TsmRes2 = C.SolveTravelingSalesmanProblem(B, 1000);
  EXPECT_LT(TsmRes2.distance, 200);
}

TEST(GraphAlgorithms, greedy_algorithm) {
  Graph A, A2;
  A.LoadGraphFromFile("graph.txt");
  A2.LoadGraphFromFile("graph3.txt");
  GraphAlgorithms B, B2;

  auto salesman_solution = B.SolveTravelingSalesmanProblemGreedyAlgorithm(A);
  B2.SolveTravelingSalesmanProblemGreedyAlgorithm(A2);

  EXPECT_EQ(salesman_solution.distance, 169);
}

TEST(GraphAlgorithms, grube_force) {
  Graph A, A2;
  A.LoadGraphFromFile("graph.txt");
  A2.LoadGraphFromFile("graph3.txt");

  GraphAlgorithms B, B2;

  auto salesman_solution = B.SolveTravelingSalesmanProblemBruteForce(A);
  B2.SolveTravelingSalesmanProblemBruteForce(A2);

  EXPECT_EQ(salesman_solution.distance, 160);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);

  return RUN_ALL_TESTS();
}
