// NOTE: Per assignment rules, only this single include is allowed here.
#include "VectorStore.h"

const double EPSILON = 1e-9;
// =====================================
// Helper functions
// =====================================

// Helper function to print n spaces for tree visualization
void printNSpace(int n) {
    for (int i = 0; i < n; i++) {
        cout << " ";
    }
}

// =====================================
// AVLTree<K, T> implementation
// =====================================

template <class K, class T>
void AVLTree<K, T>::printTreeStructure() const {
    int height = this->getHeight();
		if (this->root == NULL)
		{
			cout << "NULL\n";
			return;
		}
		queue<AVLNode *> q;
		q.push(root);
		AVLNode *temp;
		int count = 0;
		int maxNode = 1;
		int level = 0;
		int space = pow(2, height);
		printNSpace(space / 2);
		while (!q.empty())
		{
			temp = q.front();
			q.pop();
			if (temp == NULL)
			{
				cout << " ";
				q.push(NULL);
				q.push(NULL);
			}
			else
			{
				cout << temp->data;
				q.push(temp->pLeft);
				q.push(temp->pRight);
			}
			printNSpace(space);
			count++;
			if (count == maxNode)
			{
				cout << endl;
				count = 0;
				maxNode *= 2;
				level++;
				space /= 2;
				printNSpace(space / 2);
			}
			if (level == height)
				return;
		}
}


//TODO: Implement all AVLTree<K, T> methods here
template <class K, class T>
typename AVLTree<K,T>::AVLNode* AVLTree<K,T>::rotateRight(AVLNode*& node) {
    if (!node || !node->pLeft) return node;
    AVLNode* leftChild = node->pLeft;
    node->pLeft = leftChild->pRight;
    leftChild->pRight = node;
    updateNode(node);
    updateNode(leftChild);
    return leftChild;
}

template <class K, class T>
typename AVLTree<K,T>::AVLNode* AVLTree<K,T>::rotateLeft(AVLNode*& node) {
    if (!node || !node->pRight) return node;
    AVLNode* rightChild = node->pRight;
    node->pRight = rightChild->pLeft;
    rightChild->pLeft = node;
    updateNode(node);
    updateNode(rightChild);
    return rightChild;
}

template <class K, class T>
AVLTree<K,T>::AVLTree() {
    this->root = nullptr;
}

template <class K, class T>
AVLTree<K,T>::~AVLTree() {
    clearHelper(this->root);
}

template <class K, class T>
int AVLTree<K,T>::heightOf(AVLNode* node) const {
    return node ? node->height : 0;
}

template <class K, class T>
void AVLTree<K,T>::updateNode(AVLNode* node) {
    if (!node) return;
    int lh = heightOf(node->pLeft);
    int rh = heightOf(node->pRight);
    node->height = 1 + ((lh > rh) ? lh : rh);

    int bf = lh - rh;
    if (bf > 0) node->balance = LH;
    else if (bf < 0) node->balance = RH;
    else node->balance = EH;
}

template <class K, class T>
int AVLTree<K,T>::balanceOf(AVLNode* node) const {
    return heightOf(node->pLeft) - heightOf(node->pRight);
}

template <class K, class T>
typename AVLTree<K,T>::AVLNode* AVLTree<K,T>::insertRec(AVLNode* node, const K& key, const T& value, bool& inserted) {
    if (!node) {
        inserted = true;
        return new AVLNode(key, value);
    }

    if (key == node->key) {
        inserted = false;
        return node;
    }

    if (key < node->key) {
        node->pLeft = insertRec(node->pLeft, key, value, inserted);
    } else {
        node->pRight = insertRec(node->pRight, key, value, inserted);
    }

    // Update and rebalance
    if (!inserted) return node;

    updateNode(node);
    int bf = balanceOf(node);

    // Left Higher
    if (bf > 1) {
        if (key < node->pLeft->key) {
            // LL
            node = rotateRight(node);
        } else {
            // LR
            node->pLeft = rotateLeft(node->pLeft);
            node = rotateRight(node);
        }
    }
    // Right Higher
    else if (bf < -1) {
        if (key > node->pRight->key) {
            // RR
            node = rotateLeft(node);
        } else {
            // RL
            node->pRight = rotateRight(node->pRight);
            node = rotateLeft(node);
        }
    }

    return node;
}

template <class K, class T>
void AVLTree<K,T>::insert(const K& key, const T& value) {
    bool inserted = false;
    this->root = insertRec(this->root, key, value, inserted);
}

template <class K, class T>
typename AVLTree<K,T>::AVLNode* AVLTree<K,T>::minValueNode(AVLNode* node) const {
    if (!node) return node;
    AVLNode* current = node;
    while (current->pLeft) current = current->pLeft;
    return current;
}

