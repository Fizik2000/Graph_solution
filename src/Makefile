CPPFLAGS = -std=c++20 


all: s21_graph run


s21_graph:
	g++ $(CPPFLAGS) -c S21_GRAPH/*.cc
	ar cr s21_graph *.o
	rm *.o

s21_graph_algorithms:
	g++ $(CPPFLAGS) -c -g S21_GRAPH_ALGORITHMS/*.cc
	ar cr s21_graph_algorithms *.o
	rm *.o

run: s21_graph_algorithms s21_graph
	g++  main.cc s21_graph s21_graph_algorithms -o main.o
#valgrind --tool=memcheck --leak-check=yes --track-origins=yes 
	./main.o
	rm -rf *.o s21_graph s21_graph_algorithms

test: s21_graph s21_graph_algorithms
	g++ $(CPPFLAGS) tests.cc s21_graph s21_graph_algorithms  -lgtest -lgtest_main -lpthread -o test
	./test
	rm -rf test s21_graph s21_graph_algorithms

gcov_report: s21_graph s21_graph_algorithms
	g++ $(CPPFLAGS) --coverage -fprofile-arcs -ftest-coverage -O0 tests.cc s21_graph s21_graph_algorithms  -lgtest -lgtest_main -lpthread -o tests_gcov
	./tests_gcov
	lcov --ignore-errors mismatch --capture --directory . --output-file coverage.info
	lcov --extract coverage.info "*/S21_GRAPH_ALGORITHMS/*.cc" "*/S21_GRAPH/*" --output-file filtered.info
	genhtml filtered.info --output-directory report
	google-chrome report/index.html
	rm -rf test s21_graph s21_graph_algorithms tests_gcov *.gcda *.gcno *.info report
	

clang-check:
	@echo "Checking code format with clang-format..."
	@find . \( -name "*.cc" -o -name "*.h" -o -name "*.cpp" \) -print0 | xargs -0 clang-format -n
	@echo "Format check completed."


clang:
	@echo "Formatting code with clang-format..."
	@find . \( -name "*.cc" -o -name "*.h" -o -name "*.cpp" \) -print0 | xargs -0 clang-format -i
	@echo "Code formatting completed."


clean:
	rm -rf s21_graph s21_graph_algorithms report *.gcda *.gcno *.info