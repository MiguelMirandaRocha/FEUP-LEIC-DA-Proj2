#ifndef VERTEX_H
#define VERTEX_H

#include <vector>
#include "Edge.h"
#include "MutablePriorityQueue.h"

/// @brief Represents a vertex in the graph. Stores info, outgoing/incoming edges, and auxiliary algorithm fields.
template <class T>
class Vertex {
public:
    /// @brief Constructs a vertex with the given information.
    /// @param in Information stored in the vertex.
    Vertex(T in);

    /// @brief Less-than comparison by distance value.
    /// @note Required by MutablePriorityQueue.
    /// @param vertex Vertex to compare against.
    /// @return True if this vertex's dist is less than vertex's dist.
    bool operator<(Vertex<T> & vertex) const;

    /// @return The information stored in the vertex.
    T getInfo() const;

    /// @return The list of outgoing edges.
    std::vector<Edge<T> *> getAdj() const;

    /// @return True if the vertex has been visited.
    bool isVisited() const;

    /// @return True if the vertex is currently being processed.
    bool isProcessing() const;

    /// @return The indegree of the vertex.
    unsigned int getIndegree() const;

    /// @return The current distance value.
    double getDist() const;

    /// @return The edge used to reach this vertex in a path, or nullptr.
    Edge<T> *getPath() const;

    /// @return The list of incoming edges.
    std::vector<Edge<T> *> getIncoming() const;

    /// @brief Sets the information stored in the vertex.
    /// @param info New info value.
    void setInfo(T info);

    /// @brief Sets the visited flag.
    /// @param visited New value.
    void setVisited(bool visited);

    /// @brief Sets the processing flag.
    /// @param processing New value.
    void setProcessing(bool processing);

    /// @return The low value used by SCC/Tarjan algorithms.
    int getLow() const;

    /// @brief Sets the low value.
    /// @param value New low value.
    void setLow(int value);

    /// @return The num value used by SCC/Tarjan algorithms.
    int getNum() const;

    /// @brief Sets the num value.
    /// @param value New num value.
    void setNum(int value);

    /// @brief Sets the indegree.
    /// @param indegree New indegree value.
    void setIndegree(unsigned int indegree);

    /// @brief Sets the distance value.
    /// @param dist New distance value.
    void setDist(double dist);

    /// @brief Sets the path edge.
    /// @param path Edge used to reach this vertex.
    void setPath(Edge<T> *path);

    /// @brief Adds an outgoing edge to dest with the given weight.
    /// @param dest Destination vertex.
    /// @param w Edge weight.
    /// @return Pointer to the new edge.
    Edge<T> * addEdge(Vertex<T> *dest, double w);

    /// @brief Removes the outgoing edge to the vertex with info in.
    /// @param in Info of the destination vertex.
    /// @return True if the edge was found and removed.
    bool removeEdge(T in);

    /// @brief Removes all outgoing edges.
    void removeOutgoingEdges();

    friend class MutablePriorityQueue<Vertex>;

protected:
    T info; ///< Vertex information
    std::vector<Edge<T> *> adj;  ///< Outgoing edges

    // auxiliary fields
    bool visited = false;      ///< Used by DFS, BFS, etc.
    bool processing = false;   ///< Used by some graph algorithms
    int low = -1, num = -1;    ///< Used by SCC / Tarjan-like algorithms
    unsigned int indegree;     ///< Used by topological sort
    double dist = 0;           ///< Distance value
    Edge<T> *path = nullptr;   ///< Previous edge in a path

    std::vector<Edge<T> *> incoming; ///< Incoming edges

    int queueIndex = 0; ///< Used by MutablePriorityQueue

    /// @brief Deletes an edge and removes it from the destination's incoming list.
    void deleteEdge(Edge<T> *edge);
};

template <class T>
Vertex<T>::Vertex(T in): info(in) {}

template <class T>
Edge<T> * Vertex<T>::addEdge(Vertex<T> *d, double w) {
    auto newEdge = new Edge<T>(this, d, w);
    adj.push_back(newEdge);
    d->incoming.push_back(newEdge);
    return newEdge;
}

template <class T>
bool Vertex<T>::removeEdge(T in) {
    bool removedEdge = false;
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        Vertex<T> *dest = edge->getDest();
        if (dest->getInfo() == in) {
            it = adj.erase(it);
            deleteEdge(edge);
            removedEdge = true; // allows for multiple edges to connect the same pair of vertices (multigraph)
        }
        else {
            it++;
        }
    }
    return removedEdge;
}

template <class T>
void Vertex<T>::removeOutgoingEdges() {
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        it = adj.erase(it);
        deleteEdge(edge);
    }
}

template <class T>
bool Vertex<T>::operator<(Vertex<T> & vertex) const {
    return this->dist < vertex.dist;
}

template <class T>
T Vertex<T>::getInfo() const {
    return this->info;
}

template <class T>
int Vertex<T>::getLow() const {
    return this->low;
}

template <class T>
void Vertex<T>::setLow(int value) {
    this->low = value;
}

template <class T>
int Vertex<T>::getNum() const {
    return this->num;
}

template <class T>
void Vertex<T>::setNum(int value) {
    this->num = value;
}

template <class T>
std::vector<Edge<T>*> Vertex<T>::getAdj() const {
    return this->adj;
}

template <class T>
bool Vertex<T>::isVisited() const {
    return this->visited;
}

template <class T>
bool Vertex<T>::isProcessing() const {
    return this->processing;
}

template <class T>
unsigned int Vertex<T>::getIndegree() const {
    return this->indegree;
}

template <class T>
double Vertex<T>::getDist() const {
    return this->dist;
}

template <class T>
Edge<T> *Vertex<T>::getPath() const {
    return this->path;
}

template <class T>
std::vector<Edge<T> *> Vertex<T>::getIncoming() const {
    return this->incoming;
}

template <class T>
void Vertex<T>::setInfo(T in) {
    this->info = in;
}

template <class T>
void Vertex<T>::setVisited(bool visited) {
    this->visited = visited;
}

template <class T>
void Vertex<T>::setProcessing(bool processing) {
    this->processing = processing;
}

template <class T>
void Vertex<T>::setIndegree(unsigned int indegree) {
    this->indegree = indegree;
}

template <class T>
void Vertex<T>::setDist(double dist) {
    this->dist = dist;
}

template <class T>
void Vertex<T>::setPath(Edge<T> *path) {
    this->path = path;
}

template <class T>
void Vertex<T>::deleteEdge(Edge<T> *edge) {
    Vertex<T> *dest = edge->getDest();
    // Remove the corresponding edge from the incoming list
    auto it = dest->incoming.begin();
    while (it != dest->incoming.end()) {
        if ((*it)->getOrig()->getInfo() == info) {
            it = dest->incoming.erase(it);
        }
        else {
            it++;
        }
    }
    delete edge;
}

#endif