template <class K, class T>
typename AVLTree<K,T>::AVLNode* AVLTree<K,T>::removeRec(AVLNode* node, const K& key, bool& removed) {
    if (!node) {
        removed = false;
        return node;
    }

    if (key < node->key) {
        node->pLeft = removeRec(node->pLeft, key, removed);
    } else if (key > node->key) {
        node->pRight = removeRec(node->pRight, key, removed);
    } else {
        removed = true;

        if (!node->pLeft || !node->pRight) {
            AVLNode* child = node->pLeft ? node->pLeft : node->pRight;
            delete node;
            return child;
        } 
        else {
            AVLNode* succ = minValueNode(node->pRight);
            node->key = succ->key;
            node->data = succ->data;

            bool removedSucc = false;
            node->pRight = removeRec(node->pRight, succ->key, removedSucc);
        }
    }

    // Update and rebalance
    if (!removed || !node) return node;

    updateNode(node);
    int bf = balanceOf(node);

    // Left Higher
    if (bf > 1) {
        int leftBf = balanceOf(node->pLeft);
        if (leftBf >= 0) {
            // LL
            node = rotateRight(node);
        } else {
            // LR
            node->pLeft = rotateLeft(node->pLeft);
            node = rotateRight(node);
        }
    }
    // Right Higher
    else if (bf < -1) {
        int rightBf = balanceOf(node->pRight);
        if (rightBf <= 0) {
            // RR
            node = rotateLeft(node);
        } else {
            // RL
            node->pRight = rotateRight(node->pRight);
            node = rotateLeft(node);
        }
    }

    return node;
}

template <class K, class T>
void AVLTree<K,T>::remove(const K& key) {
    bool removed = false;
    this->root = removeRec(this->root, key, removed);
}

template <class K, class T>
bool AVLTree<K,T>::contains(const K& key) const {
    AVLNode* cur = this->root;
    while (cur) {
        if (key == cur->key) return true;
        if (key < cur->key) cur = cur->pLeft;
        else cur = cur->pRight;
    }
    return false;
}

template <class K, class T>
int AVLTree<K,T>::getHeight() const {
    return heightOf(this->root);
}

template <class K, class T>
int AVLTree<K,T>::getSizeRec(AVLNode* node) const {
    if (!node) return 0;
    return 1 + getSizeRec(node->pLeft) + getSizeRec(node->pRight);
}

template <class K, class T>
int AVLTree<K,T>::getSize() const {
    return getSizeRec(this->root);
}

template <class K, class T>
bool AVLTree<K,T>::empty() const {
    return this->root == nullptr;
}

template <class K, class T>
void AVLTree<K,T>::clearHelper(AVLNode* node) {
    if (!node) return;
    clearHelper(node->pLeft);
    clearHelper(node->pRight);
    delete node;
}

template <class K, class T>
void AVLTree<K,T>::clear() {
    clearHelper(this->root);
    this->root = nullptr;
}

template <class K, class T>
void AVLTree<K,T>::inorderRec(AVLNode* node, void (*action)(const T&)) const {
    if (!node) return;
    inorderRec(node->pLeft, action);
    action(node->data);
    inorderRec(node->pRight, action);
}

template <class K, class T>
void AVLTree<K,T>::inorderTraversal(void (*action)(const T&)) const {
    if (!action) return;
    inorderRec(this->root, action);
}

template <class K, class T>
bool AVLTree<K,T>::insertBool(const K& key, const T& value) {
    bool inserted = false;
    this->root = insertRec(this->root, key, value, inserted);
    return inserted;
}

template <class K, class T>
bool AVLTree<K,T>::removeBool(const K& key) {
    bool removed = false;
    this->root = removeRec(this->root, key, removed);
    return removed;
}


// =====================================
// RedBlackTree<K, T> implementation
// =====================================

template <class K, class T>
void RedBlackTree<K, T>::printTreeStructure() const {
    if (this->root == nullptr) {
        cout << "NULL\n";
        return;
    }
    
    queue<RBTNode*> q;
    q.push(root);
    RBTNode* temp;
    int count = 0;
    int maxNode = 1;
    int level = 0;
    
    // Calculate tree height for spacing
    int height = 0;
    queue<RBTNode*> heightQ;
    heightQ.push(root);
    while (!heightQ.empty()) {
        int size = heightQ.size();
        height++;
        for (int i = 0; i < size; i++) {
            RBTNode* node = heightQ.front();
            heightQ.pop();
            if (node->left) heightQ.push(node->left);
            if (node->right) heightQ.push(node->right);
        }
    }
    
    int space = pow(2, height);
    printNSpace(space / 2);
    
    while (!q.empty()) {
        temp = q.front();
        q.pop();
        
        if (temp == nullptr) {
            cout << "NULL";
            q.push(nullptr);
            q.push(nullptr);
        } else {
            // Print node data and color as tuple: (data, color)
            cout << "(" << temp->data << ",";
            if (temp->color == RED) {
                cout << "R)";
            } else {
                cout << "B)";
            }
            
            q.push(temp->left);
            q.push(temp->right);
        }
        
        printNSpace(space);
        count++;
        
        if (count == maxNode) {
            cout << endl;
            count = 0;
            maxNode *= 2;
            level++;
            space /= 2;
            printNSpace(space / 2);
        }
        
        if (level == height) {
            return;
        }
    }
}

//TODO: Implement all other RedBlackTree<K, T> methods here
template <class K, class T>
RedBlackTree<K,T>::RBTNode::RBTNode(const K& key, const T& value) 
    : key(key), data(value), color(RED), parent(nullptr), left(nullptr), right(nullptr) {}

template <class K, class T>
void RedBlackTree<K,T>::RBTNode::recolorToRed() {
    this->color = RED;
}

template <class K, class T>
void RedBlackTree<K,T>::RBTNode::recolorToBlack() {
    this->color = BLACK;
}

