#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <limits>
#include "Vertex.h"

#define INF std::numeric_limits<double>::max()

/// @brief Generic graph class from course materials. Used here as the interference graph for register allocation.
template <class T>
class Graph {
public:
    /// @brief Destroys the graph, freeing all vertices, edges, and Floyd-Warshall matrices.
    ~Graph();

    /// @brief Finds and returns the vertex with the given info, or nullptr if not found.
    /// @param in Vertex info to search for.
    /// @return Pointer to the vertex, or nullptr.
    Vertex<T> *findVertex(const T &in) const;

    /// @brief Adds a vertex with the given info.
    /// @param in Info to store in the new vertex.
    /// @return False if a vertex with that info already exists.
    bool addVertex(const T &in);

    /// @brief Removes the vertex with the given info and all its incident edges.
    /// @param in Info of the vertex to remove.
    /// @return False if no such vertex exists.
    bool removeVertex(const T &in);

    /// @brief Adds a directed edge from sourc to dest with weight w.
    /// @param sourc Source vertex info.
    /// @param dest Destination vertex info.
    /// @param w Edge weight.
    /// @return False if either vertex does not exist.
    bool addEdge(const T &sourc, const T &dest, double w);

    /// @brief Removes the directed edge from source to dest.
    /// @param source Source vertex info.
    /// @param dest Destination vertex info.
    /// @return False if the edge does not exist.
    bool removeEdge(const T &source, const T &dest);

    /// @brief Adds two opposite directed edges with the same weight (undirected edge).
    /// @param sourc First vertex info.
    /// @param dest Second vertex info.
    /// @param w Edge weight.
    /// @return False if either vertex does not exist.
    bool addBidirectionalEdge(const T &sourc, const T &dest, double w);

    /// @brief Adds a forward edge and a reverse residual edge (capacity 0).
    /// @param sourc Source vertex info.
    /// @param dest Destination vertex info.
    /// @param capacity Capacity of the forward edge.
    /// @return False if either vertex does not exist.
    bool addResidualEdge(const T &sourc, const T &dest, double capacity);

    /// @return Number of vertices in the graph.
    int getNumVertex() const;

    /// @return Vector of all vertex pointers.
    std::vector<Vertex<T> *> getVertexSet() const;

protected:
    std::vector<Vertex<T> *> vertexSet;    ///< Vertex set.

    double ** distMatrix = nullptr;   ///< Distance matrix for Floyd-Warshall.
    int **pathMatrix = nullptr;       ///< Path matrix for Floyd-Warshall.

    /// @brief Returns the index of the vertex with the given info, or -1 if not found.
    /// @param in Vertex info to search for.
    /// @return Index in vertexSet, or -1.
    int findVertexIdx(const T &in) const;

};

/// @brief Frees a 2D int matrix allocated on the heap.
/// @param m Pointer to the matrix.
/// @param n Number of rows.
void deleteMatrix(int **m, int n);

/// @brief Frees a 2D double matrix allocated on the heap.
/// @param m Pointer to the matrix.
/// @param n Number of rows.
void deleteMatrix(double **m, int n);

template <class T>
int Graph<T>::getNumVertex() const {
    return vertexSet.size();
}

template <class T>
std::vector<Vertex<T> *> Graph<T>::getVertexSet() const {
    return vertexSet;
}

template <class T>
Vertex<T> * Graph<T>::findVertex(const T &in) const {
    for (auto v : vertexSet)
        if (v->getInfo() == in)
            return v;
    return nullptr;
}

template <class T>
int Graph<T>::findVertexIdx(const T &in) const {
    for (unsigned i = 0; i < vertexSet.size(); i++)
        if (vertexSet[i]->getInfo() == in)
            return i;
    return -1;
}

template <class T>
bool Graph<T>::addVertex(const T &in) {
    if (findVertex(in) != nullptr)
        return false;
    vertexSet.push_back(new Vertex<T>(in));
    return true;
}

template <class T>
bool Graph<T>::removeVertex(const T &in) {
    for (auto it = vertexSet.begin(); it != vertexSet.end(); it++) {
        if ((*it)->getInfo() == in) {
            auto v = *it;
            v->removeOutgoingEdges();
            for (auto u : vertexSet) {
                u->removeEdge(v->getInfo());
            }
            vertexSet.erase(it);
            delete v;
            return true;
        }
    }
    return false;
}

template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, double w) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    v1->addEdge(v2, w);
    return true;
}

template <class T>
bool Graph<T>::removeEdge(const T &sourc, const T &dest) {
    Vertex<T> * srcVertex = findVertex(sourc);
    if (srcVertex == nullptr) {
        return false;
    }
    return srcVertex->removeEdge(dest);
}

template <class T>
bool Graph<T>::addBidirectionalEdge(const T &sourc, const T &dest, double w) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    auto e1 = v1->addEdge(v2, w);
    auto e2 = v2->addEdge(v1, w);
    e1->setReverse(e2);
    e2->setReverse(e1);
    return true;
}

template <class T>
bool Graph<T>::addResidualEdge(const T &sourc, const T &dest, double capacity) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr) return false;

    auto e1 = v1->addEdge(v2, capacity); // forward edge
    auto e2 = v2->addEdge(v1, 0);        // reverse residual edge

    e1->setReverse(e2);
    e2->setReverse(e1);

    e1->setFlow(0);
    e2->setFlow(0);

    return true;
}

inline void deleteMatrix(int **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

inline void deleteMatrix(double **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

template <class T>
Graph<T>::~Graph() {
    deleteMatrix(distMatrix, vertexSet.size());
    deleteMatrix(pathMatrix, vertexSet.size());

    for (auto v : vertexSet) {
        v->removeOutgoingEdges();
    }

    for (auto v : vertexSet) {
        delete v;
    }

    vertexSet.clear();
}

#endif
