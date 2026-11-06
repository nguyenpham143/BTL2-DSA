#include "VectorStore.h"
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Sample embedding function for VectorStore demonstration
// Converts text into a 3D semantic vector representation
vector<float>* sampleEmbedding(const string& rawText) {
    vector<float>* vec = new vector<float>();
    // Dimension 0: String length
    vec->push_back(static_cast<float>(rawText.length()));
    // Dimension 1: ASCII offset of first character
    vec->push_back(static_cast<float>(rawText.empty() ? 0 : rawText.front() % 10));
    // Dimension 2: ASCII offset of last character
    vec->push_back(static_cast<float>(rawText.empty() ? 0 : rawText.back() % 10));
    return vec;
}

void printString(const string& val) {
    cout << val << " ";
}

// -----------------------------------------------------------------------------
// Example 1: Self-Balancing Trees (AVL Tree & Red-Black Tree)
// -----------------------------------------------------------------------------
void example1_SelfBalancingTrees() {
    cout << "==========================================================" << endl;
    cout << "  Example 1: Self-Balancing Trees (AVL & Red-Black Tree)  " << endl;
    cout << "==========================================================" << endl;

    // --- AVL Tree ---
    cout << "\n[1.1] AVL Tree Operations (Distance Index):" << endl;
    AVLTree<int, string> avl;
    avl.insert(50, "Doc_50");
    avl.insert(30, "Doc_30");
    avl.insert(70, "Doc_70");
    avl.insert(20, "Doc_20");
    avl.insert(40, "Doc_40");

    cout << "  - Size: " << avl.getSize() << ", Tree Height: " << avl.getHeight() << endl;
    cout << "  - Contains key 30: " << (avl.contains(30) ? "true" : "false") << endl;
    cout << "  - In-order Traversal: ";
    avl.inorderTraversal(printString);
    cout << endl;

    avl.remove(30);
    cout << "  - After removing key 30, contains 30: " << (avl.contains(30) ? "true" : "false") << endl;
    cout << "  - In-order after removal: ";
    avl.inorderTraversal(printString);
    cout << endl;

    // --- Red-Black Tree ---
    cout << "\n[1.2] Red-Black Tree Operations (Norm Index & Range Bounds):" << endl;
    RedBlackTree<int, string> rbt;
    rbt.insert(10, "Record_10");
    rbt.insert(20, "Record_20");
    rbt.insert(30, "Record_30");
    rbt.insert(15, "Record_15");

    cout << "  - RBT Size: " << rbt.size() << endl;
    cout << "  - Contains key 20: " << (rbt.contains(20) ? "true" : "false") << endl;

    // Testing range boundary queries used for candidate pre-filtering
    bool foundL = false, foundU = false;
    auto* lbNode = rbt.lowerBound(15, foundL);
    auto* ubNode = rbt.upperBound(15, foundU);
    if (lbNode) cout << "  - lowerBound(15): Key " << lbNode->key << " (" << lbNode->data << ")" << endl;
    if (ubNode) cout << "  - upperBound(15): Key " << ubNode->key << " (" << ubNode->data << ")" << endl;

    rbt.remove(20);
    cout << "  - After removing key 20, contains 20: " << (rbt.contains(20) ? "true" : "false") << endl;
    cout << endl;
}

// -----------------------------------------------------------------------------
// Example 2: Dual-Indexed VectorStore & Nearest Neighbor Queries
// -----------------------------------------------------------------------------
void example2_VectorStoreSearch() {
    cout << "==========================================================" << endl;
    cout << "  Example 2: VectorStore with Dual Tree Indexing          " << endl;
    cout << "==========================================================" << endl;

    const int DIMENSION = 3;
    vector<float> referenceVector = {1.0f, 1.0f, 1.0f};

    VectorStore store(DIMENSION, sampleEmbedding, referenceVector);

    // Insert text items into VectorStore
    cout << "\n[2.1] Adding text records into VectorStore..." << endl;
    store.addText("apple");
    store.addText("banana");
    store.addText("cherry");
    store.addText("date");
    store.addText("elderberry");

    cout << "  - Total vectors stored: " << store.size() << endl;
    cout << "  - Average distance from reference: " << fixed << setprecision(4) 
         << store.getAverageDistance() << endl;
    cout << "  - Min Distance: " << store.getMinDistance() 
         << ", Max Distance: " << store.getMaxDistance() << endl;

    if (store.getRootVector()) {
        cout << "  - Active Root Vector: \"" << store.getRootVector()->rawText 
             << "\" (ID: " << store.getRootVector()->id 
             << ", Dist: " << store.getRootVector()->distanceFromReference << ")" << endl;
    }

    // List all records sorted by Euclidean distance relative to reference
    vector<int> sortedIds = store.getAllIdsSortedByDistance();
    cout << "  - Records sorted by distance: ";
    for (int id : sortedIds) cout << "ID#" << id << " ";
    cout << endl;

    // 1-NN Query
    cout << "\n[2.2] Nearest Neighbor Search (1-NN):" << endl;
    vector<float> query = {5.0f, 2.0f, 3.0f};
    int nearestEuclid = store.findNearest(query, "euclidean");
    int nearestCosine = store.findNearest(query, "cosine");
    cout << "  - Query Vector: [5.0, 2.0, 3.0]" << endl;
    cout << "  - Nearest by Euclidean distance: ID#" << nearestEuclid << endl;
    cout << "  - Nearest by Cosine similarity:  ID#" << nearestCosine << endl;

    // Two-Stage Top-k Nearest Neighbor Search
    cout << "\n[2.3] Two-Stage Top-k Search (topKNearest):" << endl;
    int k = 3;
    cout << "  - Running Top-" << k << " Nearest Search (Euclidean)..." << endl;
    cout << "    ";
    int* topK = store.topKNearest(query, k, "euclidean");
    cout << endl;

    if (topK) {
        cout << "  - Top-" << k << " Nearest Result IDs: ";
        for (int i = 0; i < k; i++) {
            cout << "ID#" << topK[i] << " ";
        }
        cout << endl;
        delete[] topK;
    }

    // Dynamic Deletion
    cout << "\n[2.4] Dynamic Record Removal (removeAt):" << endl;
    cout << "  - Removing element at index 0..." << endl;
    store.removeAt(0);
    cout << "  - New store size: " << store.size() << endl;
    cout << "  - New average distance: " << store.getAverageDistance() << endl;
    cout << endl;
}

int main() {
    cout << "==========================================================" << endl;
    cout << "   Tree-Indexed VectorStore Verification & Demonstration  " << endl;
    cout << "==========================================================" << endl;

    example1_SelfBalancingTrees();
    example2_VectorStoreSearch();

    cout << "==========================================================" << endl;
    cout << "   DEMONSTRATION COMPLETED SUCCESSFULLY!                  " << endl;
    cout << "==========================================================" << endl;

    return 0;
}
