#ifndef __HASHTREE_HPP__
#define __HASHTREE_HPP__
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <sstream>
#include <iomanip>
#include <iostream>

namespace algos {
namespace hash {

// Merkle Hash Tree (Binary Tree with hashes)
// Each node stores a hash of its subtree
template <class T>
class HashTree {

	struct Node {
		T data;
		std::string hash;
		std::shared_ptr<Node> left;
		std::shared_ptr<Node> right;
		bool isLeaf;

		Node(const T& val)
			: data(val)
			, left(nullptr)
			, right(nullptr)
			, isLeaf(true)
		{}

		Node()
			: left(nullptr)
			, right(nullptr)
			, isLeaf(false)
		{}
	};

	std::shared_ptr<Node> mRoot;
	std::hash<std::string> mHasher;

	// Compute hash of a string
	std::string computeHash(const std::string &input) {
		size_t hashValue = mHasher(input);
		std::stringstream ss;
		ss << std::hex << std::setw(16) << std::setfill('0') << hashValue;
		return ss.str();
	}

	// Update hash for a node based on its children
	void updateNodeHash(std::shared_ptr<Node> node) {
		if(!node) return;

		if(node->isLeaf) {
			// For leaf nodes, hash the data
			std::stringstream ss;
			ss << node->data;
			node->hash = computeHash(ss.str());
		} else {
			// For internal nodes, hash the concatenation of children's hashes
			std::string combined;
			if(node->left) combined += node->left->hash;
			if(node->right) combined += node->right->hash;
			node->hash = computeHash(combined);
		}
	}

	// Build tree from leaf nodes
	std::shared_ptr<Node> buildTreeFromLeaves(std::vector<std::shared_ptr<Node>> &leaves) {
		if(leaves.empty()) return nullptr;
		if(leaves.size() == 1) return leaves[0];

		std::vector<std::shared_ptr<Node>> parents;

		// Pair up nodes and create parent nodes
		for(size_t i = 0; i < leaves.size(); i += 2) {
			auto parent = std::make_shared<Node>();
			parent->left = leaves[i];

			if(i + 1 < leaves.size()) {
				parent->right = leaves[i + 1];
			}

			updateNodeHash(parent);
			parents.push_back(parent);
		}

		return buildTreeFromLeaves(parents);
	}

	// Helper for printing tree
	void printHelper(std::shared_ptr<Node> node, std::string prefix, bool isLeft, std::ostream &out) const {
		if(!node) return;

		out << prefix;
		out << (isLeft ? "├──" : "└──");

		if(node->isLeaf) {
			out << "[" << node->data << "] ";
		}
		out << "hash:" << node->hash.substr(0, 8) << "..." << std::endl;

		if(node->left || node->right) {
			if(node->left) {
				printHelper(node->left, prefix + (isLeft ? "│   " : "    "), true, out);
			}
			if(node->right) {
				printHelper(node->right, prefix + (isLeft ? "│   " : "    "), false, out);
			}
		}
	}

public:
	HashTree() : mRoot(nullptr) {}

	// Build tree from a vector of values
	void build(const std::vector<T> &values) {
		if(values.empty()) {
			mRoot = nullptr;
			return;
		}

		std::vector<std::shared_ptr<Node>> leaves;
		for(const T &val : values) {
			auto leaf = std::make_shared<Node>(val);
			updateNodeHash(leaf);
			leaves.push_back(leaf);
		}

		mRoot = buildTreeFromLeaves(leaves);
	}

	// Get the root hash (Merkle root)
	std::string getRootHash() const {
		if(!mRoot) return "";
		return mRoot->hash;
	}

	// Verify if the tree is valid (all hashes match their content)
	bool verify() const {
		return verifyNode(mRoot);
	}

	// Check if tree is empty
	bool empty() const {
		return mRoot == nullptr;
	}

	// Print the tree structure
	void print(std::ostream &out = std::cout) const {
		if(!mRoot) {
			out << "Empty tree" << std::endl;
			return;
		}
		out << "Merkle Tree (root hash: " << mRoot->hash.substr(0, 16) << "...):" << std::endl;
		printHelper(mRoot, "", false, out);
	}

	friend std::ostream & operator << (std::ostream &out, const HashTree<T> &tree) {
		tree.print(out);
		return out;
	}

private:
	bool verifyNode(std::shared_ptr<Node> node) const {
		if(!node) return true;

		// Recompute hash and compare
		std::string expectedHash;
		if(node->isLeaf) {
			std::stringstream ss;
			ss << node->data;
			expectedHash = const_cast<HashTree*>(this)->computeHash(ss.str());
		} else {
			std::string combined;
			if(node->left) combined += node->left->hash;
			if(node->right) combined += node->right->hash;
			expectedHash = const_cast<HashTree*>(this)->computeHash(combined);
		}

		if(node->hash != expectedHash) {
			return false;
		}

		return verifyNode(node->left) && verifyNode(node->right);
	}
};

}
}
#endif // __HASHTREE_HPP__