template <class K, class T>
void RedBlackTree<K,T>::rotateLeft(RBTNode* x) {
    if (!x) return;
    RBTNode* y = x->right;

    if (!y) return;
    x->right = y->left;
    if (y->left) y->left->parent = x;

    y->parent = x->parent;
    if (!x->parent) this->root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;

    y->left = x;
    x->parent = y;
}

template <class K, class T>
void RedBlackTree<K,T>::rotateRight(RBTNode* y) {
    if (!y) return;
    RBTNode* x = y->left;

    if (!x) return;
    y->left = x->right;
    if (x->right) x->right->parent = y;

    x->parent = y->parent;
    if (!y->parent) this->root = x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right = x;

    x->right = y;
    y->parent = x;
}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::lowerBoundNode(const K& key) const {
    RBTNode* cur = this->root;
    RBTNode* ans = nullptr;
    while (cur) {
        if (key <= cur->key) {
            ans = cur;
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return ans;
}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::upperBoundNode(const K& key) const {
    RBTNode* cur = this->root;
    RBTNode* ans = nullptr;
    while (cur) {
        if (key < cur->key) {
            ans = cur;
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return ans;
}

template <class K, class T>
RedBlackTree<K,T>::RedBlackTree() : root(nullptr) {}

template <class K, class T>
RedBlackTree<K,T>::~RedBlackTree() {
    this->clear();
}

template <class K, class T>
bool RedBlackTree<K,T>::empty() const {
    return this->root == nullptr;
}

template <class K, class T>
int RedBlackTree<K,T>::sizeRec(RBTNode* node) const {
    if (!node) return 0;
    return 1 + sizeRec(node->left) + sizeRec(node->right);
}

template <class K, class T>
int RedBlackTree<K,T>::size() const {
    return sizeRec(this->root);
}

template <class K, class T>
void RedBlackTree<K,T>::clearRec(RBTNode* node) {
    if (!node) return;
    clearRec(node->left);
    clearRec(node->right);
    delete node;
}

template <class K, class T>
void RedBlackTree<K,T>::clear() {
    clearRec(this->root);
    this->root = nullptr;
}

template <class K, class T>
void RedBlackTree<K,T>::insert(const K& key, const T& value) {
    if (this->contains(key)) return;

    RBTNode* n = new RBTNode(key,value);
    RBTNode* y = nullptr;
    RBTNode* x = this->root;
    while (x) {
        y = x;
        x = (n->key < x->key) ? x->left : x->right;
    }
    n->parent = y;
    if (!y) this->root = n;
    else if (n->key < y->key) y->left = n;
    else y->right = n;

    while (n != this->root && n->parent->color == RED) {
        RBTNode* p = n->parent;
        RBTNode* g = p->parent;

        if (p == g->left) {
            RBTNode* u = g->right;
            if (u && u->color == RED) {
                p->color = BLACK;
                u->color = BLACK;
                g->color = RED;
                n = g;
            } else {
                if (n == p->right) {
                    // Triangle (L-R)
                    this->rotateLeft(p);
                    n = p;
                }
                // Straight line (L-L)
                p = n->parent;
                g = p ? p->parent : nullptr;
                if (p) p->color = BLACK;
                if (g) {
                    g->color = RED;
                    this->rotateRight(g);
                }
            }
        }
        else {
            RBTNode* u = g->left;
            if (u && u->color == RED) {
                p->color = BLACK;
                u->color = BLACK;
                g->color = RED;
                n = g;
            } else {
                if (n == p->left) {
                    // Triangle (R-L)
                    this->rotateRight(p);
                    n = p;
                }
                // Straight line (R-R)
                p = n->parent;
                g = p ? p->parent : nullptr;
                if (p) p->color = BLACK;
                if (g) {
                    g->color = RED;
                    this->rotateLeft(g);
                }
            }
        }
    }

    this->root->color = BLACK;
}

template <class K, class T>
Color RedBlackTree<K,T>::nodeColor(RBTNode* node) const {
    return node ? node->color : BLACK;
}

template <class K, class T>
void RedBlackTree<K,T>::transplant(RBTNode* u, RBTNode* v) {
    if (!u->parent) this->root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    if (v) v->parent = u->parent;
}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::maxValueNode(RBTNode* node) const {
    if (!node) return node;
    RBTNode* current = node;
    while (current->right) current = current->right;
    return current;
}

template <class K, class T>
void RedBlackTree<K,T>::removeFixUp(RBTNode*& x, RBTNode*& xp) {
    while ((x != this->root) && (this->nodeColor(x) == BLACK)) {
        if (x == (xp ? xp->left : nullptr)) {
            RBTNode* s = xp ? xp->right : nullptr;

            if (this->nodeColor(s) == RED) {
                s->color = BLACK;
                if (xp) xp->color = RED;
                this->rotateLeft(xp);
                s = xp ? xp->right : nullptr;
            }

            Color sLeftColor = this->nodeColor(s ? s->left : nullptr);
            Color sRightColor = this->nodeColor(s ? s->right : nullptr);

            if (this->nodeColor(s) == BLACK && sLeftColor == BLACK && sRightColor == BLACK) {
                if (s) s->color = RED;
                x = xp;
                xp = xp ? xp->parent : nullptr;
            }
            else {
                if (sRightColor == BLACK) {
                    if (s && s->left) s->left->color = BLACK;
                    if (s) {
                        s->color = RED;
                        this->rotateRight(s);
                    }
                    s = xp ? xp->right : nullptr;
                    sRightColor = this->nodeColor(s ? s->right : nullptr);
                }

                if (s) s->color = this->nodeColor(xp);
                if (xp) xp->color = BLACK;
                if (s && s->right) s->right->color = BLACK;
                this->rotateLeft(xp);

                x = this->root;
                xp = nullptr;
            }
        }
        else {
            RBTNode* s = xp ? xp->left : nullptr;

            if (this->nodeColor(s) == RED) {
                s->color = BLACK;
                if (xp) xp->color = RED;
                this->rotateRight(xp);
                s = xp ? xp->left : nullptr;
            }

            Color sLeftColor = this->nodeColor(s ? s->left : nullptr);
            Color sRightColor = this->nodeColor(s ? s->right : nullptr);

            if (this->nodeColor(s) == BLACK && sLeftColor == BLACK && sRightColor == BLACK) {
                if (s) s->color = RED;
                x = xp;
                xp = xp ? xp->parent : nullptr;
            }
            else {
                if (sLeftColor == BLACK) {
                    if (s && s->right) s->right->color = BLACK;
                    if (s) {
                        s->color = RED;
                        this->rotateLeft(s);
                    }
                    s = xp ? xp->left : nullptr;
                    sLeftColor = this->nodeColor(s ? s->left : nullptr);
                }

                if (s) s->color = this->nodeColor(xp);
                if (xp) xp->color = BLACK;
                if (s && s->left) s->left->color = BLACK;
                this->rotateRight(xp);

                x = this->root;
                xp = nullptr;
            }
        }
    }

    if (x) x->color = BLACK;
}

template <class K, class T>
void RedBlackTree<K,T>::remove(const K& key) {
    RBTNode* z = this->find(key);
    if (!z) return;

    RBTNode* y = z;
    Color yOrigColor = y->color;

    RBTNode* x = nullptr;
    RBTNode* xp = nullptr;

    if (!z->left) {
        x = z->right;
        xp = z->parent;
        this->transplant(z, z->right);
    }
    else if (!z->right) {
        x = z->left;
        xp = z->parent;
        this->transplant(z, z->left);
    }
    else {
        y = this->maxValueNode(z->left);
        yOrigColor = y->color;
        x = y->left;

        if (y->parent == z) {
            xp = y;
        } else {
            this->transplant(y, y->left);
            if (y->left) y->left->parent = y->parent;
            xp = y->parent;

            y->left = z->left;
            if (y->left) y->left->parent = y;
        }

        this->transplant(z, y);
        y->right = z->right;
        if (y->right) y->right->parent = y;

        y->color = z->color;
    }

    delete z;

    if (yOrigColor == BLACK) this->removeFixUp(x, xp); 

    if (this->root) this->root->color = BLACK;
}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::find(const K& key) const {
    RBTNode* cur = this->root;
    while (cur) {
        if (key == cur->key) return cur;
        cur = (key < cur->key) ? cur->left : cur->right;
    }
    return nullptr;
}

template <class K, class T>
bool RedBlackTree<K,T>::contains(const K& key) const {
    return find(key) != nullptr;
}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::lowerBound(const K& key, bool& found) const {
    auto p = lowerBoundNode(key);
    found = (p != nullptr);
    return p;
}

template <class K, class T>
typename RedBlackTree<K,T>::RBTNode* RedBlackTree<K,T>::upperBound(const K& key, bool& found) const {
    auto p = upperBoundNode(key);
    found = (p != nullptr);
    return p;
}


// =====================================
// VectorRecord implementation
// =====================================

// Overload operator << for VectorRecord - prints only the id
std::ostream& operator<<(std::ostream& os, const VectorRecord& record) {
    os << record.id;
    return os;
}

// =====================================
// VectorStore implementation
// =====================================

//TODO: Implement all VectorStore methods here
VectorStore::VectorStore(int dimension,
                         vector<float>* (*embeddingFunction)(const string&),
                         const vector<float>& referenceVector) 
{
    this->vectorStore = new AVLTree<double, VectorRecord>();
    this->normIndex = new RedBlackTree<double, VectorRecord>();
    this->referenceVector = new vector<float>(referenceVector);
    this->rootVector = nullptr;
    this->dimension = dimension;
    this->count = 0;
    this->averageDistance = 0.0;
    this->maxId = -1;
    this->embeddingFunction = embeddingFunction;
}

VectorStore::~VectorStore() {
    this->clear();
    delete this->vectorStore;
    this->vectorStore = nullptr;
    delete this->normIndex;
    this->normIndex = nullptr;
    delete this->referenceVector;
    this->referenceVector = nullptr;
}

int VectorStore::size() {
    return this->count;
}

bool VectorStore::empty() {
    return this->count == 0;
}

void VectorStore::deleteAllVectorsInAVL(AVLTree<double, VectorRecord>::AVLNode* node) {
    if (!node) return;
    deleteAllVectorsInAVL(node->pLeft);
    deleteAllVectorsInAVL(node->pRight);
    if (node->data.vector) {
        delete node->data.vector;
        node->data.vector = nullptr;
    }
}

void VectorStore::clear() {
    deleteAllVectorsInAVL(this->vectorStore->root);
    this->vectorStore->clear();
    this->normIndex->clear();
    this->rootVector = nullptr;
    this->count = 0;
    this->averageDistance = 0.0;
    this->maxId = -1;
}

vector<float>* VectorStore::preprocessing(string rawText) {
    if (!this->embeddingFunction) return nullptr;
    vector<float>* v = this->embeddingFunction(rawText);
    if (!v) return nullptr;

    if ((int)v->size() > this->dimension) v->resize(this->dimension);
    else if ((int)v->size() < this->dimension) v->resize(this->dimension, 0.0f);
    return v;
}

double VectorStore::euclideanNorm(const vector<float>& v) const {
    double d = 0.0;
    for (float x : v) {
        d += (double)x * (double)x;
    }
    return sqrt(d);
}

double VectorStore::cosineSimilarity(const vector<float>& v1, const vector<float>& v2) {
    double dot = 0.0, n1 = 0.0, n2 = 0.0;
    int s = (int)v1.size();
    for (int i = 0; i < s; i++) {
        dot += (double)v1[i] * (double)v2[i];
        n1 += (double)v1[i] * (double)v1[i];
        n2 += (double)v2[i] * (double)v2[i];
    }

    if (n1 < EPSILON || n2 < EPSILON) return 0.0;
    return dot / (sqrt(n1) * sqrt(n2));
}

double VectorStore::l1Distance(const vector<float>& v1, const vector<float>& v2) {
    double d = 0.0;
    for (int i = 0; i < (int)v1.size(); i++) {
        d += fabs((double)v1[i] - (double)v2[i]);
    }
    return d;
}

double VectorStore::l2Distance(const vector<float>& v1, const vector<float>& v2) {
    double d = 0.0;
    for (int i = 0; i < (int)v1.size(); i++) {
        double x = (double)v1[i] - (double)v2[i];
        d += x * x;
    }
    return sqrt(d);
}

double VectorStore::distanceByMetric(const vector<float>& a,
                                     const vector<float>& b,
                                     const string& metric) const {
    if (metric == "cosine") return 1.0 - const_cast<VectorStore*>(this)->cosineSimilarity(a, b);
    else if (metric == "euclidean") return const_cast<VectorStore*>(this)->l2Distance(a, b);
    else if (metric == "manhattan") return const_cast<VectorStore*>(this)->l1Distance(a, b);
    throw invalid_metric();                                 
}

void VectorStore::addText(string rawText) {
    vector<float>* vec = preprocessing(rawText);
    if (!vec) return;

    double distRef = l2Distance(*vec, *this->referenceVector);
    double nrm = euclideanNorm(*vec);

    int newId = (this->maxId < 0 ? 1 : this->maxId + 1);

    VectorRecord rec(newId, rawText, vec, distRef, nrm);

    bool inserted = this->vectorStore->insertBool(distRef, rec);
    if (inserted) {
        this->maxId = newId;

        this->normIndex->insert(nrm, rec);

        this->count++;
        this->averageDistance = ((this->averageDistance * (this->count - 1)) + distRef) / (double)this->count;

        if (this->count == 1) {
            this->rootVector = &(this->vectorStore->root->data);
            return;
        }

        rebuildRootIfNeeded();
    } else {
        delete vec;
    }
}

void VectorStore::collectInorder(AVLTree<double, VectorRecord>::AVLNode* node,
                                 vector<VectorRecord>& out) const {
    if (!node) return;
    collectInorder(node->pLeft, out);
    out.push_back(node->data);
    collectInorder(node->pRight, out);
}

AVLTree<double, VectorRecord>::AVLNode*
VectorStore::buildAVLFromSorted(const vector<VectorRecord>& arr, int left, int right) {
    if (left > right) return nullptr;
    int mid = (left + right) / 2;

    auto* root = new AVLTree<double, VectorRecord>::AVLNode(arr[mid].distanceFromReference, arr[mid]);
    root->pLeft = buildAVLFromSorted(arr, left, mid - 1);
    root->pRight = buildAVLFromSorted(arr, mid + 1, right);

    int hLeft = root->pLeft ? root->pLeft->height : 0;
    int hRight = root->pRight ? root->pRight->height : 0;
    root->height = 1 + ((hLeft > hRight) ? hLeft : hRight);

    return root;
}

VectorRecord* VectorStore::inorderAt(AVLTree<double, VectorRecord>::AVLNode* node, int& index) const {
    if (!node) return nullptr;
    VectorRecord* L = inorderAt(node->pLeft, index);
    if (L) return L;
    if (index == 0) return &node->data;
    index--;
    return inorderAt(node->pRight, index);
}

VectorRecord* VectorStore::findVectorNearestToDistance(double targetDistance) const {
    auto* cur = this->vectorStore->root;
    vector<AVLTree<double, VectorRecord>::AVLNode*> st;
    VectorRecord* best = nullptr;
    double bestDiff = 1e300;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->pLeft;
        }
        cur = st.back();
        st.pop_back();
        double diff = fabs(cur->key - targetDistance);
        if (diff < bestDiff) {
            bestDiff = diff;
            best = &cur->data;
        }
        cur = cur->pRight;
    }
    return best;
}

void VectorStore::rebuildRootIfNeeded() {
    if (this->count == 0) return;

    VectorRecord* newRoot = findVectorNearestToDistance(this->averageDistance);
    if (!newRoot) return;

    if (!this->rootVector) {
        rebuildTreeWithNewRoot(newRoot);
        return;
    }

    if (newRoot->id == this->rootVector->id) {
        return;
    }

    rebuildTreeWithNewRoot(newRoot);
}

void VectorStore::rebuildTreeWithNewRoot(VectorRecord* newRoot) {
    vector<VectorRecord> arr;
    arr.reserve(this->count);
    collectInorder(this->vectorStore->root, arr);
    if (arr.empty()) {
        this->clear();
        return;
    }

    int index = -1;
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i].id == newRoot->id) {
            index = i;
            break;
        }
    }
    if (index < 0) return;

    this->vectorStore->clear();

    auto* root = new AVLTree<double, VectorRecord>::AVLNode(arr[index].distanceFromReference, arr[index]);
    root->pLeft = buildAVLFromSorted(arr, 0, index - 1);
    root->pRight = buildAVLFromSorted(arr, index + 1, (int)arr.size() - 1);

    int hLeft = root->pLeft ? root->pLeft->height : 0;
    int hRight = root->pRight ? root->pRight->height : 0;
    root->height = 1 + ((hLeft > hRight) ? hLeft : hRight);

    this->vectorStore->root = root;
    this->rootVector = &this->vectorStore->root->data;
}

