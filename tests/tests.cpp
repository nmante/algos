#include "catch.hpp"
#include "../include/algos.hpp"
using namespace algos;

TEST_CASE("UTILS - Vector To String"){
	std::vector<int> v = {-1, 0, 2, 4};
	REQUIRE("-1, 0, 2, 4" == utils::vectorToString(v));
}

TEST_CASE("SEARCH - Binary Search - Iterative"){
	std::vector<int> v = {-1, 0, 2, 4};
	int index = search::binarySearch(v, 0);
	REQUIRE(index == 1);
}

TEST_CASE("SEARCH - Binary Search - Recursive"){
	std::vector<int> v = {-1, 0, 2, 4};
	int index = search::binarySearch(v, 0, search::functype::recursive);
	REQUIRE(index == 1);
}

TEST_CASE("SEARCH - Interpolation Search - Iterative"){
	std::vector<int> v = {-2, 0, 5, 12, 15, 21, 22};
	int index = search::interpolationSearch(v, 15);
	REQUIRE(index == 4);
}

TEST_CASE("SEARCH - Interpolation Search - Recursive"){
	std::vector<int> v = {-2, 0, 5, 12, 15, 21, 22};
	int index = search::interpolationSearch(v, 15, search::functype::recursive);
	REQUIRE(index == 4);
}

TEST_CASE("SEARCH - K'th Smallest"){
	std::vector<int> v = {7, 10, 4, 3, 20, 15};
	int value = search::kthSmallest(v, 3);
	REQUIRE(value == 7);
}

TEST_CASE("SORT - Bubble Sort"){
	std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
	sort::bubbleSort(v);
	std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v == vComp);
}

TEST_CASE("SORT - Modified Bubble Sort"){
	std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
	sort::modifiedBubbleSort(v);
	std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v == vComp);
}

TEST_CASE("SORT - Selection Sort"){
	std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
	sort::selectionSort(v);
	std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v == vComp);
}

TEST_CASE("SORT - Insertion Sort"){
	std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
	sort::insertionSort(v);
	std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v == vComp);
}

TEST_CASE("DATA STRUCTURES - Max Heap"){
	/*
	 * 			20	
	 * 		2		1
	 * 	3	 10	      9 	-1
	 * 6 
	 */
	std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
	ds::MaxHeap<int> mh(v);
	mh.buildHeap();
	REQUIRE(mh.size() == 8);

	SECTION("check isLeaf function"){
		bool isLeaf;
		for(int i = 0; i < mh.size(); i++){
			isLeaf = mh.isLeaf(i);
			if(i >= 4 && i <= 7){
				REQUIRE(isLeaf == true);
			}else{
				REQUIRE(isLeaf == false);
			}
		}
	}

	SECTION("check Top of Heap"){
		REQUIRE(mh.getTop() == 20);
		mh.removeTop();
		REQUIRE(mh.getTop() == 10);
	}
}


TEST_CASE("SORT - Max Heap Sort"){
	std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
	sort::heapSort(v);
	std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v == vComp);
}

TEST_CASE("SORT - Merge Sort Recursive"){
	std::vector<int> v2 = {2, 3, 1, 6, 10, 9, 20};
	sort::mergeSort(v2);
	std::vector<int> v2Comp = {1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v2 == v2Comp);
	std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
	sort::mergeSort(v);
	std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v == vComp);
}

TEST_CASE("SORT - Merge Sort Iterative"){
	std::vector<int> v2 = {2, 3, 1, 6, 10, 9, 20};
	sort::mergeSortIterative(v2);
	std::vector<int> v2Comp = {1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v2 == v2Comp);
	std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
	sort::mergeSortIterative(v);
	std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
	REQUIRE(v == vComp);
}

TEST_CASE("SORT - Quick Sort Recursive"){
	SECTION("Array of 8 numbers with a negative number"){
		std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
		sort::quickSort(v);
		std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
		REQUIRE(v == vComp);
	}
	SECTION("Array of 8 positive numbers"){
		std::vector<int> v = {2, 3, 1, 6, 10, 9, 4, 20};
		sort::quickSort(v);
		std::vector<int> vComp = {1, 2, 3, 4, 6, 9, 10, 20};
		REQUIRE(v == vComp);
	}
	SECTION("Array of 1 number"){
		std::vector<int> v = {2};
		sort::quickSort(v);
		std::vector<int> vComp = {2};
		REQUIRE(v == vComp);
	}
	SECTION("Array of 8 negative numbers"){
		std::vector<int> v = {-2, -3, -30, -7, -10, -9, -1, -20};
		sort::quickSort(v);
		std::vector<int> vComp = {-30, -20, -10, -9, -7, -3, -2, -1};
		REQUIRE(v == vComp);
	}
	SECTION("Array of sorted numbers"){
		std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
		sort::quickSort(v);
		std::vector<int> vComp = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
		REQUIRE(v == vComp);
	}
	SECTION("Huge array of unsorted integers"){
		std::vector<int> v = {20, 30, -1, 50, 100, 2, 5, 6, 59, 210, 54, 55, 67, 99, 1002, 40, 42, 31, 65, 77, -20, -52, -73, 301, 66, 32, -57};
		sort::quickSort(v);
		std::vector<int> vComp = {-73, -57, -52, -20, -1, 2, 5, 6, 20, 30, 31, 32, 40, 42, 50, 54, 55, 59, 65, 66, 67, 77, 99, 100, 210, 301, 1002};
		REQUIRE(v == vComp);
	}
}

