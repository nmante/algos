#ifndef __HASHSET_HPP__
#define __HASHSET_HPP__
#include "hash.hpp"
#include <vector>
#include <iostream>

namespace algos {
namespace hash {

template <class Key, class H = algos::hash::Hash<Key>>
class HashSet {

	typedef std::vector<Key> KeyList;
	H h;
	std::vector<KeyList> mTable;
	unsigned mSize;

public:
	HashSet() : mSize(0) {
		mTable = std::vector<KeyList>(h.numBuckets(), KeyList());
	}

	// Insert a key into the set
	// Returns true if inserted, false if key already exists
	bool insert(const Key &k) {
		unsigned hashIndex = this->h(k);
		KeyList &bucket = this->mTable[hashIndex];

		// Check if key already exists
		for(const Key &existingKey : bucket) {
			if(existingKey == k) {
				return false;
			}
		}

		// Insert new key
		bucket.push_back(k);
		mSize++;
		return true;
	}

	// Remove a key from the set
	// Returns true if removed, false if key doesn't exist
	bool remove(const Key &k) {
		unsigned hashIndex = this->h(k);
		KeyList &bucket = this->mTable[hashIndex];

		for(unsigned i = 0; i < bucket.size(); i++) {
			if(bucket[i] == k) {
				bucket.erase(bucket.begin() + i);
				mSize--;
				return true;
			}
		}
		return false;
	}

	// Check if a key exists in the set
	bool contains(const Key &k) const {
		unsigned hashIndex = this->h(k);
		const KeyList &bucket = this->mTable[hashIndex];

		for(const Key &existingKey : bucket) {
			if(existingKey == k) {
				return true;
			}
		}
		return false;
	}

	// Get the number of elements in the set
	unsigned size() const {
		return mSize;
	}

	// Check if the set is empty
	bool empty() const {
		return mSize == 0;
	}

	// Clear all elements from the set
	void clear() {
		for(KeyList &bucket : mTable) {
			bucket.clear();
		}
		mSize = 0;
	}

	// Print the set
	friend std::ostream & operator << (std::ostream &out, const HashSet<Key> &s) {
		out << "{ ";
		bool first = true;
		for(const KeyList &bucket : s.mTable) {
			for(const Key &k : bucket) {
				if(!first) out << ", ";
				out << k;
				first = false;
			}
		}
		out << " }";
		return out;
	}
};

}
}
#endif // __HASHSET_HPP__