VectorRecord* VectorStore::getVector(int index) {
    if (index < 0 || index >= this->count) throw out_of_range("Index is invalid!");
    int idx = index;
    return inorderAt(this->vectorStore->root, idx);
}

string VectorStore::getRawText(int index) {
    VectorRecord* rec = getVector(index);
    return rec->rawText;
}

int VectorStore::getId(int index) {
    VectorRecord* rec = getVector(index);
    return rec->id;
}

bool VectorStore::removeAt(int index) {
    if (index < 0 || index >= this->count) throw out_of_range("Index is invalid!");
    int idx = index;
    auto* AVLRoot = this->vectorStore->getRoot();
    VectorRecord* target = inorderAt(AVLRoot, idx);
    if (!target) return false;

    double keyDist = target->distanceFromReference;
    double keyNorm = target->norm;
    int targetId = target->id;

    bool isRoot = (this->rootVector && this->rootVector->id == targetId);
    bool isMaxId = (targetId == this->maxId);

    if (target->vector) {
        delete target->vector;
        target->vector = nullptr;
    }

    bool removed = this->vectorStore->removeBool(keyDist);

    this->normIndex->remove(keyNorm);

    if (removed) {
        this->count--;
        if (this->count <= 0) {
            this->clear();
            return true;
        }
        this->averageDistance = (this->averageDistance * (this->count + 1) - keyDist) / (double)this->count;

        if (isMaxId) {
            int newMax = -1;
            auto* cur = this->vectorStore->getRoot();
            vector<AVLTree<double, VectorRecord>::AVLNode*> st;
            while (cur || !st.empty()) {
                while (cur) {
                    st.push_back(cur);
                    cur = cur->pLeft;
                }
                cur = st.back();
                st.pop_back();
                if (cur->data.id > newMax) {
                    newMax = cur->data.id;
                }
                cur = cur->pRight;
            }
            this->maxId = newMax;
        }

        if (isRoot) {
            this->rootVector = nullptr;
        }

        rebuildRootIfNeeded();

        return true;
    }

    return false;
}