TEST_CASE("SORT - Quick Sort Iterative"){
	SECTION("Array of 8 numbers with negative number"){
		std::vector<int> v = {2, 3, 1, 6, 10, 9, -1, 20};
		sort::quickSortIterative(v);
		std::vector<int> vComp = {-1, 1, 2, 3, 6, 9, 10, 20};
		REQUIRE(v == vComp);
	}
	SECTION("Array of 8 positive numbers"){
		std::vector<int> v = {2, 3, 1, 6, 10, 9, 4, 20};
		sort::quickSortIterative(v);
		std::vector<int> vComp = {1, 2, 3, 4, 6, 9, 10, 20};
		REQUIRE(v == vComp);
	}
	SECTION("Array of 1 number"){
		std::vector<int> v = {2};
		sort::quickSortIterative(v);
		std::vector<int> vComp = {2};
		REQUIRE(v == vComp);
	}
	SECTION("Array of 8 negative numbers"){
		std::vector<int> v = {-2, -3, -30, -7, -10, -9, -1, -20};
		sort::quickSortIterative(v);
		std::vector<int> vComp = {-30, -20, -10, -9, -7, -3, -2, -1};
		REQUIRE(v == vComp);
	}
	SECTION("Huge array of unsorted integers"){
		std::vector<int> v = {20, 30, -1, 50, 100, 2, 5, 6, 59, 210, 54, 55, 67, 99, 1002, 40, 42, 31, 65, 77, -20, -52, -73, 301, 66, 32, -57};
		sort::quickSortIterative(v);
		std::vector<int> vComp = {-73, -57, -52, -20, -1, 2, 5, 6, 20, 30, 31, 32, 40, 42, 50, 54, 55, 59, 65, 66, 67, 77, 99, 100, 210, 301, 1002};
		REQUIRE(v == vComp);
	}

}

TEST_CASE("GRAPH - BFS"){
	graph::Graph g({"a", "b", "c", "d", "e", "f", "g", "h"});
	g.addEdge("a", "b");
	g.addEdge("a", "c");
	g.addEdge("a", "d");
	g.addEdge("b", "e");
	g.addEdge("b", "f");
	g.addEdge("f", "g");
	std::vector<std::string> p( {"a", "b", "f", "g"}); 
	std::vector<std::string> res = g.bfs("a", "g");
	REQUIRE(p == res);
	p = {"a", "b", "e"};
	REQUIRE(p == g.bfs("a", "e"));
	p = {"b", "f"};
	REQUIRE(p == g.bfs("b", "f"));
}

TEST_CASE("GRAPH - DFS"){
	graph::Graph g({"a", "b", "c", "d", "e", "f", "g", "h"});
	g.addEdge("a", "b");
	g.addEdge("a", "c");
	g.addEdge("a", "d");
	g.addEdge("b", "e");
	g.addEdge("b", "f");
	g.addEdge("f", "g");
	std::vector<std::string> p( {"a", "b", "f", "g"}); 
	REQUIRE(p == g.dfs("a", "g"));
	p = {"a", "b", "e"};
	REQUIRE(p == g.dfs("a", "e"));
	p = {"b", "f"};
	REQUIRE(p == g.dfs("b", "f"));
}

TEST_CASE("TREES - AVLTree"){
	trees::AVLTree<int> t;
	bool insert3 = t.insert(3);
	bool insert6 = t.insert(6);
	bool insert1 = t.insert(1);
	REQUIRE(insert3 == true);
	REQUIRE(insert6 == true);
	REQUIRE(insert1 == true);
	insert3 = t.insert(3);
	REQUIRE(insert3 == false);
	t.deleteKey(3);
	insert3 = t.insert(3);
	REQUIRE(insert3 == true);
}