void VectorStore::setReferenceVector(const vector<float>& newReference) {
    *(this->referenceVector) = newReference;
    if (this->count == 0) return;

    vector<VectorRecord> arr;
    arr.reserve(this->count);
    collectInorder(this->vectorStore->root, arr);
    double sum = 0.0;
    for (auto& record : arr) {
        record.distanceFromReference = l2Distance(*record.vector, *this->referenceVector);
        sum += record.distanceFromReference;
    }
    this->averageDistance = sum / (double)arr.size();

    mergeSortByDistance(arr);

    int bestIndex = 0;
    double bestDiff = 1e300;
    for (int i = 0; i < (int)arr.size(); i++) {
        double diff = fabs(arr[i].distanceFromReference - this->averageDistance);
        if (diff < bestDiff) {
            bestDiff = diff;
            bestIndex = i;
        }
    }

    this->vectorStore->clear();
    auto* root = new AVLTree<double, VectorRecord>::AVLNode(arr[bestIndex].distanceFromReference, arr[bestIndex]);
    root->pLeft = buildAVLFromSorted(arr, 0, bestIndex - 1);
    root->pRight = buildAVLFromSorted(arr, bestIndex + 1, (int)arr.size() - 1);

    int hLeft = root->pLeft ? root->pLeft->height : 0;
    int hRight = root->pRight ? root->pRight->height : 0;
    root->height = 1 + ((hLeft > hRight) ? hLeft : hRight);

    this->vectorStore->root = root;
    this->rootVector = &this->vectorStore->root->data;
}

vector<float>* VectorStore::getReferenceVector() const {
    return this->referenceVector;
}

VectorRecord* VectorStore::getRootVector() const {
    return this->rootVector;
}

double VectorStore::getAverageDistance() const {
    return this->averageDistance;
}

void VectorStore::setEmbeddingFunction(vector<float>* (*newEmbeddingFunction)(const string&)) {
    this->embeddingFunction = newEmbeddingFunction;
}

void VectorStore::forEach(void (*action)(vector<float>&, int, string&)) {
    if (!action) return;
    auto* cur = this->vectorStore->root;
    vector<AVLTree<double, VectorRecord>::AVLNode*> st;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->pLeft;
        }
        cur = st.back();
        st.pop_back();
        action(*(cur->data.vector), cur->data.id, cur->data.rawText);
        cur = cur->pRight;
    }
}

vector<int> VectorStore::getAllIdsSortedByDistance() const {
    vector<int> ids;
    ids.reserve(this->count);
    auto* cur = this->vectorStore->root;
    vector<AVLTree<double, VectorRecord>::AVLNode*> st;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->pLeft;
        }
        cur = st.back();
        st.pop_back();
        ids.push_back(cur->data.id);
        cur = cur->pRight;
    }
    return ids;
}

vector<VectorRecord*> VectorStore::getAllVectorsSortedByDistance() const {
    vector<VectorRecord*> out;
    out.reserve(this->count);
    auto* cur = this->vectorStore->root;
    vector<AVLTree<double, VectorRecord>::AVLNode*> st;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->pLeft;
        }
        cur = st.back();
        st.pop_back();
        out.push_back(&cur->data);
        cur = cur->pRight;
    }
    return out;
}