TEST_CASE("HASH - HashSet"){
	hash::HashSet<int> set;

	SECTION("Empty set"){
		REQUIRE(set.empty() == true);
		REQUIRE(set.size() == 0);
		REQUIRE(set.contains(5) == false);
	}

	SECTION("Insert elements"){
		REQUIRE(set.insert(5) == true);
		REQUIRE(set.insert(10) == true);
		REQUIRE(set.insert(15) == true);
		REQUIRE(set.size() == 3);
		REQUIRE(set.empty() == false);

		// Inserting duplicate should return false
		REQUIRE(set.insert(5) == false);
		REQUIRE(set.size() == 3);
	}

	SECTION("Contains check"){
		set.insert(5);
		set.insert(10);
		set.insert(15);

		REQUIRE(set.contains(5) == true);
		REQUIRE(set.contains(10) == true);
		REQUIRE(set.contains(15) == true);
		REQUIRE(set.contains(20) == false);
	}

	SECTION("Remove elements"){
		set.insert(5);
		set.insert(10);
		set.insert(15);

		REQUIRE(set.remove(10) == true);
		REQUIRE(set.size() == 2);
		REQUIRE(set.contains(10) == false);
		REQUIRE(set.contains(5) == true);
		REQUIRE(set.contains(15) == true);

		// Removing non-existent element should return false
		REQUIRE(set.remove(20) == false);
		REQUIRE(set.size() == 2);
	}

	SECTION("Clear set"){
		set.insert(5);
		set.insert(10);
		set.insert(15);

		set.clear();
		REQUIRE(set.empty() == true);
		REQUIRE(set.size() == 0);
		REQUIRE(set.contains(5) == false);
	}

	SECTION("String elements"){
		hash::HashSet<std::string> stringSet;
		REQUIRE(stringSet.insert("hello") == true);
		REQUIRE(stringSet.insert("world") == true);
		REQUIRE(stringSet.insert("test") == true);
		REQUIRE(stringSet.size() == 3);
		REQUIRE(stringSet.contains("hello") == true);
		REQUIRE(stringSet.contains("world") == true);
		REQUIRE(stringSet.contains("missing") == false);
	}
}

TEST_CASE("HASH - HashTree"){
	hash::HashTree<int> tree;

	SECTION("Empty tree"){
		REQUIRE(tree.empty() == true);
		REQUIRE(tree.getRootHash() == "");
		REQUIRE(tree.verify() == true);
	}

	SECTION("Build tree with single element"){
		std::vector<int> values = {42};
		tree.build(values);

		REQUIRE(tree.empty() == false);
		REQUIRE(tree.getRootHash() != "");
		REQUIRE(tree.verify() == true);
	}

	SECTION("Build tree with multiple elements"){
		std::vector<int> values = {1, 2, 3, 4};
		tree.build(values);

		REQUIRE(tree.empty() == false);
		REQUIRE(tree.getRootHash() != "");
		REQUIRE(tree.verify() == true);
	}

	SECTION("Build tree with odd number of elements"){
		std::vector<int> values = {1, 2, 3, 4, 5};
		tree.build(values);

		REQUIRE(tree.empty() == false);
		REQUIRE(tree.getRootHash() != "");
		REQUIRE(tree.verify() == true);
	}

	SECTION("Same data produces same root hash"){
		std::vector<int> values1 = {1, 2, 3, 4};
		std::vector<int> values2 = {1, 2, 3, 4};

		hash::HashTree<int> tree1, tree2;
		tree1.build(values1);
		tree2.build(values2);

		REQUIRE(tree1.getRootHash() == tree2.getRootHash());
	}

	SECTION("Different data produces different root hash"){
		std::vector<int> values1 = {1, 2, 3, 4};
		std::vector<int> values2 = {1, 2, 3, 5};

		hash::HashTree<int> tree1, tree2;
		tree1.build(values1);
		tree2.build(values2);

		REQUIRE(tree1.getRootHash() != tree2.getRootHash());
	}

	SECTION("Build tree with strings"){
		std::vector<std::string> values = {"apple", "banana", "cherry", "date"};
		hash::HashTree<std::string> stringTree;
		stringTree.build(values);

		REQUIRE(stringTree.empty() == false);
		REQUIRE(stringTree.getRootHash() != "");
		REQUIRE(stringTree.verify() == true);
	}

	SECTION("Large tree"){
		std::vector<int> values;
		for(int i = 0; i < 100; i++){
			values.push_back(i);
		}
		tree.build(values);

		REQUIRE(tree.empty() == false);
		REQUIRE(tree.getRootHash() != "");
		REQUIRE(tree.verify() == true);
	}
}