double VectorStore::estimateD_Linear(const vector<float>& query, int k, double averageDistance,
                                     const vector<float>& reference, double c0_bias, double c1_slope) {
    double dr = l2Distance(query, reference);
    double D = fabs(dr - averageDistance) + c1_slope * averageDistance * (double)k + c0_bias;
    return D;
}

int VectorStore::findNearest(const vector<float>& query, string metric) {
    if (this->count == 0) return -1;
    if (metric != "cosine" && metric != "euclidean" && metric != "manhattan") throw invalid_metric();

    int bestId = -1;
    double bestVal = 1e300;
    auto* cur = this->vectorStore->root;
    vector<AVLTree<double, VectorRecord>::AVLNode*> st;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->pLeft;
        }
        cur = st.back();
        st.pop_back();
        double dist = distanceByMetric(*(cur->data.vector), query, metric);
        if (dist < bestVal) {
            bestVal = dist;
            bestId = cur->data.id;
        }
        cur = cur->pRight;
    }

    return bestId;
}

RedBlackTree<double, VectorRecord>::RBTNode*
VectorStore::nextInorder(RedBlackTree<double, VectorRecord>::RBTNode* node) {
    if (!node) return node;
    if (node->right) {
        node = node->right;
        while (node->left) node = node->left;
        return node;
    }

    auto* p = node->parent;
    while (p && node == p->right) {
        node = p;
        p = p->parent;
    }
    return p;
}

int* VectorStore::topKNearest(const vector<float>& query, int k, string metric) {
    if (metric != "cosine" && metric != "euclidean" && metric != "manhattan") throw invalid_metric();
    if (k <= 0 || k > this->count) throw invalid_k_value();

    if (this->count == 0) {
        cout << "Value m: 0";
        return nullptr;
    }

    double nq = euclideanNorm(query);
    double D = estimateD_Linear(query, k, this->averageDistance, *this->referenceVector);

    bool fL = false, fR = false;
    auto* L = this->normIndex->lowerBound(nq - D, fL);
    auto* R = this->normIndex->upperBound(nq + D, fR);

    vector<VectorRecord> candidates;
    int m = 0;
    for (auto* it = L; it && it != nextInorder(R); it = nextInorder(it)) {
        candidates.push_back(it->data);
        m++;
    }
    cout << "Value m: " << m;

    struct Pair {
        double dist;
        int id;
    };
    vector<Pair> top;
    top.reserve((size_t)min(k, m));
    for (const auto& candidate : candidates) {
        double d = distanceByMetric(*candidate.vector, query, metric);
        if ((int)top.size() < k) {
            int pos = (int)top.size();
            top.push_back({d, candidate.id});
            while (pos > 0) {
                bool better = (top[pos].dist < top[pos - 1].dist - EPSILON) || 
                              (fabs(top[pos].dist - top[pos - 1].dist) < EPSILON && top[pos].id < top[pos - 1].id);
                if (better) {
                    swap(top[pos], top[pos - 1]);
                    pos--;
                } else {
                    break;
                }
            }
        } else {
            bool betterThanLast = (d < top.back().dist - EPSILON) ||
                                  (fabs(d - top.back().dist) < EPSILON && candidate.id < top.back().id);
            if (betterThanLast) {
                top.back() = {d, candidate.id};
                int pos = (int)top.size() - 1;
                while (pos > 0) {
                    bool better = (top[pos].dist < top[pos - 1].dist - EPSILON) || 
                                  (fabs(top[pos].dist - top[pos - 1].dist) < EPSILON && top[pos].id < top[pos - 1].id);
                    if (better) {
                        swap(top[pos], top[pos - 1]);
                        pos--;
                    } else {
                        break;
                    }
                }
            }
        }
    }

    if (top.empty()) return nullptr;

    int n = (int)top.size();
    int* ans = new int[n];
    for (int i = 0; i < n; i++) {
        ans[i] = top[i].id;
    }
    
    return ans;
}

void VectorStore::rangeQueryFromRootRec(AVLTree<double, VectorRecord>::AVLNode* node, double minDist,
                                        double maxDist, vector<int>& ids) {
    if (!node) return;
    if (node->key >= minDist) rangeQueryFromRootRec(node->pLeft, minDist, maxDist, ids);
    if (node->key >= minDist && node->key <= maxDist) ids.push_back(node->data.id);
    if (node->key <= maxDist) rangeQueryFromRootRec(node->pRight, minDist, maxDist, ids);
}

int* VectorStore::rangeQueryFromRoot(double minDist, double maxDist) const {
    if (!this->referenceVector || this->count == 0) return nullptr;
    vector<int> ids;
    ids.reserve(this->count);
    
    const_cast<VectorStore*>(this)->rangeQueryFromRootRec(this->vectorStore->getRoot(), minDist, maxDist, ids);

    if (ids.empty()) return nullptr;

    int n = (int)ids.size();
    int* ans = new int[n];
    for (int i = 0; i < n; i++) {
        ans[i] = ids[i];
    }

    return ans;
}

int* VectorStore::rangeQuery(const vector<float>& query, double radius, string metric) const {
    if (metric != "cosine" && metric != "euclidean" && metric != "manhattan") throw invalid_metric();
    
    struct Pair {
        double dist;
        int id;
    };
    vector<Pair> tempAns;
    tempAns.reserve(this->count);

    auto* cur = this->vectorStore->root;
    vector<AVLTree<double, VectorRecord>::AVLNode*> st;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->pLeft;
        }
        cur = st.back();
        st.pop_back();

        double dist = const_cast<VectorStore*>(this)->distanceByMetric(*(cur->data.vector), query, metric);
        if (dist < radius) tempAns.push_back({dist, cur->data.id});

        cur = cur->pRight;
    }

    if (tempAns.empty()) return nullptr;

    for (int i = 0; i < (int)tempAns.size(); i++) {
        for (int j = i + 1; j < (int)tempAns.size(); j++) {
            bool swapNeeded = false;

            if (tempAns[j].dist < tempAns[i].dist - EPSILON) {
                swapNeeded = true;
            } else if (fabs(tempAns[j].dist - tempAns[i].dist) < EPSILON) {
                if (tempAns[j].id < tempAns[i].id) {
                    swapNeeded = true;
                }
            }

            if (swapNeeded) {
                swap(tempAns[i], tempAns[j]);
            }
        }
    }

    int n = (int)tempAns.size();
    int* ans = new int[n];
    for (int i = 0; i < n; i++) {
        ans[i] = tempAns[i].id;
    }

    return ans;
}

int* VectorStore::boundingBoxQuery(const vector<float>& minBound, const vector<float>& maxBound) const {
    vector<int> ids;
    ids.reserve(this->count);
    auto* cur = this->vectorStore->root;
    vector<AVLTree<double, VectorRecord>::AVLNode*> st;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->pLeft;
        }
        cur = st.back();
        st.pop_back();
        bool ok = true;
        for (int i = 0; i < this->dimension; i++) {
            float x = (*(cur->data.vector))[i];
            if (x <= minBound[i] || x >= maxBound[i]) {
                ok = false;
                break;
            }
        }
        if (ok) ids.push_back(cur->data.id);
        cur = cur->pRight;
    }

    if (ids.empty()) return nullptr;

    int n = (int)ids.size();
    int* ans = new int[n];
    for (int i = 0; i < n; i++) {
        ans[i] = ids[i];
    }

    return ans;
}

double VectorStore::getMaxDistance() const {
    auto* cur = this->vectorStore->root;
    if (!cur) return 0.0;
    while (cur->pRight) cur = cur->pRight;
    return cur->key;
}

double VectorStore::getMinDistance() const {
    auto* cur = this->vectorStore->root;
    if (!cur) return 0.0;
    while (cur->pLeft) cur = cur->pLeft;
    return cur->key;
}

VectorRecord VectorStore::computeCentroid(const vector<VectorRecord*>& records) const {
    if (records.empty()) {
        return VectorRecord(-1, "", nullptr, 0.0, 0.0);
    }
    
    vector<float>* v = new vector<float>(this->dimension, 0.0f);
    for (auto* record : records) {
        for (int i = 0; i < this->dimension; i++) {
            (*v)[i] += (*(record->vector))[i];
        }
    }
    for (int i = 0; i < this->dimension; i++) {
        (*v)[i] /= (float)records.size();
    }

    double distRef = const_cast<VectorStore*>(this)->l2Distance(*v, *this->referenceVector);
    double nrm = euclideanNorm(*v);
    return VectorRecord(-1, "centroid", v, distRef, nrm);
}

void VectorStore::mergeByDistance(vector<VectorRecord>& a, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<VectorRecord> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = a[left + i];
    for (int j = 0; j < n2; j++) R[j] = a[mid + 1 + j];
    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i].distanceFromReference <= R[j].distanceFromReference) a[k++] = L[i++];
        else a[k++] = R[j++];
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
}

void VectorStore::mergeSortByDistanceRec(vector<VectorRecord>& a, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSortByDistanceRec(a, left, mid);
    mergeSortByDistanceRec(a, mid + 1, right);
    mergeByDistance(a, left, mid, right);
}

void VectorStore::mergeSortByDistance(vector<VectorRecord>& a) {
    if (a.empty()) return;
    mergeSortByDistanceRec(a, 0, (int)a.size() - 1);
}


// Explicit template instantiation for the type used by VectorStore
template class AVLTree<double, VectorRecord>;
template class AVLTree<double, double>;
template class AVLTree<int, double>;
template class AVLTree<int, int>;
template class AVLTree<double, string>;
template class AVLTree<int, string>;

template class RedBlackTree<double, VectorRecord>;
template class RedBlackTree<double, double>;
template class RedBlackTree<int, double>;
template class RedBlackTree<int, int>;
template class RedBlackTree<double, string>;
template class RedBlackTree<int, string>;



